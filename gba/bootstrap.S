// own section, so the linker script can put it first in the ROM
// - "ax" = allocated in memory (a) and executable (x)
.section .bootstrap, "ax"
.global _bootstrap

//---
// Code area
//---

// Bootstrap code, aggressively request a RED screen
// @notes
// - do not try this code on real hardware unless you want to destroy your
//  batteries life...
// - this code is located right after the CARTRIDGE header
// - no interruption handler setup...So, aggressively mask all possible
//  interrupt to avoid hardware crash
// - the stack is set up at the start, so C code (main()) can be called
_bootstrap:
    // arguments of main(u32 sp, u32 lr) go in r0 and r1
    mov r0, r13
    mov r1, r14

    // stack setup
    ldr r13, =hw_wram_stack_addr
    ldr r13, [r13]

    // call the C main() function
    bl main

    // Waiting loop of death
death_loop:
    b death_loop
    nop

//---
// Data area
//---

.balign 4
hw_wram_stack_addr:
    .long 0x03007F00
