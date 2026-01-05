#ifndef _QUEUE_H_
#define _QUEUE_H_

    #include "drivers/mcu.h"

    #define QUEUE_CAPACITY 100  // Максимальный размер очереди

    typedef struct {
        uint8_t data[QUEUE_CAPACITY];

        int front;
        int rear;
        int size;
    } queue_t;

#endif
