/* ============================================================================
 * MelhorzynSystem - Shell Commands Implementation
 * All built-in shell commands
 * ============================================================================ */

#include "commands.h"
#include "shell.h"
#include "../kernel/vga.h"
#include "../kernel/string.h"
#include "../kernel/memory.h"
#include "../kernel/timer.h"
#include "../kernel/io.h"
#include "../fs/vfs.h"

/* Color shorthand */
#define C_CYAN    vga_entry_color(VGA_COLOR_CYAN, VGA_COLOR_BLACK)
#define C_LCYAN   vga_entry_color(VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK)
#define C_WHITE   vga_entry_color(VGA_COLOR_WHITE, VGA_COLOR_BLACK)
#define C_GREY    vga_entry_color(VGA_COLOR_DARK_GREY, VGA_COLOR_BLACK)
#define C_GREEN   vga_entry_color(VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK)
#define C_RED     vga_entry_color(VGA_COLOR_LIGHT_RED, VGA_COLOR_BLACK)
#define C_YELLOW  vga_entry_color(VGA_COLOR_YELLOW, VGA_COLOR_BLACK)

/* ---- Register all commands ---- */

void commands_register_all(void) {
    shell_register_command("help",     "Show available commands",      "help [command]",     cmd_help);
    shell_register_command("clear",    "Clear the screen",             "clear",              cmd_clear);
    shell_register_command("echo",     "Print text to screen",         "echo <text>",        cmd_echo);
    shell_register_command("ls",       "List directory contents",      "ls [path]",          cmd_ls);
    shell_register_command("cd",       "Change directory",             "cd <path>",          cmd_cd);
    shell_register_command("pwd",      "Print working directory",      "pwd",                cmd_pwd);
    shell_register_command("mkdir",    "Create a directory",           "mkdir <name>",       cmd_mkdir);
    shell_register_command("touch",    "Create an empty file",         "touch <name>",       cmd_touch);
    shell_register_command("cat",      "Display file contents",        "cat <file>",         cmd_cat);
    shell_register_command("rm",       "Remove a file",               "rm <file>",          cmd_rm);
    shell_register_command("mv",       "Rename a file",               "mv <old> <new>",     cmd_mv);
    shell_register_command("write",    "Write text to a file",         "write <file> <text>", cmd_write);
    shell_register_command("sysinfo",  "Display system information",   "sysinfo",            cmd_sysinfo);
    shell_register_command("meminfo",  "Display memory information",   "meminfo",            cmd_meminfo);
    shell_register_command("uptime",   "Show system uptime",           "uptime",             cmd_uptime);
    shell_register_command("reboot",   "Reboot the system",            "reboot",             cmd_reboot);
    shell_register_command("shutdown", "Shutdown the system",          "shutdown",           cmd_shutdown);
    shell_register_command("calc",     "Simple calculator",            "calc <expr>",        cmd_calc);
    shell_register_command("neofetch", "Display system info (fancy)",  "neofetch",           cmd_neofetch);
    shell_register_command("color",    "Change terminal color",        "color <0-15>",       cmd_color);
    shell_register_command("whoami",   "Display current user",         "whoami",             cmd_whoami);
    shell_register_command("hostname", "Display hostname",             "hostname",           cmd_hostname);
    shell_register_command("version",  "Display OS version",           "version",            cmd_version);
}

/* ---- Command implementations ---- */

