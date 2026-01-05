/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-02-15     RevkovMS       the first version
 */

#ifndef DRIVERS_C_CAN_DRIVER_QUEUE_H_
#define DRIVERS_C_CAN_DRIVER_QUEUE_H_

    #include "drivers/mcu.h"    

    #include "libraries/user_lib/cyclic_queue.h"
    #include "types.h"

    /// @brief Максимальное каоличество сообщений в очереди
    #define CAN_RX_ITEMS (4)

    typedef struct {
        uint32_t can_id;
        uint8_t filter_index;
        data8_u data;
        uint8_t data_length;
    } rx_queue_item_t;

    extern cyclic_queue_t can_rx_queue;

    uint8_t can_rx_queue_init(void);

    /**
     * Добавление элемента в очередь
     * @param can_id        Идентификатор сообщения
     * @param filter_index  Индекс фильтра
     * @param data          Данные
     * @param data_length   Длина данных
     * @return              Результат операции
     */
    uint8_t can_rx_queue_push(uint32_t can_id, uint8_t filter_index, uint8_t *data, uint8_t data_length);

    /**
     * Добавление элемента в очередь
     * @param item  Указатель на добавляемый элемент
     * @return      Результат операции
     */
    static inline uint8_t can_rx_queue_push_item(const rx_queue_item_t *item)
    {
        return cyclic_queue_push(&can_rx_queue, (void *)item);
    }

    /**
     * Выталкивание элемента из очереди
     * @return Указатель на элемент
     */
    static inline rx_queue_item_t* can_rx_queue_pop(void)
    {
        return (rx_queue_item_t *)cyclic_queue_pop(&can_rx_queue);
    }

    /**
     * Получить очередной элемент из очереди (без выталкивания)
     * @return Указатель на элемент
     */
    static inline rx_queue_item_t* can_rx_queue_get(void)
    {
        return (rx_queue_item_t *)cyclic_queue_get(&can_rx_queue);
    }
    
    static inline uint8_t can_rx_queue_is_empty(void)
    {
        return cyclic_queue_is_empty(&can_rx_queue);
    }

#endif /* DRIVERS_C_CAN_DRIVER_QUEUE_H_ */
