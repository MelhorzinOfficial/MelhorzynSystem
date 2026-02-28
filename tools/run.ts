/**
 * MelhorzynSystem - QEMU Runner
 * Launches the OS in QEMU emulator
 */

import { execSync, spawn } from 'child_process';
import * as fs from 'fs';

const KERNEL_BIN = 'build/melhorzynsystem.bin';

const colors = {
    reset: '\x1b[0m',
    cyan: '\x1b[36m',
    green: '\x1b[32m',
    red: '\x1b[31m',
    yellow: '\x1b[33m',
};

function log(msg: string, color: string = colors.cyan): void {
    console.log(`${color}${msg}${colors.reset}`);
}

function run(): void {
    log('\n  ╔═══════════════════════════════════════════╗');
    log('  ║  MelhorzynSystem - QEMU Launcher          ║');
    log('  ╚═══════════════════════════════════════════╝\n');

    // Check if kernel binary exists
    if (!fs.existsSync(KERNEL_BIN)) {
        log('  Kernel binary not found. Building first...', colors.yellow);
        try {
            execSync('make all', { stdio: 'inherit' });
        } catch {
            log('  Build failed!', colors.red);
            process.exit(1);
        }
    }

    log('  Starting QEMU...', colors.green);
    log(`  Kernel: ${KERNEL_BIN}`, colors.cyan);
    log('  Memory: 64 MB', colors.cyan);
    log('  Press Ctrl+C to stop\n', colors.yellow);

    // Launch QEMU
    const qemu = spawn('qemu-system-i386', [
        '-kernel', KERNEL_BIN,
        '-m', '64M',
        '-vga', 'std',
        '-serial', 'stdio',
        '-no-reboot',
        '-no-shutdown',
    ], {
        stdio: 'inherit',
    });

    qemu.on('error', (err) => {
        if ((err as any).code === 'ENOENT') {
            log('\n  QEMU not found! Install it:', colors.red);
            log('    Windows: choco install qemu', colors.yellow);
            log('    Ubuntu:  sudo apt install qemu-system-x86', colors.yellow);
            log('    macOS:   brew install qemu', colors.yellow);
        } else {
            log(`\n  Error: ${err.message}`, colors.red);
        }
        process.exit(1);
    });

    qemu.on('exit', (code) => {
        log(`\n  QEMU exited with code ${code}`, code === 0 ? colors.green : colors.yellow);
    });
}

run();
