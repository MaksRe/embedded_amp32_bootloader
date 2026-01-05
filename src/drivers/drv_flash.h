/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-02-06     RevkovMS       the first version
 */
#ifndef APPLICATIONS_FLASH_DRIVER_H_
#define APPLICATIONS_FLASH_DRIVER_H_

    #include "mcu.h"

    /**
     * @brief List of all available flash partitions.
     */
    typedef enum
    {
        drvFlash_partition_Bootloader,
        drvFlash_partition_App,
        drvFlash_partition_Log,
        drvFlash_partition_Parameters,

        drvFlash_partition_count
    } drv_flash_partition_t;

    void drv_flash_init(void);
    
    bool drv_flash_write(uint32_t address, uint32_t data);

    uint32_t drv_flash_get_start_address(drv_flash_partition_t partition);
    uint32_t drv_flash_get_length(drv_flash_partition_t partition);
    bool drv_flash_erase_page_by_address(uint32_t address);
    bool drv_flash_erase_partition(drv_flash_partition_t partition);

#endif /* APPLICATIONS_FLASH_DRIVER_H_ */