void cmd_help(int argc, char* argv[]) {
    (void)argv;
    if (argc > 1) {
        /* Show help for specific command - search through registered commands */
        /* For now, just list all */
    }
    
    vga_put_colored("\n", C_CYAN);
    vga_put_colored("  ╔══════════════════════════════════════════════════╗\n", C_CYAN);
    vga_put_colored("  ║        MelhorzynSystem - Command Reference      ║\n", C_LCYAN);
    vga_put_colored("  ╚══════════════════════════════════════════════════╝\n", C_CYAN);
    vga_put_colored("\n", C_CYAN);
    
    /* We need access to the command list - use extern or pass it */
    /* For simplicity, list commands manually with descriptions */
    vga_put_colored("  NAVIGATION\n", C_YELLOW);
    vga_put_colored("    ls           ", C_LCYAN); vga_put_colored("List directory contents\n", C_GREY);
    vga_put_colored("    cd <path>    ", C_LCYAN); vga_put_colored("Change directory\n", C_GREY);
    vga_put_colored("    pwd          ", C_LCYAN); vga_put_colored("Print working directory\n", C_GREY);
    
    vga_put_colored("\n  FILE OPERATIONS\n", C_YELLOW);
    vga_put_colored("    touch <name> ", C_LCYAN); vga_put_colored("Create empty file\n", C_GREY);
    vga_put_colored("    mkdir <name> ", C_LCYAN); vga_put_colored("Create directory\n", C_GREY);
    vga_put_colored("    cat <file>   ", C_LCYAN); vga_put_colored("Display file contents\n", C_GREY);
    vga_put_colored("    write <f> <t>", C_LCYAN); vga_put_colored("Write text to file\n", C_GREY);
    vga_put_colored("    rm <file>    ", C_LCYAN); vga_put_colored("Remove file\n", C_GREY);
    vga_put_colored("    mv <old> <new>", C_LCYAN); vga_put_colored("Rename file\n", C_GREY);
    
    vga_put_colored("\n  SYSTEM\n", C_YELLOW);
    vga_put_colored("    sysinfo      ", C_LCYAN); vga_put_colored("System information\n", C_GREY);
    vga_put_colored("    meminfo      ", C_LCYAN); vga_put_colored("Memory information\n", C_GREY);
    vga_put_colored("    neofetch     ", C_LCYAN); vga_put_colored("Fancy system info\n", C_GREY);
    vga_put_colored("    uptime       ", C_LCYAN); vga_put_colored("System uptime\n", C_GREY);
    vga_put_colored("    whoami       ", C_LCYAN); vga_put_colored("Current user\n", C_GREY);
    vga_put_colored("    hostname     ", C_LCYAN); vga_put_colored("System hostname\n", C_GREY);
    vga_put_colored("    version      ", C_LCYAN); vga_put_colored("OS version\n", C_GREY);
    
    vga_put_colored("\n  UTILITIES\n", C_YELLOW);
    vga_put_colored("    echo <text>  ", C_LCYAN); vga_put_colored("Print text\n", C_GREY);
    vga_put_colored("    calc <expr>  ", C_LCYAN); vga_put_colored("Calculator\n", C_GREY);
    vga_put_colored("    color <0-15> ", C_LCYAN); vga_put_colored("Change text color\n", C_GREY);
    vga_put_colored("    clear        ", C_LCYAN); vga_put_colored("Clear screen\n", C_GREY);
    vga_put_colored("    reboot       ", C_LCYAN); vga_put_colored("Reboot system\n", C_GREY);
    vga_put_colored("    shutdown     ", C_LCYAN); vga_put_colored("Shutdown system\n", C_GREY);
    
    vga_puts("\n");
}

void cmd_clear(int argc, char* argv[]) {
    (void)argc; (void)argv;
    vga_clear();
}

void cmd_echo(int argc, char* argv[]) {
    for (int i = 1; i < argc; i++) {
        vga_puts(argv[i]);
        if (i < argc - 1) vga_putchar(' ');
    }
    vga_putchar('\n');
}

void cmd_ls(int argc, char* argv[]) {
    const char* path = (argc > 1) ? argv[1] : fs_get_cwd();
    fs_node_t* dir = fs_resolve_path(path);
    if (dir == NULL) {
        vga_put_colored("ls: directory not found: ", C_RED);
        vga_put_colored(path, C_RED);
        vga_puts("\n");
        return;
    }
    fs_list_directory(dir);
}

