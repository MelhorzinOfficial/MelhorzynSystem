/* ============================================================================
 * MelhorzynSystem - Keyboard Driver Header
 * PS/2 Keyboard driver with scancode translation
 * ============================================================================ */

#ifndef KEYBOARD_H
#define KEYBOARD_H

#include "../../include/melhorzynsystem.h"

/* Keyboard ports */
#define KEYBOARD_DATA_PORT    0x60
#define KEYBOARD_STATUS_PORT  0x64
#define KEYBOARD_COMMAND_PORT 0x64

/* Special keys */
#define KEY_ESCAPE      0x01
#define KEY_BACKSPACE   0x0E
#define KEY_TAB         0x0F
#define KEY_ENTER       0x1C
#define KEY_LCTRL       0x1D
#define KEY_LSHIFT      0x2A
#define KEY_RSHIFT      0x36
#define KEY_LALT        0x38
#define KEY_CAPSLOCK    0x3A
#define KEY_F1          0x3B
#define KEY_F2          0x3C
#define KEY_F3          0x3D
#define KEY_F4          0x3E
#define KEY_F5          0x3F
#define KEY_F6          0x40
#define KEY_F7          0x41
#define KEY_F8          0x42
#define KEY_F9          0x43
#define KEY_F10         0x44
#define KEY_F11         0x57
#define KEY_F12         0x58
#define KEY_NUMLOCK     0x45
#define KEY_SCROLLLOCK  0x46
#define KEY_HOME        0x47
#define KEY_UP          0x48
#define KEY_PAGEUP      0x49
#define KEY_LEFT        0x4B
#define KEY_RIGHT       0x4D
#define KEY_END         0x4F
#define KEY_DOWN        0x50
#define KEY_PAGEDOWN    0x51
#define KEY_INSERT      0x52
#define KEY_DELETE      0x53

/* Key buffer size */
#define KEY_BUFFER_SIZE 256

/* Key event structure */
typedef struct {
    char    character;      /* ASCII character (0 if special key) */
    uint8_t scancode;       /* Raw scancode */
    bool    pressed;        /* true = pressed, false = released */
    bool    shift;          /* Shift held */
    bool    ctrl;           /* Ctrl held */
    bool    alt;            /* Alt held */
} key_event_t;

/* Keyboard callback type */
typedef void (*keyboard_callback_t)(key_event_t event);

/* Functions */
void keyboard_init(void);
char keyboard_getchar(void);                      /* Blocking read */
bool keyboard_has_key(void);                       /* Check if key available */
key_event_t keyboard_get_event(void);              /* Get key event */
void keyboard_set_callback(keyboard_callback_t cb); /* Set callback for key events */
bool keyboard_is_shift(void);
bool keyboard_is_ctrl(void);
bool keyboard_is_alt(void);

#endif /* KEYBOARD_H */
