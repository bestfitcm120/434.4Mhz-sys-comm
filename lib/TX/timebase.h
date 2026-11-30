/*
 * timebase.h  -  1 ms system tick (Timer0, CTC mode)
 */
#ifndef TX_TIMEBASE_H
#define TX_TIMEBASE_H

#include <stdint.h>

/* Start Timer0 and its compare interrupt. Call before sei(). */
void timebase_init(void);

/* Milliseconds since timebase_init(). Wraps after ~49 days.
 * Always compare with (int32_t)(now - deadline) >= 0. */
uint32_t timebase_ms(void);

#endif /* TX_TIMEBASE_H */
