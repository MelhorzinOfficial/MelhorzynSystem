; ============================================================================
; MelhorzynSystem - Stage 1 Bootloader
; Multiboot 1 compliant boot entry point (compatible with QEMU -kernel)
; ============================================================================

; Multiboot 1 constants
MULTIBOOT_MAGIC         equ 0x1BADB002
MULTIBOOT_FLAGS         equ 0x00000003  ; Align modules + memory info
MULTIBOOT_CHECKSUM      equ -(MULTIBOOT_MAGIC + MULTIBOOT_FLAGS)

; Kernel stack size
KERNEL_STACK_SIZE       equ 16384  ; 16 KB

section .multiboot_header
align 4
multiboot_header_start:
    dd MULTIBOOT_MAGIC
    dd MULTIBOOT_FLAGS
    dd MULTIBOOT_CHECKSUM
multiboot_header_end:

section .note.GNU-stack noalloc noexec nowrite progbits

section .bss
align 16
stack_bottom:
    resb KERNEL_STACK_SIZE
stack_top:

section .text
global _start
extern kernel_main

_start:
    ; Set up the stack
    mov esp, stack_top

    ; Push multiboot info pointer and magic number
    push ebx                ; Multiboot info structure pointer
    push eax                ; Multiboot magic number

    ; Call the kernel main function
    call kernel_main

    ; If kernel_main returns, halt the CPU
.halt:
    cli
    hlt
    jmp .halt
