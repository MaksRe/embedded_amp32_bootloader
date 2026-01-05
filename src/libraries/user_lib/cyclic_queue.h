#ifndef _CYCLIC_QUEUE_H_
#define _CYCLIC_QUEUE_H_

    #include <apm32f10x.h>
    #include "stdbool.h"

    typedef void* queue_item_t;

    typedef struct {
        void **items;
        uint16_t num_of_items;
        uint16_t item_size;

        uint16_t total_bytes;
        int16_t front;
        int16_t rear;
    } cyclic_queue_t;

    /**
     * Инициализация очереди
     * @param q             Указатель на параметры очереди
     * @param num_of_items  Количество элементов очереди
     * @param item_size     Длина элемента очереди в байтах
     * @return              Результат инициализации
     */
    bool cyclic_queue_init(cyclic_queue_t *q, uint16_t num_of_items, uint16_t item_size);

    /**
     * Проверяем, не заполнена ли очередь
     * @param q Указатель на параметры очереди
     * @return
     */
    uint8_t cyclic_queue_is_full(cyclic_queue_t *q);

    /**
     * Проверяем, не пуста ли очередь
     * @param q Указатель на параметры очереди
     * @return
     */
    uint8_t cyclic_queue_is_empty(const cyclic_queue_t *q);

    /**
     * Добавление элемента в очередь
     * @param q     Указатель на параметры очереди
     * @param item  Указатель на добавляемый элемент
     * @return      -1 ошибка добавления, 1 успешное добавление
     */
    uint8_t cyclic_queue_push(cyclic_queue_t *q, const queue_item_t item);

    /**
     * Получение очередного элемента
     * @param q Указатель на параметры очереди
     * @return
     */
    queue_item_t cyclic_queue_get(const cyclic_queue_t *q);

    /**
     * Удаляем элемент
     * @param q Указатель на параметры очереди
     * @return
     */
    queue_item_t cyclic_queue_pop(cyclic_queue_t *q);

#endif
