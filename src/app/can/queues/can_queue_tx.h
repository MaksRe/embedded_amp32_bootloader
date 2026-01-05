/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-04-19     RevkovMS       the first version
 */
#ifndef APPLICATIONS_CAN_QUEUES_CAN_QUEUE_TX_H_
#define APPLICATIONS_CAN_QUEUES_CAN_QUEUE_TX_H_

    #include "drivers/mcu.h"

    #include "libraries/user_lib/cyclic_queue.h"

    #include "types.h"

    #define CAN_TX_ITEMS (4)

    typedef struct {
        uint32_t can_id;
        data8_u data;
        uint8_t data_length;
    } tx_queue_item_t;

    extern cyclic_queue_t can_tx_queue;

    uint8_t can_tx_queue_init(void);

    /**
     * Добавление элемента в очередь
     * @param can_id        идентификатор сообщения
     * @param data          данные
     * @param data_length   длина данных
     * @return              результат операции
     */
    uint8_t can_tx_queue_push(const uint32_t can_id, const uint8_t *data, const uint8_t data_length);

    /**
     * Добавление элемента в очередь
     * @param item  Указатель на добавляемый элемент
     * @return      Результат операции
     */
    static inline uint8_t can_tx_queue_push_item(const tx_queue_item_t *item)
    {
        return cyclic_queue_push(&can_tx_queue, (void *)item);
    }

    /**
     * Выталкивание очередного элемента из очереди
     * @return указатель на элемент очереди
     */
    static inline tx_queue_item_t* can_tx_queue_pop(void)
    {
        return (tx_queue_item_t *)cyclic_queue_pop(&can_tx_queue);
    }

    /**
     * Получение очередного элемента из очереди (без выталкивания)
     * @return указатель на элемент очереди
     */
    static inline tx_queue_item_t* can_tx_queue_get(void)
    {
        return (tx_queue_item_t *)cyclic_queue_get(&can_tx_queue);
    }

    /**
     * Пустая ли очередь
     * @return True - очередь пуста, иначе есть элементы
     */
    static inline bool can_tx_queue_is_empty(void)
    {
        return cyclic_queue_is_empty(&can_tx_queue);
    }

#endif /* APPLICATIONS_CAN_QUEUES_CAN_QUEUE_TX_H_ */
