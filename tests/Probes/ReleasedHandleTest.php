<?php

declare(strict_types=1);

// Site hailo-released-handle (outcome 1): a released handle's pointer is NULL. HailoRT answers NULL
// with HAILO_INVALID_ARGUMENT everywhere but in the calls tools/generate.php lists in UNCHECKED.

beforeEach(fn () => requireProbeBuild());

it('refuses a released device, which HailoRT dereferences (SIGSEGV) without the refusal', function (): void {
    requireDevice();
    $code = 'hailo_create_vdevice(null, $v); hailo_release_vdevice($v); $n = 1; hailo_get_physical_devices($v, $d, $n);';

    expect(hailoChild($code)['threw'])->toBe('ValueError: hailo_get_physical_devices(): Argument #1 ($vdevice) hailo_vdevice has been released')
        ->and(hailoChild($code, 'hailo-released-handle')['signal'])->toBeIn([PROBE_SIGSEGV, PROBE_SIGBUS]);
});

it('refuses a released model, which HailoRT dereferences (SIGSEGV) without the refusal', function (string $call): void {
    $hef = var_export(requireModel('HAILO_TEST_HEF'), true);
    $code = "hailo_create_hef_file(\$h, {$hef}); hailo_release_hef(\$h); \$n = 4; {$call}(\$h, null, false, HAILO_FORMAT_TYPE_AUTO, \$p, \$n);";

    expect(hailoChild($code)['threw'])->toContain('hailo_hef has been released')
        ->and(hailoChild($code, 'hailo-released-handle')['signal'])->toBeIn([PROBE_SIGSEGV, PROBE_SIGBUS]);
})->with(['hailo_hef_make_input_vstream_params', 'hailo_hef_make_output_vstream_params']);
