/* ============================================================================
 * MelhorzynSystem - Timer Driver Implementation
 * PIT at configurable frequency for system timing
 * ============================================================================ */

#include "timer.h"
#include "idt.h"
#include "io.h"

static uint32_t tick_count = 0;
static uint32_t timer_freq = 0;

/* Timer IRQ handler (IRQ 0 = INT 32) */
static void timer_handler(registers_t* regs) {
    (void)regs;
    tick_count++;
}

void timer_init(uint32_t frequency) {
    timer_freq = frequency;
    tick_count = 0;
    
    /* Register IRQ0 handler */
    register_interrupt_handler(32, timer_handler);
    
    /* Calculate PIT divisor */
    uint32_t divisor = PIT_FREQUENCY / frequency;
    
    /* Send command byte: Channel 0, Access mode lobyte/hibyte, Mode 3 (square wave) */
    outb(PIT_COMMAND, 0x36);
    
    /* Send divisor */
    outb(PIT_CHANNEL0, (uint8_t)(divisor & 0xFF));
    outb(PIT_CHANNEL0, (uint8_t)((divisor >> 8) & 0xFF));
    
    /* Enable timer IRQ (unmask IRQ0) */
    uint8_t mask = inb(PIC1_DATA);
    mask &= ~(1 << 0);
    outb(PIC1_DATA, mask);
}

uint32_t timer_get_ticks(void) {
    return tick_count;
}

uint32_t timer_get_seconds(void) {
    if (timer_freq == 0) return 0;
    return tick_count / timer_freq;
}

void timer_wait(uint32_t ticks) {
    uint32_t target = tick_count + ticks;
    while (tick_count < target) {
        hlt();
    }
}

void timer_sleep_ms(uint32_t ms) {
    if (timer_freq == 0) return;
    uint32_t ticks = (ms * timer_freq) / 1000;
    if (ticks == 0) ticks = 1;
    timer_wait(ticks);
}
