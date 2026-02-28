/* ============================================================================
 * MelhorzynSystem - Timer Driver Header
 * Programmable Interval Timer (PIT)
 * ============================================================================ */

#ifndef TIMER_H
#define TIMER_H

#include "../../include/melhorzynsystem.h"

/* PIT ports */
#define PIT_CHANNEL0    0x40
#define PIT_CHANNEL1    0x41
#define PIT_CHANNEL2    0x42
#define PIT_COMMAND     0x43

/* PIT base frequency */
#define PIT_FREQUENCY   1193180

/* Functions */
void     timer_init(uint32_t frequency);
uint32_t timer_get_ticks(void);
uint32_t timer_get_seconds(void);
void     timer_wait(uint32_t ticks);
void     timer_sleep_ms(uint32_t ms);

#endif /* TIMER_H */