void cmd_cd(int argc, char* argv[]) {
    if (argc < 2) {
        fs_set_cwd("/home/user");
        return;
    }
    if (fs_change_dir(argv[1]) != 0) {
        vga_put_colored("cd: no such directory: ", C_RED);
        vga_put_colored(argv[1], C_RED);
        vga_puts("\n");
    }
}

void cmd_pwd(int argc, char* argv[]) {
    (void)argc; (void)argv;
    vga_put_colored(fs_get_cwd(), C_LCYAN);
    vga_puts("\n");
}

void cmd_mkdir(int argc, char* argv[]) {
    if (argc < 2) {
        vga_put_colored("Usage: mkdir <name>\n", C_YELLOW);
        return;
    }
    fs_node_t* result = fs_create_directory(fs_get_cwd(), argv[1]);
    if (result == NULL) {
        vga_put_colored("mkdir: failed to create directory\n", C_RED);
    } else {
        vga_put_colored("Directory created: ", C_GREEN);
        vga_put_colored(argv[1], C_LCYAN);
        vga_puts("\n");
    }
}

void cmd_touch(int argc, char* argv[]) {
    if (argc < 2) {
        vga_put_colored("Usage: touch <name>\n", C_YELLOW);
        return;
    }
    fs_node_t* result = fs_create_file(fs_get_cwd(), argv[1]);
    if (result == NULL) {
        vga_put_colored("touch: failed to create file\n", C_RED);
    } else {
        vga_put_colored("File created: ", C_GREEN);
        vga_put_colored(argv[1], C_LCYAN);
        vga_puts("\n");
    }
}

void cmd_cat(int argc, char* argv[]) {
    if (argc < 2) {
        vga_put_colored("Usage: cat <file>\n", C_YELLOW);
        return;
    }
    
    /* Try current directory first, then absolute path */
    fs_node_t* dir = fs_resolve_path(fs_get_cwd());
    fs_node_t* file = fs_find_child(dir, argv[1]);
    
    if (file == NULL) {
        file = fs_resolve_path(argv[1]);
    }
    
    if (file == NULL || file->type != FS_FILE) {
        vga_put_colored("cat: file not found: ", C_RED);
        vga_put_colored(argv[1], C_RED);
        vga_puts("\n");
        return;
    }
    
    if (file->size == 0) {
        vga_put_colored("(empty file)\n", C_GREY);
        return;
    }
    
    uint8_t* buffer = (uint8_t*)kmalloc(file->size + 1);
    if (buffer == NULL) {
        vga_put_colored("cat: out of memory\n", C_RED);
        return;
    }
    
    int read = fs_read(file, buffer, file->size, 0);
    buffer[read] = '\0';
    vga_puts((const char*)buffer);
    if (buffer[read - 1] != '\n') vga_puts("\n");
    
    kfree(buffer);
}

void cmd_rm(int argc, char* argv[]) {
    if (argc < 2) {
        vga_put_colored("Usage: rm <file>\n", C_YELLOW);
        return;
    }
    
    fs_node_t* dir = fs_resolve_path(fs_get_cwd());
    fs_node_t* file = fs_find_child(dir, argv[1]);
    
    if (file == NULL) {
        vga_put_colored("rm: file not found: ", C_RED);
        vga_put_colored(argv[1], C_RED);
        vga_puts("\n");
        return;
    }
    
    if (fs_delete(file) != 0) {
        vga_put_colored("rm: failed to remove (directory not empty?)\n", C_RED);
    } else {
        vga_put_colored("Removed: ", C_GREEN);
        vga_put_colored(argv[1], C_LCYAN);
        vga_puts("\n");
    }
}

