/**
 * MelhorzynSystem - ISO Creator
 * Creates a bootable ISO image using GRUB
 */

import { execSync } from 'child_process';
import * as fs from 'fs';

const KERNEL_BIN = 'build/melhorzynsystem.bin';
const ISO_DIR = 'iso';
const ISO_FILE = 'build/melhorzynsystem.iso';

const colors = {
    reset: '\x1b[0m',
    cyan: '\x1b[36m',
    green: '\x1b[32m',
    yellow: '\x1b[33m',
    red: '\x1b[31m',
};

function createISO(): void {
    console.log(`\n${colors.cyan}  ╔═══════════════════════════════════════════╗`);
    console.log(`  ║  MelhorzynSystem - ISO Creator              ║`);
    console.log(`  ╚═══════════════════════════════════════════╝${colors.reset}\n`);

    if (!fs.existsSync(KERNEL_BIN)) {
        console.log(`${colors.yellow}  Building kernel first...${colors.reset}`);
        try {
            execSync('make all', { stdio: 'inherit' });
        } catch {
            console.log(`${colors.red}  Build failed!${colors.reset}`);
            process.exit(1);
        }
    }

    // Create ISO directory structure
    const grubDir = `${ISO_DIR}/boot/grub`;
    fs.mkdirSync(grubDir, { recursive: true });
    
    // Copy kernel binary
    fs.copyFileSync(KERNEL_BIN, `${ISO_DIR}/boot/melhorzynsystem.bin`);
    console.log(`${colors.green}  ✓${colors.reset} Copied kernel binary`);
    
    // Copy GRUB config
    fs.copyFileSync('grub.cfg', `${ISO_DIR}/boot/grub/grub.cfg`);
    console.log(`${colors.green}  ✓${colors.reset} Copied GRUB configuration`);

    // Create ISO
    try {
        execSync(`grub-mkrescue -o ${ISO_FILE} ${ISO_DIR}`, { stdio: 'pipe' });
        const isoSize = fs.statSync(ISO_FILE).size;
        console.log(`\n${colors.green}  ✓ ISO created: ${ISO_FILE} (${(isoSize / 1024 / 1024).toFixed(1)} MB)${colors.reset}`);
        console.log(`${colors.cyan}  Run with: qemu-system-i386 -cdrom ${ISO_FILE}${colors.reset}\n`);
    } catch (error: any) {
        console.log(`${colors.red}  grub-mkrescue not found.${colors.reset}`);
        console.log(`${colors.yellow}  Install GRUB tools or use 'make run' instead.${colors.reset}\n`);
    }
}

createISO();
