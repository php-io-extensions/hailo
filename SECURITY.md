# Security Policy

## Supported versions

ext-hailo is pre-1.0. No 0.x release receives security fixes or advisories; fixes land in the
next release line. Security support starts with 1.0.

| Version | Security fixes |
|---------|----------------|
| < 1.0   | No             |

## Reporting a vulnerability

Please don't open a public issue for a security problem.

Report it privately through GitHub: the **Report a vulnerability** button on the
[php-io-extensions/hailo](https://github.com/php-io-extensions/hailo) repository's **Security** tab.
If that isn't available, email **info@projectsaturnstudios.com**.

Include what you found, the affected version, your platform and CPU, PHP build (NTS or ZTS), and
steps to reproduce (`php --ri hailo` shows the extension version and the HailoRT version it linked).

A defect in HailoRT belongs with that project. Report it here as well when ext-hailo
should guard against it.

## Security model

ext-hailo does not check the buffers it is given. A frame buffer is an integer address with a size,
and the binding passes both to HailoRT. The caller vouches for the address, the size, and that the
memory stays valid until HailoRT is done with it. For an asynchronous call that is when its
callback runs.

HailoRT's status codes pass through. The extension declines a native call only where making it
would cause memory unsafety, uncatchable process death, or VM corruption, and each such site has a
probe on a real build.

A HEF is a compiled model that HailoRT parses and loads onto the device. Load only HEF files you
trust.
