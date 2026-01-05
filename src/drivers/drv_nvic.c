
#include "drivers/drv_nvic.h"

void drv_nvic_init(void)
{
    NVIC_ConfigPriorityGroup(NVIC_PRIORITY_GROUP_2);
}
