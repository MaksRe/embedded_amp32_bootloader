/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-02-05     RevkovMS       the first version
 */
#ifndef APPLICATIONS_BOOT_CONFIG_H_
#define APPLICATIONS_BOOT_CONFIG_H_

    #include "apm32f10x.h"

    #define FLASH_FIRST_PAGE_ADDR           (0x08000000UL) // Страница 0
    #define FLASH_LAST_PAGE_ADDR            (0x0801FC00UL) // Страница 127
    #define FLASH_PAGE_SIZE                 (1024U) // Байт

    #define NUM_OF_BOOT_SECTOR_PAGES        (5)
    #define BOOT_SECTOR_SIZE                (BOOT_NUM_OF_PAGES * FLASH_PAGE_SIZE)

    /**
     * 0 - не используется
     * 1 - USART1
     * 2 - USART2
     */

    #define DEBUG_UART              (1)
    #define BOOT_UART_PORT          (GPIOA)
    #define BOOT_UART_TX_PIN        (GPIO_PIN_9) // PA9 uart 1
    #define BOOT_UART_RX_PIN        (GPIO_PIN_10) // PA10 uart 1

    /**
     * 0 - не используется
     * 1 - USART1
     * 2 - USART2
     */
    #define BOOT_USING_UART         (0)

    #define BOOT_UART_PORT          (GPIOA)
    #define BOOT_UART_TX_PIN        (GPIO_PIN_9) // PA9 uart 1
    #define BOOT_UART_RX_PIN        (GPIO_PIN_10) // PA10 uart 1

    /**
     * 0 - не используется
     * 1 - CAN1
     */
    #define BOOT_USING_CAN          (1)

    #define BOOT_CAN_PORT           (GPIOB)
    #define BOOT_CAN_TX_PIN         (GPIO_PIN_9)
    #define BOOT_CAN_RX_PIN         (GPIO_PIN_8)


#endif /* APPLICATIONS_BOOT_CONFIG_H_ */

