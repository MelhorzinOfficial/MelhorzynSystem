/* ============================================================================
 * MelhorzynSystem - IDT (Interrupt Descriptor Table) Header
 * ============================================================================ */

#ifndef IDT_H
#define IDT_H

#include "../../include/melhorzynsystem.h"

/* IDT entry structure */
typedef struct {
    uint16_t base_low;      /* Lower 16 bits of handler address */
    uint16_t selector;      /* Kernel code segment selector */
    uint8_t  always0;       /* Always zero */
    uint8_t  flags;         /* Type and attributes */
    uint16_t base_high;     /* Upper 16 bits of handler address */
} PACKED idt_entry_t;

/* IDT pointer structure */
typedef struct {
    uint16_t limit;
    uint32_t base;
} PACKED idt_ptr_t;

/* Number of IDT entries */
#define IDT_ENTRIES 256

/* PIC ports */
#define PIC1_COMMAND    0x20
#define PIC1_DATA       0x21
#define PIC2_COMMAND    0xA0
#define PIC2_DATA       0xA1
#define PIC_EOI         0x20

/* ICW1 flags */
#define ICW1_ICW4       0x01
#define ICW1_INIT       0x10

/* ICW4 flags */
#define ICW4_8086       0x01

/* IDT functions */
void idt_init(void);
void idt_set_gate(uint8_t num, uint32_t base, uint16_t selector, uint8_t flags);
void pic_remap(void);
void pic_send_eoi(uint8_t irq);
void register_interrupt_handler(uint8_t n, void (*handler)(registers_t*));

/* ISR declarations (defined in idt_asm.asm) */
extern void isr0(void);
extern void isr1(void);
extern void isr2(void);
extern void isr3(void);
extern void isr4(void);
extern void isr5(void);
extern void isr6(void);
extern void isr7(void);
extern void isr8(void);
extern void isr9(void);
extern void isr10(void);
extern void isr11(void);
extern void isr12(void);
extern void isr13(void);
extern void isr14(void);
extern void isr15(void);
extern void isr16(void);
extern void isr17(void);
extern void isr18(void);
extern void isr19(void);
extern void isr20(void);
extern void isr21(void);
extern void isr22(void);
extern void isr23(void);
extern void isr24(void);
extern void isr25(void);
extern void isr26(void);
extern void isr27(void);
extern void isr28(void);
extern void isr29(void);
extern void isr30(void);
extern void isr31(void);

/* IRQ declarations */
extern void irq0(void);
extern void irq1(void);
extern void irq2(void);
extern void irq3(void);
extern void irq4(void);
extern void irq5(void);
extern void irq6(void);
extern void irq7(void);
extern void irq8(void);
extern void irq9(void);
extern void irq10(void);
extern void irq11(void);
extern void irq12(void);
extern void irq13(void);
extern void irq14(void);
extern void irq15(void);

#endif /* IDT_H */
