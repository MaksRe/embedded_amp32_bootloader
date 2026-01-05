/**
 *
 *
 */

#ifndef _ADC_H_
#define _ADC_H_

    #include "mcu.h"

    #define ADC_MODULE (ADC1)

    // Насйтроки регулярного канала с обработкой по требованию
    #define ADC_REG_CHAN_PORT       (GPIOA)
    #define ADC_REG_CHAN_PIN        (GPIO_PIN_1)
    #define ADC_REG_CHAN            (ADC_CHANNEL_1)
    #define ADC_REG_CHAN_RANK       (1)

    // Найстройки инъективного канала 
    /*
    #define ADC_INJ_CHAN_PORT       (GPIOA)
    #define ADC_INJ_CHAN_PIN        (GPIO_PIN_1)
    #define ADC_INJ_CHAN            (ADC_CHANNEL_1)
    #define ADC_INJ_CHAN_RANK       (1)
    */

    typedef void(* callback_after_conversion)(uint16_t result);
    
    void drv_adc_regular_init(callback_after_conversion regular_channel_handler);
    
    void start_сonvert_regular_chan(void);
    void start_сonvert_inject_chan(void);
    
#endif
