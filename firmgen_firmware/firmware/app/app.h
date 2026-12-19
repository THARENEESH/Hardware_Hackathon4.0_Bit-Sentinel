/* Application startup contract; no peripheral ownership. */
#ifndef APP_H
#define APP_H
/** @brief Starts the platform runtime once from app_main task context.
 * Hardware errors are handled by the platform; no return status or allocation ownership.
 */
void app_start(void);
#endif
