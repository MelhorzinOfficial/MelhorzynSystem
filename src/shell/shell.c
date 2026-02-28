/* ============================================================================
 * MelhorzynSystem - Shell Implementation
 * Interactive command shell with line editing
 * ============================================================================ */

#include "shell.h"
#include "commands.h"
#include "../kernel/vga.h"
#include "../kernel/keyboard.h"
#include "../kernel/string.h"
#include "../fs/vfs.h"

/* Shell state */
static char input_buffer[SHELL_MAX_INPUT];
static int  input_pos = 0;
static char history[SHELL_MAX_HISTORY][SHELL_MAX_INPUT];
static int  history_count = 0;
static int  history_index = 0;

/* Command registry */
#define MAX_COMMANDS 64
static shell_command_t commands[MAX_COMMANDS];
static int command_count = 0;

/* ---- Command registration ---- */

void shell_register_command(const char* name, const char* desc, const char* usage,
                           void (*handler)(int argc, char* argv[])) {
    if (command_count >= MAX_COMMANDS) return;
    
    commands[command_count].name = name;
    commands[command_count].description = desc;
    commands[command_count].usage = usage;
    commands[command_count].handler = handler;
    command_count++;
}

/* ---- Shell initialization ---- */

void shell_init(void) {
    input_pos = 0;
    history_count = 0;
    history_index = 0;
    command_count = 0;
    memset(input_buffer, 0, SHELL_MAX_INPUT);
    
    /* Register built-in commands */
    commands_register_all();
}

/* ---- Prompt ---- */

void shell_print_prompt(void) {
    uint8_t user_color = vga_entry_color(VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK);
    uint8_t path_color = vga_entry_color(VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK);
    uint8_t prompt_color = vga_entry_color(VGA_COLOR_WHITE, VGA_COLOR_BLACK);
    
    vga_put_colored("melhor", user_color);
    vga_put_colored("zyn", vga_entry_color(VGA_COLOR_CYAN, VGA_COLOR_BLACK));
    vga_put_colored("@", vga_entry_color(VGA_COLOR_DARK_GREY, VGA_COLOR_BLACK));
    vga_put_colored("system", user_color);
    vga_put_colored(":", vga_entry_color(VGA_COLOR_DARK_GREY, VGA_COLOR_BLACK));
    vga_put_colored(fs_get_cwd(), path_color);
    vga_put_colored(" $ ", prompt_color);
}

/* ---- Add to history ---- */

static void add_to_history(const char* cmd) {
    if (strlen(cmd) == 0) return;
    
    /* Don't add duplicates */
    if (history_count > 0 && strcmp(history[history_count - 1], cmd) == 0) return;
    
    if (history_count < SHELL_MAX_HISTORY) {
        strcpy(history[history_count], cmd);
        history_count++;
    } else {
        /* Shift history */
        for (int i = 0; i < SHELL_MAX_HISTORY - 1; i++) {
            strcpy(history[i], history[i + 1]);
        }
        strcpy(history[SHELL_MAX_HISTORY - 1], cmd);
    }
    history_index = history_count;
}

/* ---- Command execution ---- */

void shell_execute(const char* input) {
    if (strlen(input) == 0) return;
    
    /* Parse input into argv */
    char cmd_copy[SHELL_MAX_INPUT];
    strncpy(cmd_copy, input, SHELL_MAX_INPUT - 1);
    
    char* argv[SHELL_MAX_ARGS];
    int argc = 0;
    
    char* token = strtok(cmd_copy, " \t");
    while (token != NULL && argc < SHELL_MAX_ARGS) {
        argv[argc++] = token;
        token = strtok(NULL, " \t");
    }
    
    if (argc == 0) return;
    
    /* Find and execute command */
    for (int i = 0; i < command_count; i++) {
        if (strcmp(argv[0], commands[i].name) == 0) {
            commands[i].handler(argc, argv);
            return;
        }
    }
    
    /* Command not found */
    uint8_t err_color = vga_entry_color(VGA_COLOR_LIGHT_RED, VGA_COLOR_BLACK);
    vga_put_colored("Command not found: ", err_color);
    vga_put_colored(argv[0], err_color);
    vga_puts("\n");
    vga_put_colored("Type 'help' for available commands.\n",
                  vga_entry_color(VGA_COLOR_DARK_GREY, VGA_COLOR_BLACK));
}

/* ---- Main shell loop ---- */

void shell_run(void) {
    shell_print_prompt();
    
    while (1) {
        key_event_t event = keyboard_get_event();
        
        if (!event.pressed) continue;
        
        /* Handle special keys */
        switch (event.scancode) {
            case KEY_UP:
                /* History navigation - up */
                if (history_index > 0) {
                    history_index--;
                    /* Clear current input */
                    while (input_pos > 0) {
                        vga_backspace();
                        input_pos--;
                    }
                    /* Copy from history */
                    strcpy(input_buffer, history[history_index]);
                    input_pos = strlen(input_buffer);
                    vga_puts(input_buffer);
                }
                continue;
                
            case KEY_DOWN:
                /* History navigation - down */
                while (input_pos > 0) {
                    vga_backspace();
                    input_pos--;
                }
                if (history_index < history_count - 1) {
                    history_index++;
                    strcpy(input_buffer, history[history_index]);
                    input_pos = strlen(input_buffer);
                    vga_puts(input_buffer);
                } else {
                    history_index = history_count;
                    memset(input_buffer, 0, SHELL_MAX_INPUT);
                    input_pos = 0;
                }
                continue;
                
            default:
                break;
        }
        
        char c = event.character;
        if (c == 0) continue;
        
        if (c == '\n') {
            vga_putchar('\n');
            input_buffer[input_pos] = '\0';
            
            if (input_pos > 0) {
                add_to_history(input_buffer);
                shell_execute(input_buffer);
            }
            
            memset(input_buffer, 0, SHELL_MAX_INPUT);
            input_pos = 0;
            shell_print_prompt();
            
        } else if (c == '\b') {
            if (input_pos > 0) {
                input_pos--;
                input_buffer[input_pos] = '\0';
                vga_backspace();
            }
            
        } else if (c == '\t') {
            /* Tab completion - find matching commands */
            if (input_pos > 0) {
                int matches = 0;
                const char* last_match = NULL;
                for (int i = 0; i < command_count; i++) {
                    if (strncmp(input_buffer, commands[i].name, input_pos) == 0) {
                        matches++;
                        last_match = commands[i].name;
                    }
                }
                if (matches == 1 && last_match != NULL) {
                    /* Auto-complete */
                    const char* remaining = last_match + input_pos;
                    while (*remaining) {
                        input_buffer[input_pos++] = *remaining;
                        vga_putchar(*remaining);
                        remaining++;
                    }
                    input_buffer[input_pos++] = ' ';
                    vga_putchar(' ');
                    input_buffer[input_pos] = '\0';
                } else if (matches > 1) {
                    /* Show all matches */
                    vga_puts("\n");
                    for (int i = 0; i < command_count; i++) {
                        if (strncmp(input_buffer, commands[i].name, input_pos) == 0) {
                            vga_put_colored(commands[i].name, 
                                          vga_entry_color(VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK));
                            vga_puts("  ");
                        }
                    }
                    vga_puts("\n");
                    shell_print_prompt();
                    vga_puts(input_buffer);
                }
            }
            
        } else if (input_pos < SHELL_MAX_INPUT - 1) {
            /* Regular character */
            input_buffer[input_pos++] = c;
            vga_putchar(c);
        }
    }
}
