#!/usr/bin/env node

/**
 * Run all WASM tests
 */

import { spawn } from 'child_process';
import path from 'path';
import { fileURLToPath } from 'url';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);

const tests = [
    'test_api.js',
    'test_dem.js',
    'test_csm.js'
];

console.log('\n╔════════════════════════════════════════════════════════════╗');
console.log('║         Miniset WebAssembly Test Suite                    ║');
console.log('╚════════════════════════════════════════════════════════════╝\n');

let totalPassed = 0;
let totalFailed = 0;

async function runTest(testFile) {
    return new Promise((resolve, reject) => {
        const testPath = path.join(__dirname, testFile);
        const proc = spawn('node', [testPath], {
            stdio: 'inherit',
            cwd: __dirname
        });

        proc.on('close', (code) => {
            if (code === 0) {
                resolve(true);
            } else {
                resolve(false);
            }
        });

        proc.on('error', (err) => {
            console.error(`Failed to start test ${testFile}:`, err);
            resolve(false);
        });
    });
}

async function runAllTests() {
    const results = [];

    for (const test of tests) {
        const success = await runTest(test);
        results.push({ test, success });

        if (success) {
            totalPassed++;
        } else {
            totalFailed++;
        }
    }

    console.log('\n╔════════════════════════════════════════════════════════════╗');
    console.log('║                   Final Results                            ║');
    console.log('╚════════════════════════════════════════════════════════════╝\n');

    results.forEach(({ test, success }) => {
        const status = success ? '✓' : '✗';
        const statusText = success ? 'PASSED' : 'FAILED';
        console.log(`  ${status} ${test.padEnd(30)} ${statusText}`);
    });

    console.log('\n' + '─'.repeat(62));
    console.log(`  Total: ${totalPassed} passed, ${totalFailed} failed`);
    console.log('═'.repeat(62) + '\n');

    return totalFailed === 0;
}

runAllTests().then(success => {
    process.exit(success ? 0 : 1);
}).catch(error => {
    console.error('Test suite failed:', error);
    process.exit(1);
});
