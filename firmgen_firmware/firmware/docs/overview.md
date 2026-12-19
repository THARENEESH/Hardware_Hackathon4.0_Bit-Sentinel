# DrillGuard motion monitor — source review

## Primary console update
Primary console is now native USB Serial/JTAG, corresponding to the previously
identified COM9 interface (VID 303A, PID 1001). sdkconfig.defaults explicitly
disables the default UART console and selects USB Serial/JTAG with no secondary
console. Reconfiguration confirmed USB console enabled and UART console number -1.
Build succeeded after defaults cleanup (44.3 s). No sensor logic or GPIO assignments
were changed. No flashing, erasing or device access was performed. Earlier UART0
references below describe the previous configuration; application ESP_LOG output
now targets USB Serial/JTAG once this image is explicitly authorized and flashed.
COM9 is a Windows host port, not a firmware configuration value. USB pins19/20
are dedicated to the native interface, not assigned to sensor peripherals.

## Flash-size correction
Flash configuration was changed from 8 MB to 4 MB through sdkconfig.defaults and
reconfiguration. Targeted generated configuration confirms 4 MB selected and 8 MB
disabled. Rebuild succeeded (109.5 s). GPIO assignments and sensor logic were not
changed. No flash or device access was performed.

The rebuilt binary partition table was decoded read-only: NVS offset 0x9000,
size 0x6000; phy_init offset 0xF000, size 0x1000; factory offset 0x10000,
size 0x100000. Highest partition end is 0x110000, below the 4 MB limit
0x400000. The standard single-app layout is retained.

## Evidence
This revision compiled and linked successfully for ESP32-S3 (26.5 s final build).
The initial compile exposed FreeRTOS header ordering; that was corrected and
syntax checking passed for both changed C sources before the successful rebuild.
No host behavior tests, flash, monitor or hardware access was performed.
Build success does not establish measurement accuracy or runtime timing.

## Hardware and scope
User wiring: IR GPIO7, one falling pulse per revolution; shared I2C SDA8/SCL9,
MPU6050 0x68 and SSD1306 128x64 0x3C. UART0 remains configured at 115200 baud,
TX43/RX44. PRD specifies 3.3 V module logic and common ground. Verify IR output
is 3.3 V-safe and I2C pull-ups exist to 3.3 V; internal pull-ups supplement them.
No temperature conversion, ADC/ACS712, buzzer, external LEDs, Wi-Fi or backend
is initialized. Legacy files and constants remain inactive.

## Files and ownership
- app/app.c: unchanged startup call.
- interfaces/drillguard_port.h: asynchronous startup lifecycle contract.
- platforms/esp32/drillguard_port.c: GPIO pulse ISR, timer-driven acquisition,
  I2C device configuration, SSD1306 bitmap rendering and queued UART publisher.
- modules/motion_metrics.c/.h: new SDK-independent Welford variance estimator.
- configs/app_config.h: 100 Hz cadence, window size, recovery/report timing.
- bsp/board.h: existing declarative signal mapping, unchanged.

## Measurements
RPM is 60 million divided by the average of up to four accepted periods in
microseconds at one pulse/revolution. Reject intervals below 400 us; accept the
boundary. At 1.2 s without pulses, show zero. Before two pulses show unavailable.
Restart after a stop requires two fresh edges. IR electrical disconnection cannot
be distinguished from a stopped shaft. Pulse ring access uses a cross-core lock;
no I2C, allocation or logging occurs in the ISR. Four periods sum below 4.8 million
microseconds, within uint32_t. Timestamps use 64-bit monotonic microseconds.

MPU WHO_AM_I must equal 0x68. PLL clock, DLPF=3 (approximately 42/44 Hz), divider=9,
+/-8 g and +/-1000 degrees/second are configured. Burst reads INT_STATUS and
acceleration/temperature/gyro registers coherently; temperature bytes are ignored.
Acceleration scale is 4096 counts/g; gyro scale is 32.8 counts/(degree/second).
No-data-ready observations do not enter the window. Near-rail raw readings set
saturated and invalidate vibration. Raw vectors remain available with that flag.

Vibration is sqrt(var_x + var_y + var_z), population variance in g RMS after
window mean subtraction. Non-overlapping 100-sample windows target one second.
A failed or non-fresh read, missed timer notification, gap above 15 ms or saturation
resets the partial window and invalidates prior RMS. Completed RMS is retained
between valid windows. Missing data is NAN with explicit validity, not fake zero.
This is not calibrated velocity, displacement, tool health or high-frequency
spindle vibration analysis. A 100 Hz stream cannot represent vibration above 50 Hz.

## Scheduling and recovery
An ESP timer posts task notifications every 10 ms; it performs no bus I/O. The
single owner reads MPU first and attempts at most one OLED/recovery transaction
when its elapsed work is no more than 4 ms. A 33-byte packet at 100 kHz takes
about 3.1 ms nominally. Timeouts are 5 ms per SDK call; actual RTOS timeout
rounding, timing jitter and sensor-clock drift remain unmeasured. No catch-up
samples are fabricated. MPU data-ready can occasionally be absent because the
MCU and sensor clocks are independent; this resets the RMS window conservatively.

The OLED uses a static 1024-byte frame, centered 5x7 text, and 32-byte chunks.
Refresh and UART publication target 500 ms; OLED work yields to MPU work, so
refresh can be slower under faults. Display shows RPM, V in G RMS, and MPU status.
Unavailable measurements use --. MPU and OLED failures recover independently
on a 3-second schedule; configuration progresses one register per tick. Unlike
the initial plan, startup uses this same rate-limited recovery rather than three
blocking attempts: it avoids delaying the other sensor. Initial recovery begins
after approximately 3 seconds. Address 0x3D is not tried. MPU identity reads are
the detection operation; OLED uses an address probe. Bus allocation/device-handle
registration failures require reset; only device communication failures retry.

The UART queue is length one and overwrites old snapshots. Publisher blocks
intentionally waiting for new snapshots; UART cannot block acquisition. Diagnostic
transition logs still occur in acquisition, so hard real-time behavior is not
claimed. Timer startup failure logs a fatal error and retains initialized hardware
until reset. Runtime startup SDK/task allocations are bounded and never resized.

## Pending validation
Build only completed; host cases still owed: constant gravity => zero AC RMS;
alternating +/-1 g X, constant Y/Z => 1 g RMS at window completion; null and nonfinite
inputs; invalid window size; saturation; window reset after gap. RPM: 399/400 us,
1.2 s boundary, startup, restart, four-period average and ISR/task races. Hardware:
MPU readback and independent rate reference; gyro orientation and static zero;
OLED visible text; IR RPM versus tachometer; missing/reconnected MPU/OLED;
I2C timeout and common-bus fault; UART backpressure. No test results exist.
Review of strict warnings, SDK lifecycle, timing and actual source reachability
remains pending compilation. Build success alone will not settle these tests.
