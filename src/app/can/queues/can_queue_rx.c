/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-02-15     RevkovMS       the first version
 */

#include "can/queues/can_queue_rx.h"

#define ITEM_SIZE (sizeof(rx_queue_item_t))
cyclic_queue_t can_rx_queue;

uint8_t can_rx_queue_init(void)
{
    if (!cyclic_queue_init(&can_rx_queue, CAN_RX_ITEMS, ITEM_SIZE))
        return 0;

    return 1;
}

uint8_t can_rx_queue_push(uint32_t can_id, uint8_t filter_index, uint8_t *data, uint8_t data_length)
{
    rx_queue_item_t item = {
        .can_id = can_id,
        .filter_index = filter_index,
        .data_length = data_length
    };
    memcpy(item.data.bytes, data, data_length);

    return cyclic_queue_push(&can_rx_queue, &item);
}
