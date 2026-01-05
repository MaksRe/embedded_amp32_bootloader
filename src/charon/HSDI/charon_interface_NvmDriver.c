
#include <drivers/drv_flash.h>

#include "HSDI/charon_interface_NvmDriver.h"

#include <string.h>

bool charon_NvmDriver_checkAddressRange (uint32_t address, uint32_t length)
{
    uint32_t startAddress = drv_flash_get_start_address(drvFlash_partition_App);
    uint32_t endAddress = startAddress + drv_flash_get_length(drvFlash_partition_App);

    bool rangeValid = false;
    if ( (address >= startAddress) && ((address + length) <= endAddress) )
    {
        rangeValid = true;
    }
    return rangeValid;
}

uds_responseCode_t charon_NvmDriver_write (uint32_t address, const uint8_t* data, uint32_t size)
{
    uds_responseCode_t result = uds_responseCode_PositiveResponse;
    
    // Так как записываем по 4 байта (uint32_t),
    // то необходимо проверять адрес и длину данных
    if ((address & 0x3) != 0)
    {
        TODO(надо обработать ошибку uds_responseCode_GeneralProgrammingFailure)
        result = uds_responseCode_GeneralProgrammingFailure;
    }
    else
    {
        uint8_t rem = size & 0x3;
        uint16_t i = 0;
        uint32_t word = 0;
        
        for (; i < (size - rem); i += 4)
        {
            word = data[i + 3];
            word = (word << 8) | data[i + 2];
            word = (word << 8) | data[i + 1];
            word = (word << 8) | data[i + 0];
            
            drv_flash_write(address + i, word);
        }
        
        switch (rem)
        {
            case 1:
            {
                word = data[i];
                word |= 0xffffffu << 8;
                
                break;
            }
            case 2:
            {
                word = data[i];
                word |= data[i + 1] << 8;
                word |= 0xffffu << 16;
                
                break;
            }
            case 3:
            {
                word = data[i];
                word |= data[i + 1] << 8;
                word |= data[i + 2] << 16;
                word |= 0xffu << 24;
                
                break;
            }
            default:
                return result;
        }
            
        drv_flash_write(address + i, word);
    }
    
    return result;
}

void charon_NvmDriver_read (uint32_t address, uint8_t* data, uint32_t size)
{
    memcpy(data, (const void *)address, size);
}

void charon_NvmDriver_erase (void)
{
    drv_flash_erase_partition(drvFlash_partition_App);
}

