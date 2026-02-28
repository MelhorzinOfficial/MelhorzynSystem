/* ============================================================================
 * MelhorzynSystem - VGA Text Mode Driver Implementation
 * Provides text output with colors and cursor control
 * ============================================================================ */

#include "vga.h"
#include "io.h"
#include "string.h"

/* VGA state */
static int vga_col = 0;
static int vga_row = 0;
static uint8_t vga_current_color;
static uint16_t* vga_buffer;

/* ---- Initialization ---- */

void vga_init(void) {
    vga_buffer = (uint16_t*)VGA_MEMORY;
    vga_current_color = vga_entry_color(VGA_COLOR_CYAN, VGA_COLOR_BLACK);
    vga_clear();
    vga_enable_cursor(14, 15);
}

/* ---- Screen operations ---- */

void vga_clear(void) {
    uint16_t blank = vga_entry(' ', vga_current_color);
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        vga_buffer[i] = blank;
    }
    vga_col = 0;
    vga_row = 0;
    vga_set_cursor(0, 0);
}

void vga_set_color(uint8_t color) {
    vga_current_color = color;
}

void vga_scroll(void) {
    if (vga_row >= VGA_HEIGHT) {
        /* Move everything up one line */
        for (int i = 0; i < (VGA_HEIGHT - 1) * VGA_WIDTH; i++) {
            vga_buffer[i] = vga_buffer[i + VGA_WIDTH];
        }
        /* Clear the last line */
        uint16_t blank = vga_entry(' ', vga_current_color);
        for (int i = (VGA_HEIGHT - 1) * VGA_WIDTH; i < VGA_HEIGHT * VGA_WIDTH; i++) {
            vga_buffer[i] = blank;
        }
        vga_row = VGA_HEIGHT - 1;
    }
}

/* ---- Cursor control ---- */

void vga_set_cursor(int x, int y) {
    uint16_t pos = y * VGA_WIDTH + x;
    outb(0x3D4, 0x0F);
    outb(0x3D5, (uint8_t)(pos & 0xFF));
    outb(0x3D4, 0x0E);
    outb(0x3D5, (uint8_t)((pos >> 8) & 0xFF));
}

void vga_get_cursor(int* x, int* y) {
    *x = vga_col;
    *y = vga_row;
}

void vga_enable_cursor(uint8_t cursor_start, uint8_t cursor_end) {
    outb(0x3D4, 0x0A);
    outb(0x3D5, (inb(0x3D5) & 0xC0) | cursor_start);
    outb(0x3D4, 0x0B);
    outb(0x3D5, (inb(0x3D5) & 0xE0) | cursor_end);
}

void vga_disable_cursor(void) {
    outb(0x3D4, 0x0A);
    outb(0x3D5, 0x20);
}

/* ---- Character output ---- */

void vga_putchar(char c) {
    if (c == '\n') {
        vga_newline();
        return;
    }
    if (c == '\r') {
        vga_col = 0;
        return;
    }
    if (c == '\t') {
        vga_col = (vga_col + 4) & ~3;
        if (vga_col >= VGA_WIDTH) {
            vga_newline();
        }
        return;
    }
    if (c == '\b') {
        vga_backspace();
        return;
    }
    
    int index = vga_row * VGA_WIDTH + vga_col;
    vga_buffer[index] = vga_entry(c, vga_current_color);
    vga_col++;
    
    if (vga_col >= VGA_WIDTH) {
        vga_col = 0;
        vga_row++;
        vga_scroll();
    }
    
    vga_set_cursor(vga_col, vga_row);
}

void vga_puts(const char* str) {
    while (*str) {
        vga_putchar(*str);
        str++;
    }
}

void vga_put_colored(const char* str, uint8_t color) {
    uint8_t old_color = vga_current_color;
    vga_current_color = color;
    vga_puts(str);
    vga_current_color = old_color;
}

void vga_newline(void) {
    vga_col = 0;
    vga_row++;
    vga_scroll();
    vga_set_cursor(vga_col, vga_row);
}

void vga_backspace(void) {
    if (vga_col > 0) {
        vga_col--;
    } else if (vga_row > 0) {
        vga_row--;
        vga_col = VGA_WIDTH - 1;
    }
    int index = vga_row * VGA_WIDTH + vga_col;
    vga_buffer[index] = vga_entry(' ', vga_current_color);
    vga_set_cursor(vga_col, vga_row);
}

/* ---- Positioned output ---- */

void vga_put_at(char c, uint8_t color, int x, int y) {
    if (x < 0 || x >= VGA_WIDTH || y < 0 || y >= VGA_HEIGHT) return;
    int index = y * VGA_WIDTH + x;
    vga_buffer[index] = vga_entry(c, color);
}

void vga_puts_at(const char* str, uint8_t color, int x, int y) {
    int i = 0;
    while (str[i] && (x + i) < VGA_WIDTH) {
        vga_put_at(str[i], color, x + i, y);
        i++;
    }
}

/* ---- Drawing primitives ---- */

void vga_draw_box(int x, int y, int width, int height, uint8_t color) {
    /* Corners */
    vga_put_at(0xC9, color, x, y);                         /* ╔ */
    vga_put_at(0xBB, color, x + width - 1, y);             /* ╗ */
    vga_put_at(0xC8, color, x, y + height - 1);            /* ╚ */
    vga_put_at(0xBC, color, x + width - 1, y + height - 1); /* ╝ */
    
    /* Horizontal lines */
    for (int i = 1; i < width - 1; i++) {
        vga_put_at(0xCD, color, x + i, y);                 /* ═ */
        vga_put_at(0xCD, color, x + i, y + height - 1);    /* ═ */
    }
    
    /* Vertical lines */
    for (int i = 1; i < height - 1; i++) {
        vga_put_at(0xBA, color, x, y + i);                 /* ║ */
        vga_put_at(0xBA, color, x + width - 1, y + i);     /* ║ */
    }
}

void vga_fill_rect(int x, int y, int width, int height, char c, uint8_t color) {
    for (int row = y; row < y + height && row < VGA_HEIGHT; row++) {
        for (int col = x; col < x + width && col < VGA_WIDTH; col++) {
            vga_put_at(c, color, col, row);
        }
    }
}

/* ---- Printf implementation ---- */

void vga_printf(const char* fmt, ...) {
    /* Simple printf - uses va_list via stack manipulation */
    uint32_t* args = (uint32_t*)((uint32_t)&fmt + sizeof(fmt));
    int arg_idx = 0;
    char buf[64];
    
    while (*fmt) {
        if (*fmt == '%') {
            fmt++;
            switch (*fmt) {
                case 'd':
                case 'i':
                    itoa((int)args[arg_idx++], buf, 10);
                    vga_puts(buf);
                    break;
                case 'u':
                    utoa(args[arg_idx++], buf, 10);
                    vga_puts(buf);
                    break;
                case 'x':
                case 'X':
                    utoa(args[arg_idx++], buf, 16);
                    vga_puts(buf);
                    break;
                case 'o':
                    utoa(args[arg_idx++], buf, 8);
                    vga_puts(buf);
                    break;
                case 'b':
                    utoa(args[arg_idx++], buf, 2);
                    vga_puts(buf);
                    break;
                case 's':
                    vga_puts((const char*)args[arg_idx++]);
                    break;
                case 'c':
                    vga_putchar((char)args[arg_idx++]);
                    break;
                case '%':
                    vga_putchar('%');
                    break;
                default:
                    vga_putchar('%');
                    vga_putchar(*fmt);
                    break;
            }
        } else {
            vga_putchar(*fmt);
        }
        fmt++;
    }
}
