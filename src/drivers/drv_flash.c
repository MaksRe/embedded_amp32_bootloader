/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-02-06     RevkovMS       the first version
 */

#include "mcu.h"

#include "drivers/drv_flash.h"

// Данные значения справедливы для МК APM32F103CBT7
// Всего 128 сттраниц по 1K     
     
#define PAGE_SIZE   (1024)
#define BASE_ADDR   (0x08000000U)

#define BOOTLOADER_SIZE (30 * PAGE_SIZE)
#define APP_SIZE        (80 * PAGE_SIZE)
#define LOG_SIZE        (10 * PAGE_SIZE)
#define PARAM_SIZE      (8  * PAGE_SIZE)

static struct {
    uint32_t startaddress;
    uint32_t length;
} partitionLookupTable[drvFlash_partition_count] = {
    {.length = BOOTLOADER_SIZE},
    {.length = APP_SIZE},
    {.length = LOG_SIZE},
    {.length = PARAM_SIZE}
};
#define TABLE_SIZE (sizeof(partitionLookupTable)/sizeof(partitionLookupTable[0]))

void drv_flash_init(void)
{
    FMC_ConfigLatency(FMC_LATENCY_2);
    FMC_EnablePrefetchBuffer();
    FMC_DisableHalfCycleAccess();
    
    partitionLookupTable[0].startaddress = BASE_ADDR;
    for (uint8_t i = 1; i < TABLE_SIZE; i++)
    {
        partitionLookupTable[i].startaddress = 
            partitionLookupTable[i - 1].startaddress + partitionLookupTable[i - 1].length;
    }
}

uint32_t drv_flash_get_start_address(drv_flash_partition_t partition)
{
    if (partition >= drvFlash_partition_count)
        return 0;
    
    return partitionLookupTable[partition].startaddress;
}

uint32_t drv_flash_get_length(drv_flash_partition_t partition)
{
    if (partition >= drvFlash_partition_count)
        return 0;
    
    return partitionLookupTable[partition].length;
}

bool drv_flash_erase_page_by_address(uint32_t address)
{
    return (FMC_ErasePage(address) == FMC_STATUS_COMPLETE);
}

bool drv_flash_erase_partition(drv_flash_partition_t partition)
{
    if (partition >= drvFlash_partition_count)
        return false;

    uint32_t address = partitionLookupTable[partition].startaddress;
    int32_t length = (int32_t)partitionLookupTable[partition].length;

    FMC_Unlock();
        
        while (length > 0)
        {
            if (FMC_ErasePage(address) != FMC_STATUS_COMPLETE)
                return false;        

            if ((length - PAGE_SIZE) >= 0)
                length -= PAGE_SIZE;

            address += PAGE_SIZE;
        }

    FMC_Lock();
        
    return true;
}

bool drv_flash_write(uint32_t address, uint32_t data)
{
    FMC_STATUS_T status = FMC_STATUS_ERROR_PG;
    
    FMC_Unlock();
        status = FMC_ProgramWord(address, data);
    FMC_Lock();
    
    return (status == FMC_STATUS_COMPLETE);
}