void cmd_mv(int argc, char* argv[]) {
    if (argc < 3) {
        vga_put_colored("Usage: mv <old_name> <new_name>\n", C_YELLOW);
        return;
    }
    
    fs_node_t* dir = fs_resolve_path(fs_get_cwd());
    fs_node_t* file = fs_find_child(dir, argv[1]);
    
    if (file == NULL) {
        vga_put_colored("mv: file not found: ", C_RED);
        vga_put_colored(argv[1], C_RED);
        vga_puts("\n");
        return;
    }
    
    fs_rename(file, argv[2]);
    vga_put_colored("Renamed: ", C_GREEN);
    vga_put_colored(argv[1], C_LCYAN);
    vga_put_colored(" -> ", C_GREY);
    vga_put_colored(argv[2], C_LCYAN);
    vga_puts("\n");
}

void cmd_write(int argc, char* argv[]) {
    if (argc < 3) {
        vga_put_colored("Usage: write <file> <text...>\n", C_YELLOW);
        return;
    }
    
    fs_node_t* dir = fs_resolve_path(fs_get_cwd());
    fs_node_t* file = fs_find_child(dir, argv[1]);
    
    if (file == NULL) {
        file = fs_create_file(fs_get_cwd(), argv[1]);
        if (file == NULL) {
            vga_put_colored("write: failed to create file\n", C_RED);
            return;
        }
    }
    
    /* Concatenate all args after filename */
    char content[1024];
    content[0] = '\0';
    for (int i = 2; i < argc; i++) {
        strcat(content, argv[i]);
        if (i < argc - 1) strcat(content, " ");
    }
    strcat(content, "\n");
    
    fs_write(file, (const uint8_t*)content, strlen(content), file->size);
    
    vga_put_colored("Written to: ", C_GREEN);
    vga_put_colored(argv[1], C_LCYAN);
    vga_puts("\n");
}

void cmd_sysinfo(int argc, char* argv[]) {
    (void)argc; (void)argv;
    char buf[32];
    
    vga_put_colored("\n  System Information\n", C_LCYAN);
    vga_put_colored("  ─────────────────────────────\n", C_GREY);
    
    vga_put_colored("  OS:           ", C_CYAN);
    vga_put_colored(OS_NAME " v" OS_VERSION "\n", C_WHITE);
    
    vga_put_colored("  Codename:     ", C_CYAN);
    vga_put_colored(OS_CODENAME "\n", C_WHITE);
    
    vga_put_colored("  Architecture: ", C_CYAN);
    vga_put_colored("x86 (i386)\n", C_WHITE);
    
    vga_put_colored("  Kernel:       ", C_CYAN);
    vga_put_colored("Monolithic\n", C_WHITE);
    
    vga_put_colored("  Memory:       ", C_CYAN);
    utoa(memory_total() / 1024, buf, 10);
    vga_put_colored(buf, C_WHITE);
    vga_put_colored(" KB total, ", C_WHITE);
    utoa(memory_used() / 1024, buf, 10);
    vga_put_colored(buf, C_WHITE);
    vga_put_colored(" KB used\n", C_WHITE);
    
    vga_put_colored("  Uptime:       ", C_CYAN);
    utoa(timer_get_seconds(), buf, 10);
    vga_put_colored(buf, C_WHITE);
    vga_put_colored(" seconds\n\n", C_WHITE);
}

void cmd_meminfo(int argc, char* argv[]) {
    (void)argc; (void)argv;
    memory_dump();
}

void cmd_uptime(int argc, char* argv[]) {
    (void)argc; (void)argv;
    char buf[32];
    uint32_t seconds = timer_get_seconds();
    uint32_t minutes = seconds / 60;
    uint32_t hours = minutes / 60;
    
    vga_put_colored("Uptime: ", C_CYAN);
    
    if (hours > 0) {
        utoa(hours, buf, 10);
        vga_put_colored(buf, C_WHITE);
        vga_put_colored("h ", C_GREY);
    }
    
    utoa(minutes % 60, buf, 10);
    vga_put_colored(buf, C_WHITE);
    vga_put_colored("m ", C_GREY);
    
    utoa(seconds % 60, buf, 10);
    vga_put_colored(buf, C_WHITE);
    vga_put_colored("s\n", C_GREY);
}

