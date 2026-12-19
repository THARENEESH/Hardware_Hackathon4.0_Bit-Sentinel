<!-- FirmGen source overview v1 -->
# drillguard

Source-based overview for the generated esp32 firmware. This page records the current source structure and statically identified interfaces. Building the firmware or generating this report does not establish runtime correctness.

Target: `esp32s3`.

Application entry source: `main/entry.c`.

## Modules and runtime entry points

- `app` — app (application, 2 source/header files).
- `bsp` — bsp (board, 2 source/header files).
- `configs` — configs (configuration, 4 source/header files).
- `interfaces` — interfaces (module, 1 source/header files).
- `main` — main (entrypoint, 1 source/header files).
- `modules` — modules (module, 4 source/header files).
- `osal` — osal (abstraction, 1 source/header files).
- `platforms/esp32` — platforms/esp32 (platform, 2 source/header files).
- `utils/helpers` — utils/helpers (utility, 2 source/header files).
- `utils/logger` — utils/logger (utility, 2 source/header files).
- Runtime entry `motion_publish` — motion_uart in `firmware/platforms/esp32/drillguard_port.c:495`.
- Runtime entry `motion_run` — motion_io in `firmware/platforms/esp32/drillguard_port.c:502`.

## Pins and interfaces found in source

- `GPIO1` — CURRENT GPIO (GPIO 1, APP_CURRENT_GPIO) (gpio_input) at `firmware/configs/app_config.h:14`.
- `GPIO7` — RPM GPIO (GPIO 7, APP_RPM_GPIO) (gpio_input) at `firmware/configs/app_config.h:15`.
- `GPIO6` — CYCLE GPIO (GPIO 6, APP_CYCLE_GPIO) (gpio_input) at `firmware/configs/app_config.h:16`.
- `GPIO15` — GREEN GPIO (GPIO 15, APP_GREEN_GPIO) (gpio_input) at `firmware/configs/app_config.h:17`.
- `GPIO16` — RED GPIO (GPIO 16, APP_RED_GPIO) (gpio_input) at `firmware/configs/app_config.h:18`.
- `GPIO17` — BUZZER GPIO (GPIO 17, APP_BUZZER_GPIO) (gpio_input) at `firmware/configs/app_config.h:19`.
- i2c_device — `firmware/configs/app_config.h`.
- timer_node — `firmware/platforms/esp32/drillguard_port.c`.

This is a static inventory, not verified wiring. Check the Firmware Topology panel and board wiring for unresolved connections.

## Build, flash, and documentation

Open this project in FirmGen and select its configured board/toolchain. Use **Build** to compile, **Flash** to program the connected board, and **Monitor** to inspect UART output. Debug/Production telemetry switching rebuilds and reflashes the firmware.

The API report is in `api/html/index.html` beside this overview. Review application behavior on hardware separately. Expand this overview with intended behavior, operating instructions, and validation evidence as these become available.

## Analyzed source inventory

- `CMakeLists.txt`
- `firmware/app/app.c`
- `firmware/app/app.h`
- `firmware/bsp/board.c`
- `firmware/bsp/board.h`
- `firmware/configs/app_config.h`
- `firmware/configs/build_config.h`
- `firmware/configs/feature_config.h`
- `firmware/configs/platform_config.h`
- `firmware/interfaces/drillguard_port.h`
- `firmware/modules/drillguard.c`
- `firmware/modules/drillguard.h`
- `firmware/modules/motion_metrics.c`
- `firmware/modules/motion_metrics.h`
- `firmware/osal/osal.h`
- `firmware/platforms/esp32/drillguard_port.c`
- `firmware/platforms/esp32/osal_freertos.c`
- `firmware/utils/helpers/helpers.c`
- `firmware/utils/helpers/helpers.h`
- `firmware/utils/logger/logger.c`
- `firmware/utils/logger/logger.h`
- `main/CMakeLists.txt`
- `main/entry.c`
- `main/firmgen_sources.cmake`
- `sdkconfig`
- `sdkconfig.defaults`
