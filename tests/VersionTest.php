<?php

declare(strict_types=1);

it('reports the extension version and the HailoRT it linked', function (): void {
    expect(hailo_get_library_version($version))->toBe(HAILO_SUCCESS);
    $hailort = "{$version->major}.{$version->minor}.{$version->revision}";

    ob_start();
    phpinfo(INFO_MODULES);
    $info = ob_get_clean();

    expect(phpversion('hailo'))->toBe('0.11.0')
        ->and(version_compare($hailort, '5.3.0', '>='))->toBeTrue()
        ->and($info)->toContain("HailoRT version => {$hailort}");
});

it('names a status', function (): void {
    expect(hailo_get_status_message(HAILO_SUCCESS))->toBe('HAILO_SUCCESS')
        ->and(hailo_get_status_message(HAILO_INVALID_ARGUMENT))->toBe('HAILO_INVALID_ARGUMENT');
});