void cmd_reboot(int argc, char* argv[]) {
    (void)argc; (void)argv;
    vga_put_colored("\nRebooting MelhorzynSystem...\n", C_YELLOW);
    
    /* Triple fault to reboot */
    uint8_t good = 0x02;
    while (good & 0x02)
        good = inb(0x64);
    outb(0x64, 0xFE);
    
    /* If that doesn't work, halt */
    cli();
    hlt();
}

void cmd_shutdown(int argc, char* argv[]) {
    (void)argc; (void)argv;
    
    vga_clear();
    uint8_t shutdown_color = vga_entry_color(VGA_COLOR_CYAN, VGA_COLOR_BLACK);
    
    vga_puts_at("", shutdown_color, 0, 8);
    vga_put_colored("\n\n\n\n\n\n\n\n", shutdown_color);
    vga_put_colored("         ╔═══════════════════════════════════════════╗\n", shutdown_color);
    vga_put_colored("         ║                                           ║\n", shutdown_color);
    vga_put_colored("         ║   MelhorzynSystem is shutting down...     ║\n", shutdown_color);
    vga_put_colored("         ║                                           ║\n", shutdown_color);
    vga_put_colored("         ║   It is now safe to turn off your         ║\n", shutdown_color);
    vga_put_colored("         ║   computer.                               ║\n", shutdown_color);
    vga_put_colored("         ║                                           ║\n", shutdown_color);
    vga_put_colored("         ╚═══════════════════════════════════════════╝\n", shutdown_color);
    
    /* ACPI shutdown (works in QEMU) */
    outw(0x604, 0x2000);
    
    /* If ACPI doesn't work, halt */
    cli();
    for(;;) hlt();
}

void cmd_calc(int argc, char* argv[]) {
    if (argc < 4) {
        vga_put_colored("Usage: calc <num1> <op> <num2>\n", C_YELLOW);
        vga_put_colored("  Operators: + - * / %\n", C_GREY);
        vga_put_colored("  Example: calc 10 + 5\n", C_GREY);
        return;
    }
    
    int a = atoi(argv[1]);
    char op = argv[2][0];
    int b = atoi(argv[3]);
    int result = 0;
    bool valid = true;
    
    switch (op) {
        case '+': result = a + b; break;
        case '-': result = a - b; break;
        case '*': result = a * b; break;
        case '/':
            if (b == 0) {
                vga_put_colored("Error: Division by zero\n", C_RED);
                return;
            }
            result = a / b;
            break;
        case '%':
            if (b == 0) {
                vga_put_colored("Error: Division by zero\n", C_RED);
                return;
            }
            result = a % b;
            break;
        default:
            valid = false;
            break;
    }
    
    if (valid) {
        char buf[32];
        vga_put_colored("= ", C_CYAN);
        itoa(result, buf, 10);
        vga_put_colored(buf, C_WHITE);
        vga_puts("\n");
    } else {
        vga_put_colored("Unknown operator: ", C_RED);
        vga_putchar(op);
        vga_puts("\n");
    }
}

