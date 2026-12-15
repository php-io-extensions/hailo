#!/bin/bash

# Installer for the hailo extension on Debian Trixie
# and compatible systems: Ubuntu 24.04+, Raspberry Pi OS Bookworm/Trixie.
#
# Links the HailoRT already under /usr/local or /usr, 5.3.0 or newer. When there
# is none it builds HailoRT from Hailo's source into /usr/local. The library has
# to match the machine's Hailo driver and firmware; HAILORT_TAG picks the version.
#
# - Resolves PHP binary, php-config and extension dir automatically
# - Compiles with phpize against the system libhailo
# - Installs hailo.so and enables it for CLI, FPM, and Apache SAPIs
# - Leaves the checkout clean: build artifacts are removed after install
#
#   HAILO_CONFIGURE="--enable-hailo-probes" bash install-debian-trixie.sh
#   HAILORT_TAG=v5.3.0 bash install-debian-trixie.sh

set -Eeuo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
HAILORT_URL="https://github.com/hailo-ai/hailort.git"
HAILORT_TAG="${HAILORT_TAG:-v5.5.0}"
EXTENSION_NAME="hailo"
BUILD_SO="${SCRIPT_DIR}/modules/${EXTENSION_NAME}.so"
LOG_FILE="${SCRIPT_DIR}/build.log"

if [ "${EUID:-$(id -u)}" -ne 0 ]; then
    SUDO="sudo"
else
    SUDO=""
fi

die()  { echo ""; echo "❌ $*"; exit 1; }
step() { echo "$*"; }
ok()   { echo "   ✓ $*"; }

show_failure_logs() {
    if [ -f "$LOG_FILE" ]; then
        echo ""
        echo "---- Last 80 lines of ${LOG_FILE} ----"
        tail -80 "$LOG_FILE" || true
    fi
}

clean_build_tree() {
    local item used_sudo=0

    for item in \
        .libs autom4te.cache build include modules \
        Makefile Makefile.fragments Makefile.global Makefile.objects \
        acinclude.m4 aclocal.m4 config.guess config.h config.h.in config.h.in~ \
        config.log config.nice config.status config.sub configure configure~ \
        configure.ac install-sh libtool ltmain.sh missing mkinstalldirs run-tests.php
    do
        [ -e "${SCRIPT_DIR}/${item}" ] || continue
        if rm -rf "${SCRIPT_DIR:?}/${item}" 2>/dev/null; then
            continue
        fi
        [ -n "$SUDO" ] || return 1
        $SUDO rm -rf "${SCRIPT_DIR:?}/${item}" || return 1
        used_sudo=1
    done

    local objdirs=("${SCRIPT_DIR}/src")

    for item in "${objdirs[@]}"; do
        if ! rm -rf "${item}/.libs" 2>/dev/null; then
            [ -n "$SUDO" ] || return 1
            $SUDO rm -rf "${item}/.libs" || return 1
            used_sudo=1
        fi
    done

    if ! find "$SCRIPT_DIR" "${objdirs[@]}" -maxdepth 1 \( -name '*.o' -o -name '*.lo' -o -name '*.la' -o -name '*.dep' \) -delete 2>/dev/null; then
        [ -n "$SUDO" ] || return 1
        $SUDO find "$SCRIPT_DIR" "${objdirs[@]}" -maxdepth 1 \( -name '*.o' -o -name '*.lo' -o -name '*.la' -o -name '*.dep' \) -delete || return 1
        used_sudo=1
    fi

    if [ "$used_sudo" -eq 1 ] && [ -n "$SUDO" ]; then
        $SUDO chown -R "$(id -u)":"$(id -g)" "$SCRIPT_DIR" 2>/dev/null || true
    fi
}

echo "=========================================="
echo " hailo Extension Installer (Debian Trixie / Raspberry Pi OS)"
echo "=========================================="
echo ""

step "🔎 Preflight checks..."
[ "$(uname -s)" = "Linux" ] || die "This installer targets Debian and Raspberry Pi OS (this is $(uname -s)); on macOS use install-macos.sh."
command -v php >/dev/null 2>&1 || die "php not found in PATH"

PHP_VER_MM="$(php -r 'echo PHP_MAJOR_VERSION.".".PHP_MINOR_VERSION;')"
PHP_VER_ID="$(php -r 'echo PHP_VERSION_ID;')"
[ "$PHP_VER_ID" -ge 80400 ] || die "PHP >= 8.4 required (found ${PHP_VER_MM})."

command -v cc >/dev/null 2>&1 || die "cc not found — install: apt install build-essential"

command -v c++ >/dev/null 2>&1 || die "c++ not found — install: apt install build-essential"

# The prefix whose header and library are both there.
find_hailort() {
    local prefix
    for prefix in /usr/local /usr; do
        [ -r "${prefix}/include/hailo/hailort.h" ] || continue
        if [ -e "${prefix}/lib/libhailort.so" ] || [ -e "${prefix}/lib/$(uname -m)-linux-gnu/libhailort.so" ]; then
            printf '%s\n' "$prefix"
            return 0
        fi
    done
    return 1
}

