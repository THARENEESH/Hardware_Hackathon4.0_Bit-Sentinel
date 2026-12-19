/* Motion runtime lifecycle boundary; hardware resources are platform-owned. */
#ifndef DRILLGUARD_PORT_H
#define DRILLGUARD_PORT_H
/**
 * @brief Starts IR RPM, MPU6050 acquisition, SSD1306 display and UART reporting.
 *
 * Creates one I2C-owner task and one queued UART publisher. Initialization and
 * device recovery run inside the owner task. Startup allocation failures are
 * logged and rolled back before returning. Runtime handles remain until reset.
 * No ADC, temperature conversion, buzzer or networking is started.
 * @pre Call once from application task context, not concurrently or from ISR.
 * @post Repeated calls do nothing, including after startup failure.
 * @note Returns after task creation; does not establish sensor health. Task and
 * driver startup allocations are bounded, held until reset, and never resized.
 */
void drillguard_port_start(void);
#endif
