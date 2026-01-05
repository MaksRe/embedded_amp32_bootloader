/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-02-16     RevkovMS       the first version
 */
#ifndef DRIVERS_H_DRV_CLOCKS_H_
#define DRIVERS_H_DRV_CLOCKS_H_

    #include "mcu.h"

    void drv_clocks_init(void);
    uint32_t drv_clocks_get_runtime(void);
    void drv_clocks_mcu_reset(void);

#endif /* DRIVERS_H_DRV_CLOCKS_H_ */
