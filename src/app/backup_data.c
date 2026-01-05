
#include "backup_data.h"

void backup_data_init(void)
{
    RCM_EnableAPB1PeriphClock(RCM_APB1_PERIPH_BAKR);
    RCM_EnableAPB1PeriphClock(RCM_APB1_PERIPH_PMU);
    PMU_EnableBackupAccess();
}
