<?php

declare(strict_types=1);

// Site hailort-no-native (outcome 1): a float size raises a deprecation while the constructor is still
// reading its arguments, and the error handler finds the object in the backtrace before it has its
// C++ object.

beforeEach(fn () => requireProbeBuild());

it('refuses an object whose constructor has not finished, a NULL dereference (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        set_error_handler(function (): bool {
            foreach (debug_backtrace() as $frame) {
                if (($frame['object'] ?? null) instanceof hailort\MemoryView) {
                    $frame['object']->size();
                }
            }

            return true;
        });
        new hailort\MemoryView(1.5, 4);
        PHP;

    expect(hailoChild($code)['threw'])->toBe('Error: hailort\MemoryView has no native object')
        ->and(hailoChild($code, 'hailort-no-native')['signal'])->toBeIn([PROBE_SIGSEGV, PROBE_SIGBUS]);
});
