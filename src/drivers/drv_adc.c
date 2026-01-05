/**
 *
 *
 */


#include "drivers/drv_adc.h"
#include "drivers/drv_nvic.h"

static callback_after_conversion _reg_ch_handler = NULL;
// static callback_after_conversion _inj_ch_handler = NULL;

static void adc_init_reg_chan(void)
{
    GPIO_Config_T gpio_conf = {
        .mode               = GPIO_MODE_ANALOG,
        .pin                = ADC_REG_CHAN_PIN,
        .speed              = GPIO_SPEED_50MHz
    };
    
    RCM_EnableAPB2PeriphClock(RCM_APB2_PERIPH_GPIOA);
    GPIO_Config(ADC_REG_CHAN_PORT, &gpio_conf);
}

void drv_adc_regular_init(callback_after_conversion regular_channel_handler)
{
    ADC_Config_T adc_conf = {
        .continuosConvMode  = DISABLE,
        .dataAlign          = ADC_DATA_ALIGN_RIGHT,
        .externalTrigConv   = ADC_EXT_TRIG_CONV_None,
        .mode               = ADC_MODE_INDEPENDENT,
        .nbrOfChannel       = 1,
        .scanConvMode       = DISABLE
    };

    _reg_ch_handler = regular_channel_handler;

    adc_init_reg_chan();
    
    RCM_ConfigADCCLK(RCM_PCLK2_DIV_8);
    RCM_EnableAPB2PeriphClock(RCM_APB2_PERIPH_ADC1);

    ADC_Reset(ADC_MODULE);

    ADC_Config(ADC_MODULE, &adc_conf);

    ADC_ConfigRegularChannel(ADC_MODULE, 
                             ADC_REG_CHAN, 
                             ADC_REG_CHAN_RANK, 
                             ADC_SAMPLETIME_13CYCLES5);

    ADC_ConfigDiscMode(ADC_MODULE, 1);

    ADC_EnableInterrupt(ADC_MODULE, ADC_INT_EOC);
    NVIC_EnableIRQRequest(ADC1_2_IRQn, NVIC_ADC_REG_GROUP, NVIC_ADC_REG_SUBGROUP);
    
    ADC_EnableDiscMode(ADC_MODULE);
    ADC_Enable(ADC_MODULE);
}

void start_сonvert_regular_chan(void)
{
    // ADC_EnableSoftwareStartConv(ADC_MODULE);
    ADC_MODULE->CTRL2 |= 0x00500000;
}

void start_сonvert_inject_chan(void)
{
    // pass
}

void ADC1_2_IRQHandler(void)
{
    // Injected Channel End Of Conversion Flag
    /*
    if (ADC_MODULE->STS_B.INJEOCFLG)
    {
        uint16_t _adc_inj_ch = ADC_MODULE->INJDATA1_B.INJDATA;
        
        if (_inj_ch_handler != NULL)
            _inj_ch_handler(ADC_MODULE->INJDATA1_B.INJDATA);
                
        ADC_MODULE->STS_B.INJEOCFLG = 0;
    }
    */
    
    // End Of Conversion Flag (regular channel)
    if (ADC_MODULE->STS_B.EOCFLG)
    {
        if (_reg_ch_handler != NULL)
            _reg_ch_handler(ADC_MODULE->REGDATA);
        
        ADC_MODULE->STS_B.EOCFLG = 0;
    }
}
