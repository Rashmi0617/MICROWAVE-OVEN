

#include <xc.h>
#include "timer.h"

#define TMR0_PRELOAD   100   /* 256 - 156, gives ~1 ms per overflow */

static volatile unsigned long g_millis = 0;
static volatile unsigned long countdown[NUM_SW_TIMERS];
static volatile unsigned char active[NUM_SW_TIMERS];

void init_timer(void)
{
    unsigned char i;

    /* Timer0 clock source = internal instruction cycle (Fosc/4). */
    OPTION_REGbits.T0CS = 0;
    /* Assign the prescaler to Timer0 (not the WDT). */
    OPTION_REGbits.PSA  = 0;
    /* Prescaler = 1:32  -> PS<2:0> = 0b100. */
    OPTION_REGbits.PS2  = 1;
    OPTION_REGbits.PS1  = 0;
    OPTION_REGbits.PS0  = 0;

    TMR0 = TMR0_PRELOAD;

    for (i = 0; i < NUM_SW_TIMERS; i++)
    {
        active[i] = 0;
        countdown[i] = 0;
    }

    TMR0IF = 0;   /* clear any pending overflow flag */
    TMR0IE = 1;   /* enable Timer0 overflow interrupt */
    GIE    = 1;   /* global interrupt enable          */
}

void timer_tick(void)
{
    unsigned char i;

    TMR0 = TMR0_PRELOAD;   /* reload for the next ~1 ms window */
    g_millis++;

    for (i = 0; i < NUM_SW_TIMERS; i++)
    {
        if (active[i] && countdown[i])
        {
            countdown[i]--;
        }
    }
}

unsigned long millis(void)
{
    unsigned long m;
    unsigned char gie = GIE;   /* save current interrupt state */

    GIE = 0;                   /* atomic 32-bit read */
    m = g_millis;
    if (gie) GIE = 1;                 /* restore */

    return m;
}

void timer_start(sw_timer_id_t id, unsigned long ms)
{
    unsigned char gie = GIE;

    GIE = 0;
    countdown[id] = ms / TIMER_TICK_MS;
    active[id] = 1;
    if (gie) GIE = 1; 
}

unsigned char timer_expired(sw_timer_id_t id)
{
    
    unsigned char expired;
    unsigned char gie = GIE;

    GIE = 0;
    expired = (active[id] && countdown[id] == 0);
    if (gie) GIE = 1; 

    return expired;
}

void timer_stop(sw_timer_id_t id)
{
    active[id] = 0;
}
