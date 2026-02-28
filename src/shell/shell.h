/* ============================================================================
 * MelhorzynSystem - Shell Header
 * ============================================================================ */

#ifndef SHELL_H
#define SHELL_H

#include "../../include/melhorzynsystem.h"

#define SHELL_MAX_INPUT     256
#define SHELL_MAX_ARGS      16
#define SHELL_MAX_HISTORY   32

/* Shell command structure */
typedef struct {
    const char* name;
    const char* description;
    const char* usage;
    void (*handler)(int argc, char* argv[]);
} shell_command_t;

/* Functions */
void shell_init(void);
void shell_run(void);
void shell_print_prompt(void);
void shell_execute(const char* input);
void shell_register_command(const char* name, const char* desc, const char* usage,
                           void (*handler)(int argc, char* argv[]));

#endif /* SHELL_H */
