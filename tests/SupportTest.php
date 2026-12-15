<?php

declare(strict_types=1);

it('has every function and class that bindings.json and SUPPORT.md list', function (): void {
    $root = dirname(__DIR__);
    $bindings = json_decode((string) file_get_contents("{$root}/bindings.json"), true);
    $support = (string) file_get_contents("{$root}/SUPPORT.md");
    $newer = defined('HAILO_CLOCK_FREQUENCY_DEFAULT') ? [] : file("{$root}/tools/since-5.5.txt", FILE_IGNORE_NEW_LINES);

    $functions = array_diff($bindings['symbols'], $newer);

    expect(array_filter($functions, static fn (string $f): bool => ! function_exists($f)))->toBe([])
        ->and(array_filter($bindings['symbols'], static fn (string $f): bool => ! str_contains($support, "`{$f}`")))->toBe([])
        ->and(array_filter($bindings['classes'], static fn (string $c): bool => ! class_exists($c)))->toBe([]);
});