if ! HAILORT_PREFIX="$(find_hailort)"; then
    step "📦 Building HailoRT ${HAILORT_TAG} into /usr/local..."
    $SUDO apt-get update
    $SUDO apt-get install -y --no-install-recommends git cmake ca-certificates
    HAILORT_WORK="$(mktemp -d "${TMPDIR:-/tmp}/hailort.XXXXXX")"
    trap '$SUDO rm -rf "$HAILORT_WORK"' EXIT
    git clone --quiet --depth 1 --branch "$HAILORT_TAG" "$HAILORT_URL" "${HAILORT_WORK}/src"
    cmake -S "${HAILORT_WORK}/src" -B "${HAILORT_WORK}/build" \
        -DCMAKE_POLICY_VERSION_MINIMUM=3.5 \
        -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_INSTALL_PREFIX=/usr/local
    cmake --build "${HAILORT_WORK}/build" -j"$(nproc 2>/dev/null || echo 4)"
    $SUDO cmake --install "${HAILORT_WORK}/build"
    $SUDO ldconfig
    $SUDO rm -rf "$HAILORT_WORK"
    trap - EXIT
    HAILORT_PREFIX="$(find_hailort)" || die "HailoRT ${HAILORT_TAG} was installed but hailort.h or libhailort.so is not under /usr/local."
fi

PHP_BIN_REAL="$(php -r 'echo PHP_BINARY;' 2>/dev/null)"
PHP_BIN_DIR="$(dirname "$PHP_BIN_REAL")"

_PHP_VER_NODOT="${PHP_VER_MM//./}"
RESOLVED_PHP_CONFIG=""
RESOLVED_PHPIZE=""
for _candidate in \
    "${PHP_BIN_DIR}/php-config${_PHP_VER_NODOT}" \
    "${PHP_BIN_DIR}/php-config${PHP_VER_MM}" \
    "${PHP_BIN_DIR}/php-config" \
    "$(command -v "php-config${PHP_VER_MM}" 2>/dev/null || true)" \
    "$(command -v php-config 2>/dev/null || true)"
do
    if [ -n "$_candidate" ] && [ -x "$_candidate" ]; then
        RESOLVED_PHP_CONFIG="$_candidate"
        break
    fi
done
[ -n "$RESOLVED_PHP_CONFIG" ] || die "Could not locate php-config. Install php-dev (apt install php${PHP_VER_MM}-dev)."

for _candidate in \
    "${PHP_BIN_DIR}/phpize${_PHP_VER_NODOT}" \
    "${PHP_BIN_DIR}/phpize${PHP_VER_MM}" \
    "${PHP_BIN_DIR}/phpize" \
    "$(command -v "phpize${PHP_VER_MM}" 2>/dev/null || true)" \
    "$(command -v phpize 2>/dev/null || true)"
do
    if [ -n "$_candidate" ] && [ -x "$_candidate" ]; then
        RESOLVED_PHPIZE="$_candidate"
        break
    fi
done
[ -n "$RESOLVED_PHPIZE" ] || die "Could not locate phpize. Install php-dev (apt install php${PHP_VER_MM}-dev)."

[ "$("$RESOLVED_PHP_CONFIG" --vernum)" -eq "$PHP_VER_ID" ] || \
    die "php-config (${RESOLVED_PHP_CONFIG}) targets $("$RESOLVED_PHP_CONFIG" --version), but php is ${PHP_VER_MM}."

PHP_EXT_DIR="$("$RESOLVED_PHP_CONFIG" --extension-dir 2>/dev/null)" \
    || die "Could not determine PHP extension dir from php-config."
[ -n "$PHP_EXT_DIR" ] || die "Could not determine PHP extension dir."

CLI_SCAN_DIR="$(php --ini 2>/dev/null | awk -F': ' '/Scan for additional \.ini files in:/{print $2}' || true)"

ok "PHP version:   ${PHP_VER_MM}"
ok "PHP binary:    ${PHP_BIN_REAL}"
ok "php-config:    ${RESOLVED_PHP_CONFIG}"
ok "phpize:        ${RESOLVED_PHPIZE}"
ok "Extension dir: ${PHP_EXT_DIR}"
ok "HailoRT:       ${HAILORT_PREFIX}"
echo ""

cd "${SCRIPT_DIR}"

step "🧹 Resetting build tree..."
clean_build_tree || die "Could not remove build artifacts from ${SCRIPT_DIR} (root-owned). Run: sudo chown -R \$(id -un):\$(id -gn) ${SCRIPT_DIR}"
ok "Build tree reset"
echo ""

step "   Compiling..."
: >"$LOG_FILE"
if ! "$RESOLVED_PHPIZE" >>"$LOG_FILE" 2>&1; then
    show_failure_logs
    die "phpize failed. See ${LOG_FILE}."
