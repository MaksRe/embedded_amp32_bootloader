/*
 *
 *
 *
 *
 */
 
#include "libraries/user_lib/mymath.h"

uint16_t mceil(uint16_t a, uint16_t b)
{
    uint16_t div = a / b;
    uint8_t rem = (uint8_t)((a % b) > 0);
    return (uint16_t)div + rem;
}
