/**
 *
 *
 *
 *
 */

#include "mcu.h"
#include "drv_reset.h"

volatile bool reset_status = false;

void reset_monitor(void)
{ 
    if (!reset_status)
        return;

    // Остановка всех прерываний
    __disable_irq();
    
    // Остановка SysTick
    SysTick->CTRL = 0;
    SysTick->LOAD = 0;
    SysTick->VAL  = 0;

    // Очистка всех pending-прерываний
    for (int i = 0; i < 8; i++) 
    {
        NVIC->ICER[i] = 0xFFFFFFFF;  // Отключение прерываний
        NVIC->ICPR[i] = 0xFFFFFFFF;  // Сброс pending-прерываний
    }
    
    __NVIC_SystemReset();
}
