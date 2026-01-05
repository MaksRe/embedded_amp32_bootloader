/**
 * @file isotp_socket.c
 * @author Little Basdart (twitch.tv/LittleBasdart)
 * @brief ISO TP socket wrapper Implementation
 * @version 0.1
 * @date 2022-04-18
 * 
 * @copyright Copyright (c) 2022
 * @license GPLv3
 */

#include "stringification.h"

#include <iso_tp/isotp.h>
#include <iso_tp/isotp_socket.h>

#include <drivers/drv_can.h>
#include "drivers/drv_clocks.h"

#include "can/queues/can_queue_rx.h"
#include "can/matrices/can_matrix.h"

static int32_t numAvailableBytes(void);
static int32_t receive(uint8_t *buf, uint32_t len);
static int32_t transmit(const uint8_t *buf, uint32_t len);

static IsoTpLink iso_tp_link;

TODO(Изменен размер приёмного и отправляемого буферов с 4096 на 2052)
static uint8_t sendbuffer[1028];
static uint8_t receivebuffer[1028];

const ISocket_t isotp_socket = 
{
    .numAvailableBytes = numAvailableBytes,
    .receive = receive,
    .transmit = transmit
};

/* Перечень ID сообщений в соответствии со стандартом J1939-71, J1939-73 */
static j1939_header_t tx_id = {.id = 0x18DAF16A};
static j1939_header_t rx_id = {.id = 0x18DA6AF1};

static int32_t numAvailableBytes(void)
{
    int32_t numBytes = 0;
    if (iso_tp_link.receive_status == ISOTP_RECEIVE_STATUS_FULL)
    {
        numBytes = iso_tp_link.receive_size;
    }
    return numBytes;
}

static int32_t receive(uint8_t *buf, uint32_t len)
{
    uint16_t outSize = 0;
    isotp_receive(&iso_tp_link, buf, len, &outSize);
    return outSize;
}

static int32_t transmit(const uint8_t *buf, uint32_t len)
{
    isotp_send(&iso_tp_link, buf, len);
    return len;
}

void isotp_socket_init(void)
{
    // Инициализация CAN
    drv_can_init(CAN_BAUD_RATE_500_KBPS);

    // Настройка приёмного фильтра
    drv_can_filter_rx_init(0, rx_id.id);
    
    isotp_init_link(&iso_tp_link,
                    tx_id.id,
                    sendbuffer, sizeof(sendbuffer),
                    receivebuffer, sizeof(receivebuffer));
}

void isotp_socket_task(void)
{
    if (can_rx_queue_is_empty())
        return;

    rx_queue_item_t *item = can_rx_queue_get();

    if (item != NULL)
    {
        isotp_on_can_message(&iso_tp_link, item->data.bytes, item->data_length);
    }

    (void)can_rx_queue_pop();

    isotp_poll(&iso_tp_link);
}
