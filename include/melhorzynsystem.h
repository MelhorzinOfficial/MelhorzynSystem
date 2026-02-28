/* ============================================================================
 * MelhorzynSystem - Main System Header
 * Global definitions and types for the entire OS
 * ============================================================================ */

#ifndef MELHORZYNSYSTEM_H
#define MELHORZYNSYSTEM_H

/* ---- Standard type definitions ---- */
typedef unsigned char       uint8_t;
typedef unsigned short      uint16_t;
typedef unsigned int        uint32_t;
typedef unsigned long long  uint64_t;
typedef signed char         int8_t;
typedef signed short        int16_t;
typedef signed int          int32_t;
typedef signed long long    int64_t;
typedef uint32_t            size_t;
typedef int32_t             ssize_t;
typedef uint8_t             bool;

#define true  1
#define false 0
#define NULL  ((void*)0)

/* ---- System constants ---- */
#define OS_NAME         "MelhorzynSystem"
#define OS_VERSION      "0.1.0"
#define OS_CODENAME     "Genesis"

/* ---- Color theme (Futuristic Cyan/Dark) ---- */
#define THEME_BG        VGA_COLOR_BLACK
#define THEME_FG        VGA_COLOR_CYAN
#define THEME_ACCENT    VGA_COLOR_LIGHT_CYAN
#define THEME_HIGHLIGHT VGA_COLOR_WHITE
#define THEME_ERROR     VGA_COLOR_LIGHT_RED
#define THEME_WARNING   VGA_COLOR_YELLOW
#define THEME_SUCCESS   VGA_COLOR_LIGHT_GREEN
#define THEME_DIM       VGA_COLOR_DARK_GREY

/* ---- Multiboot2 ---- */
#define MULTIBOOT_BOOTLOADER_MAGIC  0x2BADB002

/* ---- Registers structure (pushed by ISR/IRQ stubs) ---- */
typedef struct {
    uint32_t ds;
    uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax;   /* pusha */
    uint32_t int_no, err_code;
    uint32_t eip, cs, eflags, useresp, ss;               /* pushed by CPU */
} registers_t;

/* ---- Function attributes ---- */
#define PACKED      __attribute__((packed))
#define ALIGNED(x)  __attribute__((aligned(x)))
#define NORETURN    __attribute__((noreturn))
#define UNUSED      __attribute__((unused))

#endif /* MELHORZYNSYSTEM_H */
