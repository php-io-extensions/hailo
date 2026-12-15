<div align="center" id="header">

<h1>ext-hailo</h1>

<h3>HailoRT bound 1:1 into PHP 8.4+: the C API, and the C++ classes that run models</h3>


[![CI](https://img.shields.io/github/actions/workflow/status/php-io-extensions/hailo/ci.yml?style=flat-square&label=CI)](https://github.com/php-io-extensions/hailo/actions/workflows/ci.yml)
[![Packagist](https://img.shields.io/packagist/v/php-io-extensions/hailo?style=flat-square)](https://packagist.org/packages/php-io-extensions/hailo)
[![PHP](https://img.shields.io/packagist/dependency-v/php-io-extensions/hailo/php?style=flat-square&label=PHP)](https://packagist.org/packages/php-io-extensions/hailo)
[![License](https://img.shields.io/github/license/php-io-extensions/hailo?style=flat-square)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-linux_%7C_macos-blue?style=flat-square&logo=linux&logoColor=white)](https://github.com/hailo-ai/hailort)
[![OKF](https://img.shields.io/badge/OKF-0.2-6f42c1?style=flat-square&label=knowledge%20bundle)](.okf/index.md)
[![PIE](https://img.shields.io/badge/PIE-installable-4f5b93?style=flat-square&logo=php&logoColor=white)](https://github.com/php/pie)

</div>

A Hailo is a chip that runs neural networks, so the CPU does not have to. <b>HailoRT</b> is Hailo's library for it: it loads a compiled model (a `.hef` file) onto the chip, hands it frames, and returns the answers.

<b>The only problem?</b> PHP can't reach it. This extension binds HailoRT under its own names: every function of `hailort.h`, and the C++ classes for running models (`hailort\`) and for language, vision and speech models (`hailort\genai\`). A frame is an integer address and a size, so no pixel passes through PHP.

## Basic usage

```php
<?php

use hailort\{MemoryView, VDevice};

// A detection model that sorts out its own boxes, such as Hailo's YOLOv8n.
$model = VDevice::create()->create_infer_model('yolov8n.hef');
$output = $model->output();
$output->set_format_type(HAILO_FORMAT_TYPE_FLOAT32);
$output->set_nms_score_threshold(0.4);
$in = $model->input()->get_frame_size();
$out = $output->get_frame_size();
$classes = $output->get_nms_shape()->number_of_classes;

// Any address works: a mapped camera frame, or memory HailoRT allocates, as here.
// The 16 spare bytes are for reading the last class's count as the start of a rectangle.
hailo_allocate_buffer($in, new hailo_buffer_parameters_t, $frame);
hailo_allocate_buffer($out + 16, new hailo_buffer_parameters_t, $answer);

$configured = $model->configure();
$bindings = $configured->create_bindings();
$bindings->input()->set_buffer(new MemoryView($frame, $in));
$bindings->output()->set_buffer(new MemoryView($answer, $out));
echo hailo_get_status_message($configured->run($bindings, 1000)), "\n";   // HAILO_SUCCESS

// For each class in turn: a float count, then that many boxes.
for ($class = 0, $at = $answer; $class < $classes; $class++) {
    $count = (int) hailo_rectangle_t::fromPointer($at)->y_min;
    for ($at += 4; $count > 0; $count--, $at += 20) {
        $box = hailo_bbox_float32_t::fromPointer($at);
        printf("class %d: %.2f at %.2f, %.2f\n", $class, $box->score, $box->x_min, $box->y_min);
    }
}

$configured->shutdown();
hailo_free_buffer($frame);
hailo_free_buffer($answer);
```

## Tested hardware

YOLOv8n at 640 x 640, one frame at a time from PHP, with `run()`:

| Hailo-10H | Host | HailoRT | Per frame |
|---|---|---|---|
| ASUS UGen300, USB (1.5 A port) | Apple Silicon Mac | 5.3.0, community port | 16 ms |
| PCIe | Raspberry Pi 5 | 5.5.0 | 18 ms |

The PCIe one has also run a language model, Gemma 4, through `hailort\genai\`. The vision-language and speech classes compile, and have not been run on a chip.

## Requirements

- PHP 8.4 or newer, NTS or ZTS, with `phpize` and `php-config`.
- A C compiler and a C++17 compiler.
- HailoRT 5.3.0 or newer. The sources are generated from 5.5.0. The five clock frequency functions 5.5.0 added are present when the installed HailoRT has them.
- To run a model: a Hailo, with the driver and firmware that match the installed HailoRT.

```bash
# Debian Trixie, Ubuntu 24.04, Raspberry Pi OS
sudo apt install build-essential php8.4-dev

# macOS, Apple Silicon, for a USB Hailo
xcode-select --install
brew install cmake git pkgconf libusb
```

Hailo publishes no HailoRT for macOS. `install-macos.sh` builds [a community port of 5.3.0](https://github.com/relaxcloud-cn/hailort-macos-usb), pinned by commit.

#### The ASUS UGen300 USB stick on macOS

1. Once, on Linux: [ASUS's firmware update](https://github.com/Asus-UGen-Series/UGen300-USB-Firmware-Upgrade). A factory stick answers `HAILO_INVALID_FIRMWARE` until then.
2. Every time it is plugged in: upload its runtime with [ugen300-loader](https://github.com/DavidAlpha89/ugen300-loader), `ugen300-loader rfs-upload`. The stick keeps the runtime in memory, so it is gone when the power is. Before the upload, HailoRT finds no device.
3. `ugen300-loader probe` prints `Mode: runtime` when the stick is ready. Trust it over `rfs-upload`, which can say the runtime did not appear when it did.

Use a USB-C port that supplies 3 A. On a 1.5 A port the stick works, and HailoRT warns that it may run at reduced performance.

## Installation

### Install script

The scripts install HailoRT when it is missing, then the extension.

```bash
git clone https://github.com/php-io-extensions/hailo.git
cd hailo

./install-debian-trixie.sh             # the HailoRT in /usr/local or /usr, or v5.5.0 built from source; then the php on PATH
./install-macos.sh                     # HailoRT 5.3.0 into /usr/local or $HOME/.local, then Homebrew php@8.4 and php@8.4-zts
./install-macos.sh /path/to/bin/php    # specific PHP binaries
```

`HAILORT_TAG=v5.3.0 ./install-debian-trixie.sh` builds another HailoRT, for a machine whose driver and firmware are that version.

### With PHP PIE, when HailoRT is installed

```bash
pie install php-io-extensions/hailo
```

### Manually (phpize)

```bash
phpize
./configure --with-hailo=/path/to/prefix   # the directory that contains include/hailo/hailort.h
make -j"$(nproc 2>/dev/null || sysctl -n hw.ncpu)"
sudo make install
```

Then add `extension=hailo.so` to your `php.ini`, or to a file in the scan directory `php --ini` reports.

### Verify

```console
$ php --ri hailo

hailo

hailo support => enabled
Version => 0.11.0
HailoRT version => 5.5.0
```

## API

152 C functions and 167 C++ methods. [SUPPORT.md](SUPPORT.md) lists each one, and the knowledge bundle starts at [`.okf/index.md`](.okf/index.md).

**On a Hailo-10H, run models through the C++ classes.** HailoRT answers `HAILO_NOT_IMPLEMENTED` to `hailo_configure_vdevice()` there and names `InferModel` as the way in. The C functions cover the device, its power and clocks, the model file, and the structs results come back in.

### Translations

- **Buffers** are an `int` address and a size, or a `hailort\MemoryView` of the two. The memory is yours, and stays valid until HailoRT is done with it.
- **C functions** return their `hailo_status` as an `int`. Out-parameters are by reference.
- **C++ methods** that return `hailo_status` return it as an `int`. Those that return `Expected<T>` return the value, or throw `hailort\hailort_error` with the status as its code.
- **Structs** are classes with the C field names. `fromPointer()` copies one from an address.
- **Handles** are classes with `pointer()` and `fromPointer()`. A released handle's `pointer()` is `0`.
- **Callbacks** run on the PHP thread, at its next interrupt point, whichever thread HailoRT called from.
- **Lifetimes:** a model keeps its device, and a configured model keeps both, in whatever order PHP frees them.

## License

MIT. HailoRT is MIT. See [LICENSE](LICENSE).
