# DrillGuard — IR RPM, MPU6050 and OLED

Review-only firmware for ESP32-S3. IR input GPIO7 measures one falling pulse per
revolution. MPU6050 0x68 and SSD1306 128x64 0x3C share SDA8/SCL9 at 100 kHz.

The OLED shows RPM, basic three-axis AC acceleration RMS in g, and MPU status.
The primary USB Serial/JTAG console (previously identified as COM9 on Windows)
reports acceleration in g, gyro in degrees/second, RPM,
vibration, saturation and validity. Missing readings are unavailable, not zeros.
No temperature conversion, ACS712, buzzer, Wi-Fi, Flask or Firebase is started.

See [overview](docs/overview.md) for files, timing, units, failure handling and
unexecuted validation cases. This revision compiled and linked successfully for
ESP32-S3 after fixing FreeRTOS header ordering; syntax checking passed for the
platform runtime and portable metrics module. No host behavior tests or hardware
observations exist. Nothing was flashed. Hardware testing requires separate approval.