fi
if ! ./configure "--with-hailo=${HAILORT_PREFIX}"${HAILO_CONFIGURE:-} "--with-php-config=${RESOLVED_PHP_CONFIG}" >>"$LOG_FILE" 2>&1; then
    show_failure_logs
    die "configure failed. See ${LOG_FILE}."
fi
if ! make -j"$(nproc 2>/dev/null || echo 4)" >>"$LOG_FILE" 2>&1; then
    show_failure_logs
    die "make failed. See ${LOG_FILE}."
fi

if [ ! -f "$BUILD_SO" ]; then
    show_failure_logs
    die "Build output not found at ${BUILD_SO}."
fi
ok "Build complete"
echo ""

step "📦 Installing binary..."
$SUDO mkdir -p "$PHP_EXT_DIR"
$SUDO cp -f "$BUILD_SO" "${PHP_EXT_DIR}/${EXTENSION_NAME}.so"
$SUDO chmod 755 "${PHP_EXT_DIR}/${EXTENSION_NAME}.so"
ok "Copied to: ${PHP_EXT_DIR}/${EXTENSION_NAME}.so"

clean_build_tree || die "Installed, but could not remove build artifacts from ${SCRIPT_DIR}."
ok "Build artifacts removed"
echo ""

step "⚙️  Enabling extension..."
declare -a CONF_DIR_CANDIDATES=()

if [ -n "${CLI_SCAN_DIR:-}" ] && [ "$CLI_SCAN_DIR" != "(none)" ] && [ -d "$CLI_SCAN_DIR" ]; then
    CONF_DIR_CANDIDATES+=("$CLI_SCAN_DIR")
    if [ "$CLI_SCAN_DIR" = "/etc/php/${PHP_VER_MM}/cli/conf.d" ]; then
        for d in "/etc/php/${PHP_VER_MM}/fpm/conf.d" "/etc/php/${PHP_VER_MM}/apache2/conf.d"; do
            [ -d "$d" ] && CONF_DIR_CANDIDATES+=("$d")
        done
    fi
fi

CONF_DIRS=()
while IFS= read -r _line; do
    [ -n "$_line" ] && CONF_DIRS+=("$_line")
done < <(printf "%s\n" "${CONF_DIR_CANDIDATES[@]:-}" | awk '!seen[$0]++')

[ "${#CONF_DIRS[@]}" -eq 0 ] && echo "   ⚠️  No conf.d directories found — add extension=${EXTENSION_NAME}.so to php.ini."

INI_NAME="30-${EXTENSION_NAME}.ini"
INI_CONTENT="extension=${EXTENSION_NAME}.so"
for confd in "${CONF_DIRS[@]:-}"; do
    [ -n "$confd" ] || continue
    INI_PATH="${confd}/${INI_NAME}"
    LOADED_BY="$(grep -lE '^[[:space:]]*extension[[:space:]]*=[[:space:]]*"?([^"]*/)?hailo(\.so)?"?[[:space:]]*$' "$confd"/*.ini 2>/dev/null | head -1 || true)"
    if [ -n "$LOADED_BY" ] && [ "$LOADED_BY" != "$INI_PATH" ]; then
        ok "Kept: ${LOADED_BY} already loads it"
        continue
    fi
    echo "$INI_CONTENT" | $SUDO tee "$INI_PATH" >/dev/null
    ok "Written: $INI_PATH"
done
echo ""

step "🔍 Verifying installation (CLI)..."
if ! "$PHP_BIN_REAL" -r 'exit(extension_loaded("hailo") ? 0 : 1);' 2>/dev/null; then
    "$PHP_BIN_REAL" -m 2>&1 | grep -i "${EXTENSION_NAME}\|error\|warn" || true
    "$PHP_BIN_REAL" --ini 2>/dev/null | grep -E "Scan for additional|Additional \.ini" || true
    die "hailo not loaded after install. Check ${INI_NAME} and ${LOG_FILE}."
fi
ok "hailo is loaded in CLI"
echo ""

if command -v systemctl >/dev/null 2>&1; then
    for svc in "php${PHP_VER_MM}-fpm" "php-fpm"; do
        if systemctl is-active --quiet "${svc}.service" 2>/dev/null; then
            step "🔁 Reloading ${svc}..."
            $SUDO systemctl reload "${svc}" || true
            ok "${svc} reloaded"
            break
        fi
    done
fi

step "=========================================="
step " Extension Information (CLI)"
step "=========================================="
"$PHP_BIN_REAL" --ri "${EXTENSION_NAME}" || true
echo ""

echo "✅  Installation complete!"
echo ""
echo "File locations:"
echo "  • Binary: ${PHP_EXT_DIR}/${EXTENSION_NAME}.so"
echo "  • Log:    ${LOG_FILE}"
echo ""
