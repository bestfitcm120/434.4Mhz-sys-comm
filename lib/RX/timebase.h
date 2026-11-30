/*
 * timebase.h  -  1 ms system tick (Timer0, CTC mode)
 */
#ifndef RX_TIMEBASE_H
#define RX_TIMEBASE_H

#include <stdint.h>

void     timebase_init(void);

/* Milliseconds since timebase_init(). Compare with
 * (int32_t)(now - deadline) >= 0 to be safe across wrap-around. */
uint32_t timebase_ms(void);

#endif /* RX_TIMEBASE_H */
