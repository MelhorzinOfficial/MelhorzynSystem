/* ============================================================================
 * MelhorzynSystem - I/O Port Operations
 * Inline assembly for x86 port I/O
 * ============================================================================ */

#ifndef IO_H
#define IO_H

#include "../../include/melhorzynsystem.h"

/* Read a byte from an I/O port */
static inline uint8_t inb(uint16_t port) {
    uint8_t result;
    __asm__ volatile("inb %1, %0" : "=a"(result) : "Nd"(port));
    return result;
}

/* Write a byte to an I/O port */
static inline void outb(uint16_t port, uint8_t data) {
    __asm__ volatile("outb %0, %1" : : "a"(data), "Nd"(port));
}

/* Read a word from an I/O port */
static inline uint16_t inw(uint16_t port) {
    uint16_t result;
    __asm__ volatile("inw %1, %0" : "=a"(result) : "Nd"(port));
    return result;
}

/* Write a word to an I/O port */
static inline void outw(uint16_t port, uint16_t data) {
    __asm__ volatile("outw %0, %1" : : "a"(data), "Nd"(port));
}

/* Read a double word from an I/O port */
static inline uint32_t inl(uint16_t port) {
    uint32_t result;
    __asm__ volatile("inl %1, %0" : "=a"(result) : "Nd"(port));
    return result;
}

/* Write a double word to an I/O port */
static inline void outl(uint16_t port, uint32_t data) {
    __asm__ volatile("outl %0, %1" : : "a"(data), "Nd"(port));
}

/* Wait for I/O operation to complete */
static inline void io_wait(void) {
    outb(0x80, 0);
}

/* Enable interrupts */
static inline void sti(void) {
    __asm__ volatile("sti");
}

/* Disable interrupts */
static inline void cli(void) {
    __asm__ volatile("cli");
}

/* Halt the CPU */
static inline void hlt(void) {
    __asm__ volatile("hlt");
}

#endif /* IO_H */
