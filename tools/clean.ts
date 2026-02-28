/**
 * MelhorzynSystem - Clean Script
 * Removes all build artifacts
 */

import * as fs from 'fs';
import * as path from 'path';

const colors = {
    reset: '\x1b[0m',
    cyan: '\x1b[36m',
    green: '\x1b[32m',
    red: '\x1b[31m',
};

function removeDir(dir: string): void {
    if (fs.existsSync(dir)) {
        fs.rmSync(dir, { recursive: true, force: true });
        console.log(`  ${colors.green}✓${colors.reset} Removed ${dir}/`);
    }
}

function clean(): void {
    console.log(`\n${colors.cyan}  Cleaning MelhorzynSystem build artifacts...${colors.reset}\n`);
    
    removeDir('build');
    removeDir('iso');
    removeDir('dist');
    
    console.log(`\n${colors.green}  Clean complete.${colors.reset}\n`);
}

clean();
