<?php

declare(strict_types=1);

// Sites hailo-list-count and hailo-struct-count (outcome 1): HailoRT reads as many elements as it is
// told, and cannot know the length of the list or the C array they are in.

beforeEach(fn () => requireProbeBuild());

it('refuses a count past the list, which HailoRT reads past (SIGSEGV) without the refusal', function (): void {
    $code = 'hailo_release_input_vstreams([], 1 << 20);';

    expect(hailoChild($code)['threw'])->toBe('ValueError: hailo_release_input_vstreams(): Argument #2 ($inputs_count) must be between 0 and the length of argument #1 ($input_vstreams)')
        ->and(hailoChild($code, 'hailo-list-count')['signal'])->toBeIn([PROBE_SIGSEGV, PROBE_SIGBUS]);
});

it('refuses more planes than a picture has, which HailoRT reads past (SIGSEGV) without the refusal', function (): void {
    $hef = var_export(requireModel('HAILO_TEST_HEF'), true);
    $code = <<<PHP
        \$model = hailort\\VDevice::create()->create_infer_model({$hef});
        \$configured = \$model->configure();
        \$bindings = \$configured->create_bindings();
        \$in = \$model->input()->get_frame_size();
        \$out = \$model->output()->get_frame_size();
        hailo_allocate_buffer(\$in, new hailo_buffer_parameters_t, \$frame);
        hailo_allocate_buffer(\$out, new hailo_buffer_parameters_t, \$result);
        \$bindings->output()->set_buffer(new hailort\\MemoryView(\$result, \$out));
        \$plane = new hailo_pix_buffer_plane_t;
        \$plane->user_ptr = \$frame;
        \$plane->bytes_used = \$plane->plane_size = \$in;
        \$picture = new hailo_pix_buffer_t;
        \$picture->planes = [\$plane];
        \$picture->number_of_planes = 1 << 24;
        \$bindings->input()->set_pix_buffer(\$picture);
        \$configured->run(\$bindings, 1000);
        PHP;

    expect(hailoChild($code)['threw'])->toBe('ValueError: hailo_pix_buffer_t::$number_of_planes must be between 0 and 4')
        ->and(hailoChild($code, 'hailo-struct-count')['signal'])->toBeIn([PROBE_SIGSEGV, PROBE_SIGBUS]);
});
