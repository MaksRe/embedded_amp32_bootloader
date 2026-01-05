/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-13     RevkovMS       the first version
 */
#ifndef DRIVERS_DRV_CRC_H_
#define DRIVERS_DRV_CRC_H_

    #include "mcu.h"

    void drv_crc_init(void);
    uint32_t drv_crc32_calc(uint32_t data);
    uint32_t drv_crc32_calc_block(uint32_t *data, uint16_t size);
    uint16_t drv_crc16_calc(uint16_t data);
    uint32_t drv_crc16_calc_block(uint16_t *data, uint16_t size);
    uint8_t drv_crc8_calc(uint8_t data);
    uint8_t drv_crc8_calc_block(uint8_t *data, uint16_t size);
    void drv_crc8_add(uint8_t data);
    uint8_t drv_crc8_get(void);
    void drv_crc_reset(void);

#endif /* DRIVERS_DRV_CRC_H_ */
