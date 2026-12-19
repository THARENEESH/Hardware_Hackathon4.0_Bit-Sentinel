/* DrillGuard startup orchestration; hardware belongs to the platform runtime. */
#include "app.h"
#include "drillguard_port.h"
void app_start(void)
{
    drillguard_port_start();
}
