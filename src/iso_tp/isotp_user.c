/**
 * @file isotp_user.c
 * @author Little Basdart (twitch.tv/LittleBasdart)
 * @brief ISO TP user function implementation
 * @version 0.1
 * @date 2022-04-18
 * 
 * @copyright Copyright (c) 2022
 * @license GPLv3
 */

#include "drivers/mcu.h"

#include <iso_tp/isotp_defines.h>
#include <iso_tp/isotp_user.h>

#include <drivers/drv_can.h>
#include <drivers/drv_clocks.h>

void isotp_user_debug(const char* message, ...)
{
    (void) message;
    return;
}

int isotp_user_send_can(const uint32_t arbitration_id, const uint8_t* data, const uint8_t size)
{
    int8_t result = drv_can_send(arbitration_id, data, size);
    return (result >= 0) ? ISOTP_PROTOCOL_RESULT_OK : ISOTP_PROTOCOL_RESULT_BUFFER_OVFLW;
}

uint32_t isotp_user_get_ms(void)
{
    return drv_clocks_get_runtime();
}
