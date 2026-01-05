/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-05-16     RevkovMS       the first version
 */
#ifndef APPLICATIONS_TYPES_H_
#define APPLICATIONS_TYPES_H_

    #include "stdint.h"

    typedef union {
        uint8_t bytes[8];
        uint16_t words[4];
        uint32_t lwords[2];
    } data8_u;


#endif /* APPLICATIONS_TYPES_H_ */
