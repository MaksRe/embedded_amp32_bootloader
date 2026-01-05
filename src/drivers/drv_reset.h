/**
 *
 *
 *
 *
 */

#ifndef _RESET_H_
#define _RESET_H_

    #include "mcu.h"

    extern volatile bool reset_status;

    #define set_reset_status(status)    reset_status = status
    #define get_reset_status()          reset_status

    void reset_monitor(void);
    
#endif
