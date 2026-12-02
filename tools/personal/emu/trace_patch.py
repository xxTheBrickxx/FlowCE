#!/usr/bin/env python3
"""Patch a CEmu v2.0 checkout for crash tracing (idempotent): a ring of the last 4096 instruction addresses
(with their ADL mode and SP), dumped to stderr by cemu_trace_dump() on an NMI, a crash reset, a jump to
address 0 (the reset vector: how a bad call ends in "RAM Cleared") and on request (cemu_headless `trace`).
usage: trace_patch.py <CEmu dir>"""
import sys
root = sys.argv[1].rstrip('/')
p = root + '/core/cpu.c'
s = open(p).read()
MARK = '/* flowce-personal: trace ring */'
if MARK in s:
    print('already patched'); sys.exit(0)
ring = MARK + r'''
#include <stdio.h>
#include <stdlib.h>
#define CEMU_TRACE_N (1u << 22) /* (the last 4M instructions: an error screen takes many) */
static uint32_t cemu_trace_pc[CEMU_TRACE_N], cemu_trace_sp[CEMU_TRACE_N];
static unsigned cemu_trace_pos, cemu_trace_zero;
static unsigned cemu_trace_k(void) { /* (how many to dump: CEMU_TRACE_DUMP, default 256) */
    const char *e = getenv("CEMU_TRACE_DUMP"); unsigned k = e ? (unsigned)atoi(e) : 256;
    return k > CEMU_TRACE_N ? CEMU_TRACE_N : k;
}
void cemu_trace_dump(const char *why) {
    fprintf(stderr, "[TRACE] %s: PC=%06x SP=%06x ADL=%d; the last %d instructions (oldest first, pc/sp):\n", why,
            (unsigned)cpu.registers.PC, (unsigned)cpu.registers.stack[1].hl, (int)cpu.ADL, cemu_trace_k());
    for (unsigned i = cemu_trace_pos - cemu_trace_k(); i != cemu_trace_pos; ++i)
        fprintf(stderr, "[TRACE] %06x %06x\n", (unsigned)cemu_trace_pc[i % CEMU_TRACE_N], (unsigned)cemu_trace_sp[i % CEMU_TRACE_N]);
    fflush(stderr);
}
static inline void cemu_trace_note(uint32_t pc) {
    if (pc == 0 && cemu_trace_pos && cemu_trace_pc[(cemu_trace_pos - 1) % CEMU_TRACE_N] != 0 && cemu_trace_zero < 8) {
        ++cemu_trace_zero; cemu_trace_dump("execution reached address 0 (the reset vector)");
    }
    cemu_trace_pc[cemu_trace_pos % CEMU_TRACE_N] = pc;
    cemu_trace_sp[cemu_trace_pos % CEMU_TRACE_N] = cpu.registers.stack[1].hl;
    ++cemu_trace_pos;
}
'''
anchor = 'void cpu_execute(void) {'
assert s.count(anchor) == 1
s = s.replace(anchor, ring + anchor)
fetch = '            /* fetch opcode */\n            context.opcode = cpu_fetch_byte();'
assert s.count(fetch) == 1
s = s.replace(fetch, '            /* fetch opcode */\n            if (!cpu.PREFIX) cemu_trace_note(r->PC);\n            context.opcode = cpu_fetch_byte();')
nmi = 'void cpu_nmi(void) {\n    cpu.NMI = 1;'
assert s.count(nmi) == 1
s = s.replace(nmi, 'void cpu_nmi(void) {\n    cemu_trace_dump("NMI");\n    cpu.NMI = 1;')
crash = 'void cpu_crash(const char *msg) {\n    cpu_set_signal(CPU_SIGNAL_RESET);'
assert s.count(crash) == 1
s = s.replace(crash, 'void cpu_crash(const char *msg) {\n    cemu_trace_dump(msg);\n    cpu_set_signal(CPU_SIGNAL_RESET);')
open(p, 'w').write(s)
print('patched', p)
