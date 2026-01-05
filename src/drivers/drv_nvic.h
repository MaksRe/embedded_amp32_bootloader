
#ifndef _DRV_NVIC_H_
#define _DRV_NVIC_H_

    #include "mcu.h"

    #define NVIC_CAN_RX_GROUP           (0)
    #define NVIC_CAN_TX_GROUP           (0)
    #define NVIC_SPI_EEPROM_GROUP       (0)
    #define NVIC_ADC_REG_GROUP          (1)
    #define NVIC_EVENT_TIMER_GROUP      (2)
    #define NVIC_FUEL_TIMER_GROUP       (2)

    #define NVIC_CAN_RX_SUBGROUP        (0)
    #define NVIC_CAN_TX_SUBGROUP        (1)
    #define NVIC_SPI_EEPROM_SUBGROUP    (2)
    #define NVIC_ADC_REG_SUBGROUP       (0)
    #define NVIC_EVENT_TIMER_SUBGROUP   (1)
    #define NVIC_FUEL_TIMER_SUBGROUP    (2)

    void drv_nvic_init(void);

#endif
