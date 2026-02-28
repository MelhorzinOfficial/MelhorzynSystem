/**
 * MelhorzynSystem - Debug Script
 * Launches QEMU with GDB debugging support
 */

import { spawn } from 'child_process';
import * as fs from 'fs';

const KERNEL_BIN = 'build/melhorzynsystem.bin';

const colors = {
    reset: '\x1b[0m',
    cyan: '\x1b[36m',
    green: '\x1b[32m',
    yellow: '\x1b[33m',
    red: '\x1b[31m',
};

function debug(): void {
    console.log(`\n${colors.cyan}  ╔═══════════════════════════════════════════╗`);
    console.log(`  ║  MelhorzynSystem - Debug Mode              ║`);
    console.log(`  ╚═══════════════════════════════════════════╝${colors.reset}\n`);

    if (!fs.existsSync(KERNEL_BIN)) {
        console.log(`${colors.red}  Kernel binary not found. Run 'make' first.${colors.reset}`);
        process.exit(1);
    }

    console.log(`${colors.green}  Starting QEMU with GDB server on port 1234...${colors.reset}`);
    console.log(`${colors.yellow}  Connect with: gdb -ex 'target remote :1234' ${KERNEL_BIN}${colors.reset}\n`);

    // Generate .gdbinit
    const gdbinit = `
target remote :1234
symbol-file ${KERNEL_BIN}
set disassembly-flavor intel
layout src
break kernel_main
continue
`;
    fs.writeFileSync('.gdbinit', gdbinit);
    console.log(`${colors.cyan}  Created .gdbinit (run 'gdb' in project root)${colors.reset}\n`);

    const qemu = spawn('qemu-system-i386', [
        '-kernel', KERNEL_BIN,
        '-m', '64M',
        '-vga', 'std',
        '-serial', 'stdio',
        '-no-reboot',
        '-no-shutdown',
        '-s', '-S',  // GDB server, pause at start
    ], {
        stdio: 'inherit',
    });

    qemu.on('error', (err) => {
        console.log(`${colors.red}  Error: ${err.message}${colors.reset}`);
        process.exit(1);
    });
}

debug();
