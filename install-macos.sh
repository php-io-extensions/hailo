#!/bin/bash

# Builds HailoRT 5.3.0 for USB devices when the prefix has no HailoRT, then builds
# ext-hailo into each PHP given. Hailo publishes no macOS HailoRT; the source is
# the community port at HAILORT_URL, pinned by commit.
#
#   ./install-macos.sh                      # Homebrew php@8.4 (NTS) and php@8.4-zts
#   ./install-macos.sh /path/to/bin/php ... # specific PHP binaries
#   HAILO_CONFIGURE="--enable-hailo-probes" ./install-macos.sh
#
# /usr/local is the prefix when it is writable. Otherwise the prefix is
# $HOME/.local. The dylib id is absolute ($PREFIX/lib/libhailort.5.3.0.dylib), so
# the PHP module finds it without DYLD_LIBRARY_PATH.
#
# For each PHP: phpize/configure/make in a temp copy, copy the .so into that
# PHP's extension_dir, re-sign it ad hoc, and enable it with 30-hailo.ini.

set -Eeuo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
HAILORT_COMMIT="13c3dbb98b243558c4b501235ed4d600ff88d9d5"
HAILORT_URL="https://github.com/relaxcloud-cn/hailort-macos-usb.git"
SOURCES=(config.m4 php_hailo.h src stubs)
INI_NAME="30-hailo.ini"

die() { printf '✖ %s\n' "$*" >&2; exit 1; }
warn() { printf '⚠ %s\n' "$*" >&2; }
step() { printf '▶ %s\n' "$*"; }

php_last() {
    "$1" -r "$2" | tail -1
}

[[ "$(uname -s)" == "Darwin" ]] || die "This installer targets macOS; on Debian or Raspberry Pi OS use install-debian-trixie.sh."

if [[ -w /usr/local ]]; then
    PREFIX="/usr/local"
else
    PREFIX="${HOME}/.local"
    warn "/usr/local is not writable; HailoRT prefix is ${PREFIX}"
fi
mkdir -p "${PREFIX}/include" "${PREFIX}/lib"

hailort_ready() {
    local lib="${PREFIX}/lib/libhailort.dylib"
    [[ -r "${PREFIX}/include/hailo/hailort.h" && -r "$lib" ]] || return 1
    [[ "$(nm -gU "$lib")" == *" _hailo_vdevice_dma_map_dmabuf"* ]] || return 1
    otool -D "$lib" | grep -q "^${PREFIX}/lib/libhailort"
}

if hailort_ready; then
    step "HailoRT is already at ${PREFIX}"
else
    [[ "$(uname -m)" == "arm64" ]] || die "The macOS HailoRT port targets Apple Silicon."
    for tool in cmake git pkg-config; do
        command -v "$tool" >/dev/null 2>&1 || die "${tool} not found. brew install cmake git pkgconf"
    done
    pkg-config --exists libusb-1.0 || die "libusb not found. brew install libusb"
    SRC="$(mktemp -d "${TMPDIR:-/tmp}/hailort-src.XXXXXX")"
    BUILD="$(mktemp -d "${TMPDIR:-/tmp}/hailort-build.XXXXXX")"
    trap 'rm -rf "$SRC" "$BUILD"' EXIT
    step "Fetching HailoRT ${HAILORT_COMMIT}"
    git -C "$SRC" init -q
    git -C "$SRC" remote add origin "$HAILORT_URL"
    git -C "$SRC" fetch --depth 1 origin "$HAILORT_COMMIT"
    git -C "$SRC" checkout -q --detach FETCH_HEAD
    step "Building HailoRT into ${PREFIX}"
    cmake -S "$SRC" -B "$BUILD" \
        -DCMAKE_POLICY_VERSION_MINIMUM=3.5 \
        -DCMAKE_BUILD_TYPE=Release \
        -DHAILO_BUILD_USB=ON \
        -DCMAKE_INSTALL_PREFIX="$PREFIX" \
        -DCMAKE_INSTALL_NAME_DIR="${PREFIX}/lib"
    cmake --build "$BUILD" -j"$(sysctl -n hw.ncpu)"
    cmake --install "$BUILD"
    rm -rf "$SRC" "$BUILD"
    trap - EXIT
    hailort_ready || die "HailoRT installed at ${PREFIX} but hailort.h, a C symbol or the dylib id does not match"
fi

if [[ $# -gt 0 ]]; then
    PHP_BINS=("$@")
else
    PHP_BINS=(/opt/homebrew/opt/php@8.4/bin/php /opt/homebrew/opt/php@8.4-zts/bin/php)
fi

BUILD_DIR=""
cleanup() { if [[ -n "$BUILD_DIR" ]]; then rm -rf "$BUILD_DIR"; fi; }
trap cleanup EXIT

for PHP_BIN in "${PHP_BINS[@]}"; do
    BIN_DIR="$(dirname "$PHP_BIN")"
    PHPIZE="${BIN_DIR}/phpize"
    PHP_CONFIG="${BIN_DIR}/php-config"
    for tool in "$PHP_BIN" "$PHPIZE" "$PHP_CONFIG"; do
        [[ -x "$tool" ]] || die "$tool not found or not executable"
    done

    step "Building for $(php_last "$PHP_BIN" 'echo PHP_VERSION, PHP_ZTS ? " ZTS" : " NTS";') (${PHP_BIN})"
    BUILD_DIR="$(mktemp -d "${TMPDIR:-/tmp}/hailo-build.XXXXXX")"
    export COPYFILE_DISABLE=1
    for f in "${SOURCES[@]}"; do
        cp -R "${SCRIPT_DIR}/${f}" "${BUILD_DIR}/"
    done
    if ! (cd "$BUILD_DIR" \
        && "$PHPIZE" \
        && ./configure --with-hailo="${PREFIX}" ${HAILO_CONFIGURE:-} --with-php-config="$PHP_CONFIG" \
        && make -j"$(sysctl -n hw.ncpu)") >"${BUILD_DIR}/build.log" 2>&1; then
        tail -40 "${BUILD_DIR}/build.log" >&2
        die "Build failed for ${PHP_BIN}"
    fi

    EXT_DIR="$(php_last "$PHP_BIN" 'echo ini_get("extension_dir");')"
    SCAN_DIR="$(php_last "$PHP_BIN" 'echo PHP_CONFIG_FILE_SCAN_DIR;')"
    [[ -d "$EXT_DIR" ]] || die "extension_dir ${EXT_DIR} does not exist"
    [[ -n "$SCAN_DIR" && -d "$SCAN_DIR" ]] || die "conf.d scan dir '${SCAN_DIR}' does not exist"

    install -m 0755 "${BUILD_DIR}/modules/hailo.so" "${EXT_DIR}/hailo.so"
    codesign --force --sign - "${EXT_DIR}/hailo.so" >/dev/null 2>&1
    if grep -lqE '^[[:space:]]*extension[[:space:]]*=[[:space:]]*"?([^"]*/)?hailo(\.so)?"?[[:space:]]*$' "${SCAN_DIR}"/*.ini 2>/dev/null; then
        warn "an ini in ${SCAN_DIR} already loads hailo; kept"
    else
        printf 'extension=hailo\n' > "${SCAN_DIR}/${INI_NAME}"
    fi

    "$PHP_BIN" -r 'exit(extension_loaded("hailo") ? 0 : 1);' || die "hailo did not load in ${PHP_BIN}"
    step "Installed ${EXT_DIR}/hailo.so, enabled by ${SCAN_DIR}/${INI_NAME}"

    rm -rf "$BUILD_DIR"
    BUILD_DIR=""
done
