/* ============================================================================
 * MelhorzynSystem - VGA Text Mode Driver Header
 * ============================================================================ */

#ifndef VGA_H
#define VGA_H

#include "../../include/melhorzynsystem.h"

/* VGA text mode dimensions */
#define VGA_WIDTH  80
#define VGA_HEIGHT 25
#define VGA_MEMORY 0xB8000

/* VGA color constants */
typedef enum {
    VGA_COLOR_BLACK         = 0,
    VGA_COLOR_BLUE          = 1,
    VGA_COLOR_GREEN         = 2,
    VGA_COLOR_CYAN          = 3,
    VGA_COLOR_RED           = 4,
    VGA_COLOR_MAGENTA       = 5,
    VGA_COLOR_BROWN         = 6,
    VGA_COLOR_LIGHT_GREY    = 7,
    VGA_COLOR_DARK_GREY     = 8,
    VGA_COLOR_LIGHT_BLUE    = 9,
    VGA_COLOR_LIGHT_GREEN   = 10,
    VGA_COLOR_LIGHT_CYAN    = 11,
    VGA_COLOR_LIGHT_RED     = 12,
    VGA_COLOR_LIGHT_MAGENTA = 13,
    VGA_COLOR_YELLOW        = 14,
    VGA_COLOR_WHITE         = 15,
} vga_color_t;

/* Create a VGA color byte */
static inline uint8_t vga_entry_color(vga_color_t fg, vga_color_t bg) {
    return fg | (bg << 4);
}

/* Create a VGA character entry */
static inline uint16_t vga_entry(unsigned char c, uint8_t color) {
    return (uint16_t)c | ((uint16_t)color << 8);
}

/* VGA driver functions */
void vga_init(void);
void vga_clear(void);
void vga_set_color(uint8_t color);
void vga_set_cursor(int x, int y);
void vga_get_cursor(int* x, int* y);
void vga_enable_cursor(uint8_t cursor_start, uint8_t cursor_end);
void vga_disable_cursor(void);
void vga_putchar(char c);
void vga_puts(const char* str);
void vga_put_colored(const char* str, uint8_t color);
void vga_printf(const char* fmt, ...);
void vga_scroll(void);
void vga_newline(void);
void vga_backspace(void);
void vga_put_at(char c, uint8_t color, int x, int y);
void vga_puts_at(const char* str, uint8_t color, int x, int y);
void vga_draw_box(int x, int y, int width, int height, uint8_t color);
void vga_fill_rect(int x, int y, int width, int height, char c, uint8_t color);

#endif /* VGA_H */
