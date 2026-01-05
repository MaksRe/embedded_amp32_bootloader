/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-13     RevkovMS       the first version
 */

#include "drv_crc.h"

void drv_crc_init(void)
{
    RCM_EnableAHBPeriphClock(RCM_AHB_PERIPH_CRC);
}

uint32_t drv_crc32_calc(uint32_t data)
{
    return 0;
}

uint32_t drv_crc32_calc_block(uint32_t *data, uint16_t size)
{

    return 0;
}

uint16_t drv_crc16_calc(uint16_t data)
{
    return 0;
}

uint32_t drv_crc16_calc_block(uint16_t *data, uint16_t size)
{

    return 0;
}

uint8_t drv_crc8_calc(uint8_t data)
{
    CRC->DATA = data;

    return (uint8_t)(CRC->DATA);
}

uint8_t drv_crc8_calc_block(uint8_t *data, uint16_t size)
{
    CRC->CTRL_B.RST = 1;
    
    while (size--)
    {
        CRC->DATA = *data++;
    }

    return (uint8_t)(CRC->DATA);
}

void drv_crc8_add(uint8_t data)
{
    CRC->DATA = data;
}

uint8_t drv_crc8_get(void)
{
    return (uint8_t)(CRC->DATA);
}

void drv_crc_reset(void)
{
    CRC->CTRL_B.RST = 1;
}
