
#include <drivers/drv_clocks.h>

#include "HSDI/charon_interface_clock.h"

uint32_t charon_interface_clock_getTime(void)
{
    return drv_clocks_get_runtime();
}

uint32_t charon_interface_clock_getTimeElapsed(uint32_t timestamp)
{
    return drv_clocks_get_runtime() - timestamp;
}
