
#include <string.h>
#include <stdlib.h>

#include "libraries/user_lib/cyclic_queue.h"


bool cyclic_queue_init(cyclic_queue_t *q, uint16_t num_of_items, uint16_t item_size)
{
    uint8_t i = 0;

    if (q == NULL)
        return false;

    q->total_bytes = num_of_items * item_size;

    q->items = (void **)malloc(q->total_bytes);
    if (q->items == NULL)
        return false;

    for (; i < num_of_items; i++)
    {
        q->items[i] = malloc(item_size);
        if (q->items[i] == NULL)
        {
            // Освобождаем ранее выделенную память
            for (uint8_t j = 0; j < i; j++)
            {
                free(q->items[j]);
            }
            
            free(q->items);
            
            return false;
        }
    }

    q->num_of_items = num_of_items;
    q->item_size = item_size;
    q->front = q->rear = -1;

    return true;
}

// Проверяем, не заполнена ли очередь
uint8_t cyclic_queue_is_full(cyclic_queue_t *q) 
{
    if ((q->front == q->rear + 1) || 
        (q->front == 0 && 
         q->rear  == q->num_of_items - 1)) 
        return 1;
    return 0;
}

// Проверяем, не пуста ли очередь
uint8_t cyclic_queue_is_empty(const cyclic_queue_t *q) 
{
    if (q->front == ((int16_t)-1)) 
        return 1;
    return 0;
}

// Добавляем элемент
uint8_t cyclic_queue_push(cyclic_queue_t *q, const queue_item_t item)
{
    if (cyclic_queue_is_full(q))
    {
        return 0;
    }
    
    if (q->front == -1) 
        q->front = 0;
    q->rear = (q->rear + 1) % q->num_of_items;

    memcpy(q->items[q->rear], 
           item,
           q->item_size);

    return 1;
}

static uint8_t _num_of_free_items(cyclic_queue_t *q)
{
    if (q->front > q->rear)
        return (q->front - q->rear - 1);
    if (q->rear > q->front)
        return (q->front);
    return 0;
}

void cyclic_queue_push_arr(cyclic_queue_t *q, queue_item_t item, uint8_t num_of_items)
{
    if (cyclic_queue_is_full(q))
        return;

    uint8_t num_of_free_items = _num_of_free_items(q);
    if (num_of_free_items < num_of_items)
        return;

    if (q->front == -1)
        q->front = 0;
    q->rear = (q->rear + num_of_items) % q->num_of_items;

    uint16_t num_of_bytes = num_of_items * q->item_size;
    if (q->num_of_items - q->rear >= num_of_items)
    {
        memcpy(q->items[q->rear],
               item,
               num_of_bytes);
    }
    else
    {
        uint16_t integ = q->num_of_items - q->rear;
        uint16_t rem = num_of_items - integ;
        
        memcpy(q->items[q->rear],
               item,
               integ * q->item_size);

        memcpy(q->items[0],
               (const void *)(((uint8_t *)item) + integ * q->item_size),
               rem * q->item_size);
    }
}

// Получение очередного элемента
queue_item_t cyclic_queue_get(const cyclic_queue_t *q) 
{
    if (!cyclic_queue_is_empty(q)) 
    {
        queue_item_t item = q->items[q->front];

        return item;
    }
    
    return NULL;
}

// Освобождение/удаление очередного элемента
queue_item_t cyclic_queue_pop(cyclic_queue_t *q) 
{
    if (!cyclic_queue_is_empty(q)) 
    {
        queue_item_t item = q->items[q->front];
        
        if (q->front == q->rear) 
            q->front = q->rear = -1;
        else 
            q->front = (q->front + 1) % q->num_of_items;

        return item;
    }

    return NULL;
}
