<?php

declare(strict_types=1);

use hailort\MemoryView;

if (! extension_loaded('hailo')) {
    throw new RuntimeException('The hailo extension is not loaded; run ./install-debian-trixie.sh or ./install-macos.sh');
}

/** Signal numbers a child process dies by. */
const PROBE_SIGBUS = PHP_OS_FAMILY === 'Darwin' ? 10 : 7;
const PROBE_SIGSEGV = 11;

/** Skips a test unless HailoRT finds a chip on this machine. */
function requireDevice(): void
{
    $count = 8;
    if (hailo_scan_devices(0, $ids, $count) !== HAILO_SUCCESS || $count === 0) {
        test()->markTestSkipped('no Hailo device on this machine');
    }
}

/** The model file env $name points at; skips the test without it or without a chip. */
function requireModel(string $name): string
{
    requireDevice();
    $path = (string) getenv($name);
    if (! is_file($path)) {
        test()->markTestSkipped("{$name} is not the path of a .hef file");
    }

    return $path;
}

/** Zeroed memory on a page boundary, which HailoRT transfers without a copy. Freed with the object. */
final class HailoMemory
{
    public readonly int $address;

    private static ?FFI $ffi = null;

    private FFI\CData $pointer;

    public function __construct(public readonly int $size)
    {
        self::$ffi ??= FFI::cdef('int posix_memalign(void **out, size_t alignment, size_t size); void *memset(void *s, int c, size_t n); void free(void *p);');
        $this->pointer = self::$ffi->new('void *');
        if (self::$ffi->posix_memalign(FFI::addr($this->pointer), 16384, $size) !== 0) {
            throw new RuntimeException("cannot allocate {$size} bytes");
        }
        self::$ffi->memset($this->pointer, 0, $size);
        $this->address = self::$ffi->cast('intptr_t *', FFI::addr($this->pointer))[0];
    }

    public function fill(int $byte): void
    {
        self::$ffi->memset($this->pointer, $byte, $this->size);
    }

    public function bytes(): string
    {
        return FFI::string($this->pointer, $this->size);
    }

    public function view(): MemoryView
    {
        return new MemoryView($this->address, $this->size);
    }

    public function __destruct()
    {
        self::$ffi->free($this->pointer);
    }
}

/** Skips a tests/Probes test unless the loaded ext-hailo is a probe build (--enable-hailo-probes). */
function requireProbeBuild(): void
{
    if (! defined('HAILO_PROBES')) {
        test()->markTestSkipped('ext-hailo is not a probe build (configure --enable-hailo-probes): HAILO_PROBES is undefined');
    }
}

/**
 * Runs $code in a child of this PHP, with no ini file and ext-hailo alone. $siteOff names the
 * refusal that PHP_HAILO_PROBE_OFF turns off; null keeps every one.
 *
 * @return array{signal: ?int, threw: ?string, survived: bool}
 */
function hailoChild(string $code, ?string $siteOff = null): array
{
    $script = "try {\n{$code}\n} catch (Throwable \$t) { echo \"\\nREFUSED \", get_class(\$t), ': ', \$t->getMessage(), \"\\n\"; }\necho \"\\nSURVIVED\\n\";";
    $env = ['HAILORT_LOGGER_PATH' => 'NONE'] + getenv();
    unset($env['PHP_HAILO_PROBE_OFF']);
    if (! is_null($siteOff)) {
        $env['PHP_HAILO_PROBE_OFF'] = $siteOff;
    }

    $process = proc_open([PHP_BINARY, '-n', '-d', 'extension=' . ini_get('extension_dir') . '/hailo.so', '-r', $script],
        [0 => ['file', '/dev/null', 'r'], 1 => ['pipe', 'w'], 2 => ['file', '/dev/null', 'w']], $pipes, null, $env);
    $stdout = (string) stream_get_contents($pipes[1]);
    fclose($pipes[1]);
    while (($status = proc_get_status($process))['running']) {
        usleep(10_000);
    }
    proc_close($process);

    return [
        'signal' => $status['signaled'] ? $status['termsig'] : null,
        'threw' => preg_match('/^REFUSED (.*)$/m', $stdout, $m) === 1 ? $m[1] : null,
        'survived' => str_contains($stdout, "\nSURVIVED\n"),
    ];
}
