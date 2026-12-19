/* DrillGuard board facts from the user-supplied schematic pinout. No I/O ownership. */
#ifndef BOARD_H
#define BOARD_H
#include "app_config.h"
#define BOARD_NAME "glyph-s3-drillguard"
#define BOARD_I2C_SDA_GPIO APP_I2C_SDA_GPIO
#define BOARD_I2C_SCL_GPIO APP_I2C_SCL_GPIO
#define BOARD_RPM_GPIO APP_RPM_GPIO
#define BOARD_CYCLE_GPIO APP_CYCLE_GPIO
#define BOARD_GREEN_GPIO APP_GREEN_GPIO
#define BOARD_RED_GPIO APP_RED_GPIO
#define BOARD_BUZZER_GPIO APP_BUZZER_GPIO
/* LED anodes and NPN base drive are active high; IR2 DO is active low. */
#define BOARD_ALERT_ACTIVE_LEVEL 1
#define BOARD_ALERT_INACTIVE_LEVEL 0
#define BOARD_CYCLE_ACTIVE_LEVEL 0
/** @brief Returns the build's board identity; static borrowed string, no I/O. @return Board name. */
const char *board_name(void);
#endif
