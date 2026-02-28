/**
 * MelhorzynSystem - TypeScript Build Script
 * Automates the build process for the OS kernel
 */

import { execSync } from 'child_process';
import * as fs from 'fs';
import * as path from 'path';

// ANSI Colors
const colors = {
    reset: '\x1b[0m',
    cyan: '\x1b[36m',
    green: '\x1b[32m',
    red: '\x1b[31m',
    yellow: '\x1b[33m',
    dim: '\x1b[2m',
    bold: '\x1b[1m',
};

function log(message: string, color: string = colors.cyan): void {
    console.log(`${color}${message}${colors.reset}`);
}

function logStep(step: string, detail: string): void {
    console.log(`  ${colors.cyan}[${step}]${colors.reset} ${detail}`);
}

function logSuccess(message: string): void {
    console.log(`  ${colors.green}✓${colors.reset} ${message}`);
}

function logError(message: string): void {
    console.error(`  ${colors.red}✗${colors.reset} ${message}`);
}

// Configuration
interface BuildConfig {
    cc: string;
    as: string;
    ld: string;
    cflags: string[];
    asflags: string[];
    ldflags: string[];
    srcDir: string;
    buildDir: string;
    outputBin: string;
}

function detectToolchain(): BuildConfig {
    let cc = 'i686-elf-gcc';
    let ld = 'i686-elf-gcc';
    let extraFlags: string[] = [];

    try {
        execSync('which i686-elf-gcc 2>/dev/null || where i686-elf-gcc 2>nul', { stdio: 'pipe' });
        logSuccess('Cross-compiler found: i686-elf-gcc');
    } catch {
        log('  Cross-compiler not found, using system gcc with -m32', colors.yellow);
        cc = 'gcc';
        ld = 'gcc';
        extraFlags = ['-m32'];
    }

    return {
        cc,
        as: 'nasm',
        ld,
        cflags: [
            '-std=gnu99', '-ffreestanding', '-O2', '-Wall', '-Wextra',
            '-fno-exceptions', '-fno-stack-protector', '-fno-builtin',
            '-nostdlib', '-nostdinc', '-Iinclude', '-Isrc',
            ...extraFlags,
        ],
        asflags: ['-f', 'elf32'],
        ldflags: ['-T', 'linker.ld', '-ffreestanding', '-O2', '-nostdlib', '-lgcc', ...extraFlags],
        srcDir: 'src',
        buildDir: 'build',
        outputBin: 'build/melhorzynsystem.bin',
    };
}

function ensureDir(dir: string): void {
    if (!fs.existsSync(dir)) {
        fs.mkdirSync(dir, { recursive: true });
    }
}

function findFiles(dir: string, ext: string): string[] {
    const results: string[] = [];
    
    if (!fs.existsSync(dir)) return results;
    
    const entries = fs.readdirSync(dir, { withFileTypes: true });
    for (const entry of entries) {
        const fullPath = path.join(dir, entry.name);
        if (entry.isDirectory()) {
            results.push(...findFiles(fullPath, ext));
        } else if (entry.name.endsWith(ext)) {
            results.push(fullPath);
        }
    }
    
    return results;
}

function build(): void {
    const startTime = Date.now();
    
    log('\n  ╔═══════════════════════════════════════════════╗');
    log('  ║     MelhorzynSystem Build System v1.0         ║');
    log('  ╚═══════════════════════════════════════════════╝\n');
    
    const config = detectToolchain();
    
    // Create build directories
    const buildDirs = ['build/boot', 'build/kernel', 'build/fs', 'build/shell'];
    buildDirs.forEach(dir => ensureDir(dir));
    logStep('DIRS', 'Build directories created');
    
    // Find source files
    const asmFiles = findFiles(config.srcDir, '.asm');
    const cFiles = findFiles(config.srcDir, '.c');
    
    logStep('SCAN', `Found ${asmFiles.length} ASM files, ${cFiles.length} C files`);
    
    const objectFiles: string[] = [];
    
    // Compile Assembly files
    for (const asmFile of asmFiles) {
        const objFile = asmFile
            .replace(config.srcDir, config.buildDir)
            .replace('.asm', '.o');
        ensureDir(path.dirname(objFile));
        
        const cmd = `${config.as} ${config.asflags.join(' ')} -o ${objFile} ${asmFile}`;
        logStep('ASM', asmFile);
        
        try {
            execSync(cmd, { stdio: 'pipe' });
            objectFiles.push(objFile);
        } catch (error: any) {
            logError(`Failed to assemble ${asmFile}`);
            logError(error.stderr?.toString() || error.message);
            process.exit(1);
        }
    }
    
    // Compile C files
    for (const cFile of cFiles) {
        const objFile = cFile
            .replace(config.srcDir, config.buildDir)
            .replace('.c', '.o');
        ensureDir(path.dirname(objFile));
        
        const cmd = `${config.cc} ${config.cflags.join(' ')} -c -o ${objFile} ${cFile}`;
        logStep('CC', cFile);
        
        try {
            execSync(cmd, { stdio: 'pipe' });
            objectFiles.push(objFile);
        } catch (error: any) {
            logError(`Failed to compile ${cFile}`);
            logError(error.stderr?.toString() || error.message);
            process.exit(1);
        }
    }
    
    // Link
    logStep('LINK', config.outputBin);
    const linkCmd = `${config.ld} ${config.ldflags.join(' ')} -o ${config.outputBin} ${objectFiles.join(' ')}`;
    
    try {
        execSync(linkCmd, { stdio: 'pipe' });
    } catch (error: any) {
        logError('Linking failed');
        logError(error.stderr?.toString() || error.message);
        process.exit(1);
    }
    
    // Stats
    const elapsed = Date.now() - startTime;
    const binSize = fs.statSync(config.outputBin).size;
    
    log(`\n  ${colors.green}╔═══════════════════════════════════════════════╗${colors.reset}`);
    log(`  ${colors.green}║  Build successful!                            ║${colors.reset}`);
    log(`  ${colors.green}║  Binary: ${config.outputBin.padEnd(37)}║${colors.reset}`);
    log(`  ${colors.green}║  Size:   ${(binSize / 1024).toFixed(1)} KB${' '.repeat(33 - (binSize / 1024).toFixed(1).length)}║${colors.reset}`);
    log(`  ${colors.green}║  Time:   ${elapsed}ms${' '.repeat(35 - elapsed.toString().length)}║${colors.reset}`);
    log(`  ${colors.green}╚═══════════════════════════════════════════════╝${colors.reset}\n`);
}

// Run
build();
