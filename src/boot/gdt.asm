; ============================================================================
; MelhorzynSystem - GDT (Global Descriptor Table)
; Sets up flat memory model for protected mode
; ============================================================================

section .note.GNU-stack noalloc noexec nowrite progbits

section .data
global gdt_start
global gdt_end
global gdt_descriptor

gdt_start:
    ; Null descriptor (required)
    dq 0x0000000000000000

    ; Code segment descriptor
    ; Base=0, Limit=0xFFFFF, Access=0x9A, Flags=0xC
gdt_code:
    dw 0xFFFF       ; Limit (bits 0-15)
    dw 0x0000       ; Base (bits 0-15)
    db 0x00         ; Base (bits 16-23)
    db 10011010b    ; Access byte: Present, Ring 0, Code, Execute/Read
    db 11001111b    ; Flags: 4KB granularity, 32-bit + Limit (bits 16-19)
    db 0x00         ; Base (bits 24-31)

    ; Data segment descriptor
    ; Base=0, Limit=0xFFFFF, Access=0x92, Flags=0xC
gdt_data:
    dw 0xFFFF       ; Limit (bits 0-15)
    dw 0x0000       ; Base (bits 0-15)
    db 0x00         ; Base (bits 16-23)
    db 10010010b    ; Access byte: Present, Ring 0, Data, Read/Write
    db 11001111b    ; Flags: 4KB granularity, 32-bit + Limit (bits 16-19)
    db 0x00         ; Base (bits 24-31)

    ; User mode code segment descriptor
gdt_user_code:
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 11111010b    ; Access byte: Present, Ring 3, Code, Execute/Read
    db 11001111b
    db 0x00

    ; User mode data segment descriptor
gdt_user_data:
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 11110010b    ; Access byte: Present, Ring 3, Data, Read/Write
    db 11001111b
    db 0x00

gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1     ; Size
    dd gdt_start                     ; Offset

; Segment selectors
CODE_SEG equ gdt_code - gdt_start
DATA_SEG equ gdt_data - gdt_start

section .text
global gdt_load

gdt_load:
    lgdt [gdt_descriptor]
    
    ; Reload segment registers
    mov ax, DATA_SEG
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    
    ; Far jump to reload CS
    jmp CODE_SEG:.flush

.flush:
    ret
