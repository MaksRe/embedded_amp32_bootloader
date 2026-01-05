/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-02-06     RevkovMS       the first version
 */
#ifndef APPLICATIONS_CAN_DRIVER_H_
#define APPLICATIONS_CAN_DRIVER_H_

    #include "mcu.h"

    typedef enum {
        CAN_BAUD_RATE_125_KBPS  = 16,
        CAN_BAUD_RATE_250_KBPS  = 8,
        CAN_BAUD_RATE_500_KBPS  = 4,
        CAN_BAUD_RATE_1000_KBPS = 2,

        CAN_BAUD_RATE_DEFAULT = CAN_BAUD_RATE_500_KBPS
    } can_baud_rate_e;

    uint8_t drv_can_init(can_baud_rate_e baud_rate);
    uint8_t drv_can_filter_rx_init(uint8_t filter_num, uint32_t filter_id);
    int8_t drv_can_send(const uint32_t can_id, const uint8_t *data, const uint8_t data_length);

#endif /* APPLICATIONS_CAN_DRIVER_H_ */
