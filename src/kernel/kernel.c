/* ============================================================================
 * MelhorzynSystem - Kernel Main
 * Entry point after bootloader hands off control
 * ============================================================================ */

#include "vga.h"
#include "idt.h"
#include "keyboard.h"
#include "timer.h"
#include "memory.h"
#include "string.h"
#include "io.h"
#include "../fs/vfs.h"
#include "../shell/shell.h"

/* External GDT loader */
extern void gdt_load(void);

/* Boot splash screen */
static void show_splash(void) {
    uint8_t logo_color   = vga_entry_color(VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK);
    uint8_t accent_color = vga_entry_color(VGA_COLOR_CYAN, VGA_COLOR_BLACK);
    uint8_t dim_color    = vga_entry_color(VGA_COLOR_DARK_GREY, VGA_COLOR_BLACK);
    uint8_t white_color  = vga_entry_color(VGA_COLOR_WHITE, VGA_COLOR_BLACK);
    
    vga_clear();
    vga_puts("\n\n");
    
    vga_put_colored("     ╔══════════════════════════════════════════════════════════╗\n", accent_color);
    vga_put_colored("     ║                                                          ║\n", accent_color);
    vga_put_colored("     ║", accent_color);
    vga_put_colored("   ███╗   ███╗███████╗██╗     ██╗  ██╗ ██████╗ ██████╗   ", logo_color);
    vga_put_colored("║\n", accent_color);
    vga_put_colored("     ║", accent_color);
    vga_put_colored("   ████╗ ████║██╔════╝██║     ██║  ██║██╔═══██╗██╔══██╗  ", logo_color);
    vga_put_colored("║\n", accent_color);
    vga_put_colored("     ║", accent_color);
    vga_put_colored("   ██╔████╔██║█████╗  ██║     ███████║██║   ██║██████╔╝  ", logo_color);
    vga_put_colored("║\n", accent_color);
    vga_put_colored("     ║", accent_color);
    vga_put_colored("   ██║╚██╔╝██║██╔══╝  ██║     ██╔══██║██║   ██║██╔══██╗  ", logo_color);
    vga_put_colored("║\n", accent_color);
    vga_put_colored("     ║", accent_color);
    vga_put_colored("   ██║ ╚═╝ ██║███████╗███████╗██║  ██║╚██████╔╝██║  ██║  ", logo_color);
    vga_put_colored("║\n", accent_color);
    vga_put_colored("     ║", accent_color);
    vga_put_colored("   ╚═╝     ╚═╝╚══════╝╚══════╝╚═╝  ╚═╝ ╚═════╝ ╚═╝  ╚═╝  ", logo_color);
    vga_put_colored("║\n", accent_color);
    vga_put_colored("     ║                                                          ║\n", accent_color);
    vga_put_colored("     ║", accent_color);
    vga_put_colored("          ███████╗██╗   ██╗███████╗████████╗███████╗███╗   ███╗  ", logo_color);
    /* Skip system text since line too long - simplify */
    vga_put_colored("\n", accent_color);
    vga_put_colored("     ║                                                          ║\n", accent_color);
    vga_put_colored("     ║", accent_color);
    vga_put_colored("              MelhorzynSystem v", white_color);
    vga_put_colored(OS_VERSION, logo_color);
    vga_put_colored(" - ", dim_color);
    vga_put_colored(OS_CODENAME, accent_color);
    vga_put_colored("                    ║\n", accent_color);
    vga_put_colored("     ║", accent_color);
    vga_put_colored("           A Futuristic Operating System", dim_color);
    vga_put_colored("                   ║\n", accent_color);
    vga_put_colored("     ║                                                          ║\n", accent_color);
    vga_put_colored("     ╚══════════════════════════════════════════════════════════╝\n", accent_color);
    
    vga_puts("\n");
}

/* System initialization status messages */
static void init_status(const char* component, bool success) {
    uint8_t ok_color   = vga_entry_color(VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK);
    uint8_t fail_color = vga_entry_color(VGA_COLOR_LIGHT_RED, VGA_COLOR_BLACK);
    uint8_t name_color = vga_entry_color(VGA_COLOR_CYAN, VGA_COLOR_BLACK);
    uint8_t dim_color  = vga_entry_color(VGA_COLOR_DARK_GREY, VGA_COLOR_BLACK);
    
    vga_put_colored("  [", dim_color);
    if (success) {
        vga_put_colored(" OK ", ok_color);
    } else {
        vga_put_colored("FAIL", fail_color);
    }
    vga_put_colored("] ", dim_color);
    vga_put_colored(component, name_color);
    vga_puts("\n");
}

/* ---- Kernel Entry Point ---- */

void kernel_main(uint32_t magic, uint32_t mb_info_addr) {
    (void)mb_info_addr; /* Will use later for memory map */
    
    /* Initialize VGA first (we need output) */
    vga_init();
    
    /* Verify multiboot */
    if (magic != MULTIBOOT_BOOTLOADER_MAGIC) {
        uint8_t err = vga_entry_color(VGA_COLOR_WHITE, VGA_COLOR_RED);
        vga_put_colored("ERROR: Not booted by Multiboot compliant bootloader!", err);
        cli();
        for(;;) hlt();
    }
    
    /* Show splash screen */
    show_splash();
    
    vga_put_colored("  Initializing MelhorzynSystem...\n\n", 
                  vga_entry_color(VGA_COLOR_DARK_GREY, VGA_COLOR_BLACK));
    
    /* Initialize GDT */
    gdt_load();
    init_status("Global Descriptor Table (GDT)", true);
    
    /* Initialize IDT + PIC */
    idt_init();
    init_status("Interrupt Descriptor Table (IDT)", true);
    
    /* Initialize Timer (100 Hz) */
    timer_init(100);
    init_status("Programmable Interval Timer (100 Hz)", true);
    
    /* Initialize Memory Manager */
    memory_init();
    init_status("Memory Manager (16 MB heap)", true);
    
    /* Initialize Keyboard */
    keyboard_init();
    init_status("PS/2 Keyboard Driver", true);
    
    /* Initialize File System */
    fs_init();
    init_status("Virtual File System (RAMFS)", true);
    
    /* Initialize Shell */
    shell_init();
    init_status("MelhorzynShell", true);
    
    /* Boot complete */
    vga_puts("\n");
    vga_put_colored("  ════════════════════════════════════════════════════\n",
                  vga_entry_color(VGA_COLOR_CYAN, VGA_COLOR_BLACK));
    vga_put_colored("  System ready. Type ", 
                  vga_entry_color(VGA_COLOR_DARK_GREY, VGA_COLOR_BLACK));
    vga_put_colored("help", 
                  vga_entry_color(VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK));
    vga_put_colored(" for available commands.\n",
                  vga_entry_color(VGA_COLOR_DARK_GREY, VGA_COLOR_BLACK));
    vga_put_colored("  ════════════════════════════════════════════════════\n\n",
                  vga_entry_color(VGA_COLOR_CYAN, VGA_COLOR_BLACK));
    
    /* Start shell */
    shell_run();
    
    /* Should never reach here */
    cli();
    for(;;) hlt();
}
