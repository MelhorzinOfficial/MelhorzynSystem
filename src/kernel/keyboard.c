/* ============================================================================
 * MelhorzynSystem - Keyboard Driver Implementation
 * PS/2 Keyboard with US layout scancode translation
 * ============================================================================ */

#include "keyboard.h"
#include "idt.h"
#include "io.h"
#include "vga.h"

/* Keyboard state */
static bool shift_pressed = false;
static bool ctrl_pressed  = false;
static bool alt_pressed   = false;
static bool caps_lock     = false;

/* Key buffer (circular) */
static char key_buffer[KEY_BUFFER_SIZE];
static int  buffer_head = 0;
static int  buffer_tail = 0;

/* Event buffer */
static key_event_t event_buffer[KEY_BUFFER_SIZE];
static int event_head = 0;
static int event_tail = 0;

/* Callback */
static keyboard_callback_t key_callback = NULL;

/* US keyboard layout - normal */
static const char scancode_to_ascii[] = {
    0,   27,  '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0,   'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0,   '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
    '*', 0,   ' ', 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, /* F1-F10 */
    0, 0,  /* Num lock, Scroll lock */
    '7', '8', '9', '-', '4', '5', '6', '+', '1', '2', '3', '0', '.',
    0, 0, 0, 0, 0 /* F11, F12 */
};

/* US keyboard layout - shifted */
static const char scancode_to_ascii_shift[] = {
    0,   27,  '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b',
    '\t', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n',
    0,   'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~',
    0,   '|', 'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0,
    '*', 0,   ' ', 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0,
    '7', '8', '9', '-', '4', '5', '6', '+', '1', '2', '3', '0', '.',
    0, 0, 0, 0, 0
};

/* Add character to buffer */
static void buffer_put(char c) {
    int next = (buffer_head + 1) % KEY_BUFFER_SIZE;
    if (next != buffer_tail) {
        key_buffer[buffer_head] = c;
        buffer_head = next;
    }
}

/* Add event to event buffer */
static void event_put(key_event_t event) {
    int next = (event_head + 1) % KEY_BUFFER_SIZE;
    if (next != event_tail) {
        event_buffer[event_head] = event;
        event_head = next;
    }
}

/* Keyboard IRQ handler (IRQ 1 = INT 33) */
static void keyboard_handler(registers_t* regs) {
    (void)regs;
    UNUSED uint8_t status = inb(KEYBOARD_STATUS_PORT);
    uint8_t scancode = inb(KEYBOARD_DATA_PORT);
    
    bool released = (scancode & 0x80) != 0;
    uint8_t key = scancode & 0x7F;
    
    /* Handle modifier keys */
    switch (key) {
        case KEY_LSHIFT:
        case KEY_RSHIFT:
            shift_pressed = !released;
            return;
        case KEY_LCTRL:
            ctrl_pressed = !released;
            return;
        case KEY_LALT:
            alt_pressed = !released;
            return;
        case KEY_CAPSLOCK:
            if (!released) caps_lock = !caps_lock;
            return;
    }
    
    if (released) return; /* Only process key presses */
    
    /* Translate scancode to ASCII */
    char c = 0;
    if (key < sizeof(scancode_to_ascii)) {
        if (shift_pressed) {
            c = scancode_to_ascii_shift[key];
        } else {
            c = scancode_to_ascii[key];
        }
        
        /* Apply caps lock */
        if (caps_lock && c >= 'a' && c <= 'z') {
            c -= 32;
        } else if (caps_lock && c >= 'A' && c <= 'Z' && !shift_pressed) {
            /* caps lock already uppercase */
        }
    }
    
    /* Create key event */
    key_event_t event;
    event.character = c;
    event.scancode = key;
    event.pressed = true;
    event.shift = shift_pressed;
    event.ctrl = ctrl_pressed;
    event.alt = alt_pressed;
    
    /* Store in buffers */
    if (c != 0) {
        buffer_put(c);
    }
    event_put(event);
    
    /* Call callback if registered */
    if (key_callback != NULL) {
        key_callback(event);
    }
}

/* ---- Public API ---- */

void keyboard_init(void) {
    /* Clear buffers */
    buffer_head = buffer_tail = 0;
    event_head = event_tail = 0;
    
    /* Register IRQ1 handler */
    register_interrupt_handler(33, keyboard_handler);
    
    /* Enable keyboard IRQ (unmask IRQ1) */
    uint8_t mask = inb(PIC1_DATA);
    mask &= ~(1 << 1); /* Clear bit 1 */
    outb(PIC1_DATA, mask);
}

char keyboard_getchar(void) {
    /* Blocking read - wait for key */
    while (buffer_head == buffer_tail) {
        hlt(); /* Wait for interrupt */
    }
    char c = key_buffer[buffer_tail];
    buffer_tail = (buffer_tail + 1) % KEY_BUFFER_SIZE;
    return c;
}

bool keyboard_has_key(void) {
    return buffer_head != buffer_tail;
}

key_event_t keyboard_get_event(void) {
    while (event_head == event_tail) {
        hlt();
    }
    key_event_t event = event_buffer[event_tail];
    event_tail = (event_tail + 1) % KEY_BUFFER_SIZE;
    return event;
}

void keyboard_set_callback(keyboard_callback_t cb) {
    key_callback = cb;
}

bool keyboard_is_shift(void) { return shift_pressed; }
bool keyboard_is_ctrl(void)  { return ctrl_pressed; }
bool keyboard_is_alt(void)   { return alt_pressed; }
