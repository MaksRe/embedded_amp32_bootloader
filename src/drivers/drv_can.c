/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-02-06     RevkovMS       the first version
 */

#include "drv_can.h"
#include "drv_can_config.h"
#include "drv_nvic.h"

#include "types.h"

#include <can/queues/can_queue_rx.h>
#include <can/queues/can_queue_tx.h>

typedef enum {
    NORMAL_WORK_MODE = BIT_RESET,
    INIT_MODE = BIT_SET
} can_mode_e;

static uint8_t enter_can_mode(can_mode_e mode)
{
    uint16_t wait_ack = 0;

    CAN_MODULE->MCTRL_B.INITREQ = mode;

    while (((CAN_MODULE->MSTS_B.INITFLG) != mode) && (wait_ack != 0xFFFF))
        wait_ack++;

    if (((CAN_MODULE->MSTS_B.INITFLG) != mode))
        return ERROR;

    return SUCCESS;
}

// https://istarik.ru/blog/stm32/160.html
uint8_t drv_can_filter_rx_init(uint8_t filter_num, uint32_t filter_id)
{
    /* Set filter initialization mode */
    CAN_MODULE->FCTRL_B.FINITEN = BIT_SET;

    /* Filter Scale Configure = single 32 bits */
    CAN_MODULE->FSCFG |= (1 << filter_num);

    filter_id = (filter_id << 3) | 0x4;

    // Filter ID
    CAN_MODULE->sFilterRegister[filter_num].FBANK1 = filter_id;
    // Filter mask
    CAN_MODULE->sFilterRegister[filter_num].FBANK2 = filter_id;

    /* Filter Mode = Identifier mask bit mode */
    CAN_MODULE->FMCFG &= ~(1 << filter_num);

    /* Filter FIFO assignment = FIFO 0 */
    CAN_MODULE->FFASS &= ~(1 << filter_num);

    /* Filter activation */
    CAN_MODULE->FACT |= (1 << filter_num);

    CAN_MODULE->FCTRL_B.FINITEN = BIT_RESET;

    return SUCCESS;
}

static void can_driver_pins_init(void)
{
    GPIO_Config_T GPIO_InitStructure;

    // RCM_EnableAPB1PeriphClock(RCM_APB1_PERIPH_CAN1);

    RCM_EnableAPB2PeriphClock(RCM_APB2_PERIPH_AFIO);
    RCM_EnableAPB2PeriphClock(RCM_APB2_PERIPH_GPIOB);

    GPIO_ConfigPinRemap(GPIO_REMAP1_CAN1);

    /* CAN1 Tx */
    GPIO_InitStructure.pin   = GPIO_PIN_9;
    GPIO_InitStructure.mode  = GPIO_MODE_AF_PP;
    GPIO_InitStructure.speed = GPIO_SPEED_50MHz;
    GPIO_Config(GPIOB, &GPIO_InitStructure);

    /* CAN1 Rx */
    GPIO_InitStructure.pin = GPIO_PIN_8;
    GPIO_InitStructure.mode = GPIO_MODE_IN_PU;
    GPIO_Config(GPIOB, &GPIO_InitStructure);
}

uint8_t drv_can_init(can_baud_rate_e baud_rate)
{
    if (baud_rate != CAN_BAUD_RATE_125_KBPS &&
        baud_rate != CAN_BAUD_RATE_250_KBPS &&
        baud_rate != CAN_BAUD_RATE_500_KBPS &&
        baud_rate != CAN_BAUD_RATE_1000_KBPS)
        baud_rate = CAN_BAUD_RATE_DEFAULT;

    // Enable the Low Speed APB (APB1) peripheral clock
    RCM->APB1CLKEN |= RCM_APB1_PERIPH_CAN1;

    can_driver_pins_init();

    /* Exit from sleep mode */
    CAN_MODULE->MCTRL_B.SLEEPREQ = BIT_RESET;

    /* Request initialisation */
    if (enter_can_mode(INIT_MODE) != SUCCESS)
        return ERROR;

    CAN_MODULE->MCTRL_B.ALBOFFM = CAN_AUTO_BUS_OFF_MANAGE;
    CAN_MODULE->MCTRL_B.AWUPCFG = CAN_AUTO_WAKE_UP_MODE;
    CAN_MODULE->MCTRL_B.ARTXMD = CAN_NON_AUTO_RETRANS;
    CAN_MODULE->MCTRL_B.RXFLOCK = CAN_RX_FIFO_LOCK_MODE;
    CAN_MODULE->MCTRL_B.TXFPCFG = CAN_TX_FIFO_PRIORITY;

    /* Set the bit timing register */
    CAN_MODULE->BITTIM &= (uint32_t)0x3fffffff;
    CAN_MODULE->BITTIM |= (uint32_t)CAN_MODE << 30;

    // http://www.bittiming.can-wiki.info/#bxCAN
    // Clock rate = 36 Mhz
    // Sample point = 88.9%
    // Number of time quanta = 18
    CAN_MODULE->BITTIM_B.RSYNJW  = CAN_SJW_1;
    CAN_MODULE->BITTIM_B.TIMSEG1 = CAN_TIME_SEGMENT1_15;
    CAN_MODULE->BITTIM_B.TIMSEG2 = CAN_TIME_SEGMENT2_2;
    CAN_MODULE->BITTIM_B.BRPSC = baud_rate - 1;

    if (enter_can_mode(NORMAL_WORK_MODE) != SUCCESS)
        return ERROR;

    // CAN_INT_F0MP   : FIFO 0 message pending Interrupt
    // CAN_INT_F0FULL : FIFO 0 full Interrupt
    // CAN_INT_F0OVR  : FIFO 0 overrun Interrupt
    // CAN_INT_F1MP   : FIFO 1 message pending Interrupt
    // CAN_INT_F1FULL : FIFO 1 full Interrupt
    // CAN_INT_F1OVR  : FIFO 1 overrun Interrupt
    CAN_MODULE->INTEN |= CAN_INT_F0MP | CAN_INT_F1MP;

    NVIC_EnableIRQRequest(USBD1_HP_CAN1_TX_IRQn, NVIC_CAN_TX_GROUP, NVIC_CAN_TX_SUBGROUP);
    NVIC_EnableIRQRequest(USBD1_LP_CAN1_RX0_IRQn, NVIC_CAN_RX_GROUP, NVIC_CAN_RX_SUBGROUP);

    if (!can_rx_queue_init())
        return ERROR;

    if (!can_tx_queue_init())
        return ERROR;

    return SUCCESS;
}

