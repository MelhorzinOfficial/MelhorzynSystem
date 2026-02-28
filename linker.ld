/* ============================================================================
 * MelhorzynSystem - Linker Script
 * Defines memory layout for the kernel binary
 * ============================================================================ */

ENTRY(_start)

SECTIONS
{
    /* Kernel starts at 1MB (standard for x86 kernels) */
    . = 1M;

    /* Multiboot header must be first */
    .multiboot_header ALIGN(8) :
    {
        *(.multiboot_header)
    }

    /* Text section (code) */
    .text ALIGN(4K) :
    {
        *(.text)
        *(.text.*)
    }

    /* Read-only data */
    .rodata ALIGN(4K) :
    {
        *(.rodata)
        *(.rodata.*)
    }

    /* Initialized data */
    .data ALIGN(4K) :
    {
        *(.data)
        *(.data.*)
    }

    /* Uninitialized data (BSS) */
    .bss ALIGN(4K) :
    {
        *(COMMON)
        *(.bss)
        *(.bss.*)
    }

    /* Kernel end marker */
    _kernel_end = .;

    /* Discard unnecessary sections */
    /DISCARD/ :
    {
        *(.comment)
        *(.note.*)
        *(.eh_frame)
    }
}
