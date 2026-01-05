
#include "queue.h"

// Функция для инициализации очереди
void initQueue(queue_t *q)
{
    q->front = 0;
    q->rear = -1;
    q->size = 0;
}

// Функция для проверки, пуста ли очередь
int isEmpty(queue_t *q)
{
    return q->size == 0;
}

// Функция для проверки, полна ли очередь
int isFull(queue_t *q)
{
    return q->size == QUEUE_CAPACITY;
}

// Функция для добавления элемента в очередь (enqueue)
int enqueue(queue_t *q, uint8_t value)
{
    if (isFull(q)) {
        return -1; // Очередь полна
    }
    q->rear = (q->rear + 1) % QUEUE_CAPACITY;
    q->data[q->rear] = value;
    q->size++;
    return 0; // Успешное добавление
}

// Функция для удаления элемента из очереди (dequeue)
int dequeue(queue_t *q, uint8_t *value)
{
    if (isEmpty(q)) {
        return -1; // Очередь пуста
    }
    *value = q->data[q->front];
    q->front = (q->front + 1) % QUEUE_CAPACITY;
    q->size--;
    return 0; // Успешное удаление
}
