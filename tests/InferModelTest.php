<?php

declare(strict_types=1);

use hailort\VDevice;

/* HailoRT's async_infer_basic_example, after the same frame run synchronously. */
it('runs a model on the chip, waiting for it and through a callback', function (): void {
    $hef = requireModel('HAILO_TEST_HEF');
    $model = VDevice::create()->create_infer_model($hef);
    $configured = $model->configure();
    $bindings = $configured->create_bindings();

    /* Every buffer stays referenced until the runs are over. */
    $inputs = $outputs = [];
    foreach ($model->get_input_names() as $name) {
        $inputs[$name] = new HailoMemory($model->input($name)->get_frame_size());
        $inputs[$name]->fill(128);
        expect($bindings->input($name)->set_buffer($inputs[$name]->view()))->toBe(HAILO_SUCCESS);
    }
    foreach ($model->get_output_names() as $name) {
        $outputs[$name] = new HailoMemory($model->output($name)->get_frame_size());
        expect($bindings->output($name)->set_buffer($outputs[$name]->view()))->toBe(HAILO_SUCCESS);
    }

    expect($configured->run($bindings, 5000))->toBe(HAILO_SUCCESS);
    $first = array_map(static fn (HailoMemory $m): string => $m->bytes(), $outputs);

    array_map(static fn (HailoMemory $m) => $m->fill(0), $outputs);
    $status = null;
    $job = $configured->run_async($bindings, static function ($info) use (&$status): void {
        $status = $info->status;
    });
    expect($job->wait(5000))->toBe(HAILO_SUCCESS);
    for ($i = 0; $i < 1000 && is_null($status); $i++) {
        usleep(1000);
    }

    expect($status)->toBe(HAILO_SUCCESS)
        ->and(array_map(static fn (HailoMemory $m): string => $m->bytes(), $outputs))->toBe($first);
});

it('keeps the device for as long as a model configured on it lives', function (): void {
    $hef = requireModel('HAILO_TEST_HEF');
    $device = VDevice::create();
    $model = $device->create_infer_model($hef);
    $configured = $model->configure();
    $shape = $model->input()->shape();
    unset($device, $model);

    expect($shape->width * $shape->height * $shape->features)->toBeGreaterThan(0)
        ->and($configured->get_async_queue_size())->toBeGreaterThan(0);
});
