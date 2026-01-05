/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-04-19     RevkovMS       the first version
 */

#include "can/queues/can_queue_tx.h"

#define ITEM_SIZE (sizeof(tx_queue_item_t))
cyclic_queue_t can_tx_queue;

uint8_t can_tx_queue_init(void)
{
    if (!cyclic_queue_init(&can_tx_queue, CAN_TX_ITEMS, ITEM_SIZE))
        return 0;

    return 1;
}

uint8_t can_tx_queue_push(const uint32_t can_id, const uint8_t *data, const uint8_t data_length)
{
    tx_queue_item_t item = {
        .can_id = can_id,
        .data_length = data_length
    };
    memcpy(item.data.bytes, data, data_length);

    cyclic_queue_push(&can_tx_queue, &item);

    return 1;
}
