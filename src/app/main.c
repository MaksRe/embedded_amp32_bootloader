/*
 * Copyright (c) 2006-2024, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-02-01     RT-Thread    first version
 *
 *
 *
 *
 * This project from
 * https://github.com/LittleBasdart/UdsBootloader
 */

#include "conf/boot_config.h"

#include "drivers/mcu.h"
#include "drivers/drv_clocks.h"
#include "drivers/drv_nvic.h"
#include "drivers/drv_flash.h"

#include "can/queues/can_queue_rx.h"
#include "iso_tp/isotp_socket.h"

#include "charon/Interface/charon_uds.h"
#include "charon/ComLogic/charon_SessionAndSerivceControl.h"
#include "charon/Common/charon_types.h"

#include "backup_data.h"

#define SESSION_CHANGE_TIMEOUT (1000) // ms

typedef void (*pFunction)(void); /*!< Function pointer definition */
extern volatile bool uds_reset_request;

static bool wait_programming_session(void)
{
    uint32_t entry_time = drv_clocks_get_runtime();
    while ((drv_clocks_get_runtime() - entry_time) < SESSION_CHANGE_TIMEOUT)
    {
        isotp_socket_task();
        charon_task();

        if (charon_sscGetSession() == charon_sscType_programming)
            return true;
    }
    
    return false;
}

static bool is_main_app_correct(void)
{
    uint32_t app_addr = drv_flash_get_start_address(drvFlash_partition_App);
    // адрес начала векторной таблицы
    uint32_t vec_table_addr = *(__IO uint32_t *)(app_addr); 
    
    if (vec_table_addr != 0xffffffff)
    {
        // Проверка адреса векторной таблицы на значение, 
        // начинающееся с 0x2000xxxx
        
        uint16_t high_addr = (uint16_t)(vec_table_addr >> 16);
        return (high_addr == 0x2000);
    }
    
    return false;
}

int main(void)
{
    drv_clocks_init();
    drv_flash_init();
    drv_nvic_init();
    
    backup_data_init();

    isotp_socket_init();
    charon_init(isotp_socket);

    __enable_irq();
    
    uds_reset_e reset_type = (uds_reset_e)backup_data_get(BKPR_RESET_TYPE);
    
    // Сброс состояние регистра вне зависимости от его текущего значения
    backup_data_set(BKPR_RESET_TYPE, 0); 

    if (reset_type != UDS_SOFTWARE_RESET)
    {
        // Ждем установки сессии programming.
        // Если сессия не установлена как programming, 
        // то выполняем переход в основную программу
        if (!wait_programming_session())
        {
            // Проверка основной программы на корректность
            if (is_main_app_correct())
            {
                uint32_t app_addr    = drv_flash_get_start_address(drvFlash_partition_App);
                // адрес Reset Handler
                uint32_t jump_addr   = *(__IO uint32_t *)(app_addr + 4); 
                pFunction jump       = (pFunction)jump_addr;

                RCM_Reset();

                // NVIC DeInit
                __set_BASEPRI(0);
                __set_CONTROL(0);   // Сброс регистра CONTROL (регистр управления состоянием)
                __set_PSP(0);       // Сброс PSP (Process Stack Pointer)

                for (uint8_t i = 0; i < 8; i++) 
                {
                    NVIC->ICER[i] = 0xFFFFFFFF;  // Отключить все прерывания
                    NVIC->ICPR[i] = 0xFFFFFFFF;  // Сбросить все pending-прерывания
                }

                SysTick->CTRL = 0;  // Отключить SysTick
                SysTick->LOAD = 0;  // Сбросить значение загрузки
                SysTick->VAL  = 0;  // Сбросить текущее значение

                SCB->CPACR &= ~(0xF << 20);  // Отключить FPU

                __ISB();  // Барьер инструкций
                __DSB();  // Барьер данных

                SCB->VTOR = app_addr;

                __set_MSP(*(__IO uint32_t*)app_addr);
                jump();
            }
            // else
            // иначе выполняем код загрузчика в ожидании программы
        }
        // else
        // иначе выполняем код загрузчика, 
        // потому что установлена сессия Programming
    }       

    // Bootloader
    while (true)
    {
        isotp_socket_task();
        charon_task();

        if (uds_reset_request)
        {
            uint32_t entry_time = drv_clocks_get_runtime();
            while ((drv_clocks_get_runtime() - entry_time) < 5)
            {
                isotp_socket_task();
                charon_task();
            }

            drv_clocks_mcu_reset();
        }
    }
}
