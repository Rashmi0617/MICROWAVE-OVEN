#ifndef TIMER_H
#define TIMER_H

#include <xc.h>


#define TIMER_TICK_MS   1


typedef enum
{
    SWT_LOGIN_ENTRY = 0,  
    SWT_IDLE,          
    SWT_LOCKOUT,          
    SWT_LONGPRESS,     
    SWT_BLINK,             
    SWT_DASH,              
    NUM_SW_TIMERS
} sw_timer_id_t;


void init_timer(void);


void timer_tick(void);


unsigned long millis(void);


void timer_start(sw_timer_id_t id, unsigned long ms);


unsigned char timer_expired(sw_timer_id_t id);


void timer_stop(sw_timer_id_t id);

#endif /* TIMER_H */
