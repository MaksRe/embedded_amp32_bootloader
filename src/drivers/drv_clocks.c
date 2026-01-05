/*
 * Copyright (c) 2006-2022, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * Date           Author        Notes
 * 2022-03-21     Stevetong459  first version
 */
#include "drv_clocks.h"

static volatile uint32_t tick = 0;

void drv_clocks_init(void)
{
    // SystemInit();
    // HSE_VALUE = 8000000

    SystemCoreClockUpdate();

    //AHB Clock Prescaler Factor Configure
    //Control the prescaler factor of AHB clock.
    //0xxx: No frequency division for SYSCLK
    //1000: SYSCLK 2-divided frequency
    //1001: SYSCLK 4-divided frequency
    //1010: SYSCLK 8-divided frequency
    //1011: SYSCLK 16-divided frequency
    //1100: SYSCLK 64-divided frequency
    //1101: SYSCLK 128-divided frequency
    //1110: SYSCLK 256-divided frequency
    //1111: SYSCLK 512-divided frequency
    //
    // HSE_VALUE = 8 MHz
    // SYSCLK = 72 MHz
    // (0xxx) AHB / 1 = 72 MHz
    RCM->CFG_B.AHBPSC = 0;

    //APB1 Clock Prescaler Factor Configure
    //Control the prescaler factor of low-speed APB1 clock (PCLK1)
    //Warning: Softwre must ensure APB1 clock frequency is not greater than 60 MHz.
    //0xx: No frequency division for HCLK
    //100: HCLK 2-divided frequency
    //101: HCLK 4-divided frequency
    //110: HCLK 8-divided frequency
    //111: HCLK 16-divided frequency
    //
    // PCLK1 = 72/2 = 36 MHz (0x4 (100b): HCLK 2-divided frequency)
    // PCLK1 -> CAN1 = 36 MHz
    RCM->CFG_B.APB1PSC = 0x4;

    // APB2 = 72 MHz (no divider)
    RCM->CFG_B.APB2PSC = 0x0;

    // SystemCoreClock = SYSTEM_CLOCK_72MHz
    // SystemCoreClock / 1000 = 72000 ticks
    uint32_t ticks = SystemCoreClock / 1000;
    // SystemCoreClock / 72000 = 1 KHz (1 msec)
    SysTick_Config(ticks);
}

uint32_t drv_clocks_get_runtime(void)
{
    return tick;
}

void drv_clocks_mcu_reset(void)
{
    __NVIC_SystemReset();
}

// SYSTEM_CLOCK_72MHz / 72 / 1000 = 1 KHz (1 msec)
void SysTick_Handler(void)
{
    tick++;
}