int8_t drv_can_send(const uint32_t can_id, const uint8_t *data, const uint8_t data_length)
{
    if (data == NULL || data_length > 8)
        return -1;

    /* Select one empty transmit mailbox */
    int8_t i = -1;
    if      ((CAN_MODULE->TXSTS & 0x04000000) == 0x04000000) i = 0;
    else if ((CAN_MODULE->TXSTS & 0x08000000) == 0x08000000) i = 1;
    else if ((CAN_MODULE->TXSTS & 0x10000000) == 0x10000000) i = 2;

    /* No mailbox is empty */
    if (i == -1)
    {
        can_tx_queue_push(can_id, data, data_length);

        return -2;
    }

    CAN_TxMailBox_T *box = &CAN_MODULE->sTxMailBox[i];

    box->TXMID = (can_id << 3) | (CAN_TYPEID_EXT); /* Set up the Id */
    box->TXMDL = ((data8_u *)data)->lwords[0];
    box->TXMDH = ((data8_u *)data)->lwords[1];
    box->TXDLEN = data_length; /* Set up the TXDLEN */

    /* Transmit mailbox empty Interrupt */
    CAN_MODULE->INTEN |= CAN_INT_TXME;

    /* Request transmission */
    box->TXMID_B.TXMREQ = 1;

    return i;
}

// USBD1 Low  Priority or CAN1 RX0
void USBD1_LP_CAN1_RX0_IRQHandler(void)
{
    uint8_t rx_fifo_num = 0;
    if (CAN_MODULE->RXF0_B.FMNUM0 > 0)
        rx_fifo_num = 0;
    else if (CAN_MODULE->RXF1_B.FMNUM1 > 0)
        rx_fifo_num = 1;
    else
        // обработать !
        return;

    CAN_RxMailBox_T *box = &CAN_MODULE->sRxMailBox[rx_fifo_num];
    const rx_queue_item_t item = {
        .can_id         = (box->RXMID >> 3) & 0x1FFFFFFF,
        .data           = {.lwords = {box->RXMDL, box->RXMDH}},
        .filter_index   = box->RXDLEN_B.FMIDX,
        .data_length    = box->RXDLEN_B.DLCODE
    };

    // Добавить полученное сообщение в очередь
    TODO(Нужно обработать ошибку добавления полученного CAN-сообщения в очередь)
    can_rx_queue_push_item(&item);

    // Release the output mailbox of receive FIFO0/FIFO1
    if (rx_fifo_num == CAN_RX_FIFO_0)
        CAN_MODULE->RXF0_B.RFOM0 = BIT_SET;
    else
        CAN_MODULE->RXF1_B.RFOM1 = BIT_SET;
}

void USBD1_HP_CAN1_TX_IRQHandler(void)
{
    if (can_tx_queue_is_empty())
    {
        CAN_MODULE->INTEN &= ~CAN_INT_TXME;

        return;
    }

    // захватываем очередной элемент в очереди сообщений
    tx_queue_item_t *item = can_tx_queue_get();
    if (item == NULL)
        return;

    drv_can_send(item->can_id, 
                 item->data.bytes, 
                 item->data_length);

    // Выталкиваем элемент из очереди после отправки
    (void)can_tx_queue_pop();
}

