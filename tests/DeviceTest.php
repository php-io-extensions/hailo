<?php

declare(strict_types=1);

use hailort\{Hef, hailort_error};

it('opens the chip, identifies it and releases it', function (): void {
    requireDevice();

    expect(hailo_create_vdevice(null, $vdevice))->toBe(HAILO_SUCCESS);
    $count = 4;
    expect(hailo_get_physical_devices($vdevice, $devices, $count))->toBe(HAILO_SUCCESS)
        ->and($count)->toBe(count($devices));

    expect(hailo_identify($devices[0], $identity))->toBe(HAILO_SUCCESS)
        ->and($identity->fw_version->major)->toBeGreaterThanOrEqual(5)
        ->and(hailo_get_chip_temperature($devices[0], $temperature))->toBe(HAILO_SUCCESS)
        ->and($temperature->ts0_temperature)->toBeGreaterThan(0.0);

    expect(hailo_release_vdevice($vdevice))->toBe(HAILO_SUCCESS)
        ->and($vdevice->pointer())->toBe(0)
        ->and($devices[0]->pointer())->toBe(0);
});

/* HailoRT's notification_callback_example. */
it('sets and removes a notification callback', function (): void {
    requireDevice();
    hailo_create_vdevice(null, $vdevice);
    $count = 4;
    hailo_get_physical_devices($vdevice, $devices, $count);
    $id = HAILO_NOTIFICATION_ID_HEALTH_MONITOR_OVERCURRENT_ALARM;

    $set = hailo_set_notification_callback($devices[0], static function (): void {}, $id, 0);

    expect($set)->toBe(HAILO_SUCCESS)
        ->and(hailo_remove_notification_callback($devices[0], $id))->toBe(HAILO_SUCCESS)
        ->and(hailo_release_vdevice($vdevice))->toBe(HAILO_SUCCESS);
});

it('throws hailort_error with the status for a model file that is not there', function (): void {
    expect(fn () => Hef::create('/no/such/model.hef'))
        ->toThrow(fn (hailort_error $e) => expect($e->getCode())->toBe(HAILO_OPEN_FILE_FAILURE));
});
