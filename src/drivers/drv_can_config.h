

#ifndef _DRV_CAN_CONFIG_H
#define _DRV_CAN_CONFIG_H

    #include "apm32f10x_can.h"

    // 0 - undefined
    // 1 - CAN1
    // 2 - CAN2
    #define USING_CAN               (1)

    #define CAN_DEF_BAUD_RATE       (CAN_BAUD_RATE_500_KBPS)

    //0: After the software resets the INITREQ bit of the CAN_MCTRL register to 1 and then clears it, when the hardware detects 11 continuous recessive bits for 128 times, it will exit from the bus-off state
    //1: When the hardware detects 11 continuous recessive bits for 128 times, it will exit from the bus-off state automatically
    #define CAN_AUTO_BUS_OFF_MANAGE (1)
    //0: Software wakes up the sleep mode by clearing the SLEEPREQ bit of the CAN_MCTRL register
    //1: Hardware wakes up the sleep mode by detecting CAN message
    #define CAN_AUTO_WAKE_UP_MODE   (1)
    //0: Automatic retransmission is enabled, and the message will be retransmitted automatically until it is transmitted successfully
    //1: Automatic retransmission is disabled and the message is transmitted only once
    #define CAN_NON_AUTO_RETRANS    (1)
    //0: Unlocked; If the message of the receive FIFO is not read out, the next received message will cover the original message
    //1: Locked; when the message of the received FIFO is not read out, the next received message will be discarded
    #define CAN_RX_FIFO_LOCK_MODE   (1)
    //0: Determined by the message identifier
    //1: Determined by the sequence of transmission request
    #define CAN_TX_FIFO_PRIORITY    (0)

    // CAN mode
    #define CAN_MODE                ((CAN_MODE_T)CAN_MODE_NORMAL)

    #if (USING_CAN == 1)
        #define CAN_MODULE  (CAN1)
    #else
        #error "undefined CAN_MODULE"
    #endif

#endif
