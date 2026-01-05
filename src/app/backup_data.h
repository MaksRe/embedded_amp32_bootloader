
#ifndef BACKUP_DATA_H
#define BACKUP_DATA_H

#include "drivers/mcu.h"

    // Должно соответствовать BAKPR_DATA_T
    typedef enum {
        BKPR_RESET_TYPE = ((uint16_t)0x0004) // тип сброса МК
    } backup_data_e;

    void backup_data_init(void);

    static inline void backup_data_set(backup_data_e bdata, uint16_t data)
    {
        BAKPR_ConfigBackupRegister((BAKPR_DATA_T)bdata, data);
    }

    static inline uint16_t backup_data_get(backup_data_e bdata)
    {
        return BAKPR_ReadBackupRegister((BAKPR_DATA_T)bdata);
    }

#endif