void cmd_neofetch(int argc, char* argv[]) {
    (void)argc; (void)argv;
    char buf[32];
    
    vga_puts("\n");
    vga_put_colored("        ███╗   ███╗ ███████╗\n", C_LCYAN);
    vga_put_colored("        ████╗ ████║ ██╔════╝\n", C_LCYAN);
    vga_put_colored("        ██╔████╔██║ ███████╗", C_LCYAN);
    vga_put_colored("  user", C_GREEN);
    vga_put_colored("@", C_GREY);
    vga_put_colored("melhorzynsystem\n", C_GREEN);
    vga_put_colored("        ██║╚██╔╝██║ ╚════██║", C_LCYAN);
    vga_put_colored("  ─────────────────────\n", C_GREY);
    vga_put_colored("        ██║ ╚═╝ ██║ ███████║", C_LCYAN);
    vga_put_colored("  OS:     ", C_CYAN); vga_put_colored(OS_NAME " " OS_VERSION "\n", C_WHITE);
    vga_put_colored("        ╚═╝     ╚═╝ ╚══════╝", C_LCYAN);
    vga_put_colored("  Kernel: ", C_CYAN); vga_put_colored("Monolithic x86\n", C_WHITE);
    
    vga_put_colored("                              ", C_LCYAN);
    vga_put_colored("  Shell:  ", C_CYAN); vga_put_colored("MelhorzynShell\n", C_WHITE);
    
    vga_put_colored("   ", C_LCYAN);
    vga_put_colored(" MelhorzynSystem ", vga_entry_color(VGA_COLOR_BLACK, VGA_COLOR_CYAN));
    vga_put_colored("            ", C_LCYAN);
    vga_put_colored("  Uptime: ", C_CYAN);
    utoa(timer_get_seconds(), buf, 10);
    vga_put_colored(buf, C_WHITE);
    vga_put_colored("s\n", C_WHITE);
    
    vga_put_colored("                              ", C_LCYAN);
    vga_put_colored("  Memory: ", C_CYAN);
    utoa(memory_used() / 1024, buf, 10);
    vga_put_colored(buf, C_WHITE);
    vga_put_colored(" / ", C_GREY);
    utoa(memory_total() / 1024, buf, 10);
    vga_put_colored(buf, C_WHITE);
    vga_put_colored(" KB\n", C_WHITE);
    
    vga_put_colored("                              ", C_LCYAN);
    vga_put_colored("  Theme:  ", C_CYAN); vga_put_colored("Futuristic Cyan\n", C_WHITE);
    
    /* Color palette */
    vga_puts("\n                               ");
    for (int i = 0; i < 8; i++) {
        vga_put_colored("███", vga_entry_color(i, VGA_COLOR_BLACK));
    }
    vga_puts("\n                               ");
    for (int i = 8; i < 16; i++) {
        vga_put_colored("███", vga_entry_color(i, VGA_COLOR_BLACK));
    }
    vga_puts("\n\n");
}

void cmd_color(int argc, char* argv[]) {
    if (argc < 2) {
        vga_put_colored("Usage: color <0-15>\n", C_YELLOW);
        vga_put_colored("Colors: ", C_GREY);
        for (int i = 0; i < 16; i++) {
            char buf[4];
            itoa(i, buf, 10);
            vga_put_colored(buf, vga_entry_color(i, VGA_COLOR_BLACK));
            vga_putchar(' ');
        }
        vga_puts("\n");
        return;
    }
    
    int color = atoi(argv[1]);
    if (color < 0 || color > 15) {
        vga_put_colored("Invalid color (0-15)\n", C_RED);
        return;
    }
    
    vga_set_color(vga_entry_color(color, VGA_COLOR_BLACK));
    vga_put_colored("Color changed.\n", vga_entry_color(color, VGA_COLOR_BLACK));
}

void cmd_whoami(int argc, char* argv[]) {
    (void)argc; (void)argv;
    vga_put_colored("user\n", C_GREEN);
}

void cmd_hostname(int argc, char* argv[]) {
    (void)argc; (void)argv;
    vga_put_colored("melhorzynsystem\n", C_LCYAN);
}

void cmd_version(int argc, char* argv[]) {
    (void)argc; (void)argv;
    vga_put_colored(OS_NAME, C_LCYAN);
    vga_put_colored(" version ", C_GREY);
    vga_put_colored(OS_VERSION, C_WHITE);
    vga_put_colored(" (", C_GREY);
    vga_put_colored(OS_CODENAME, C_CYAN);
    vga_put_colored(")\n", C_GREY);
}
