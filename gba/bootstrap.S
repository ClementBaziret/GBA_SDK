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
    // stack setup
    ldr r13, =hw_wram_stack_addr
    ldr r13, [r13]

    // screen configuration
    // @note
    // - select the video mode 3 which is configure a basic VRAM
    // - enable the screen display background 2 (as requested with mode 3)
    // @out
    // - r3 -> new display register configuration
    // - r4 -> old display register configuration
    ldr r0, =hw_lcd_dispcnt_addr
    ldr r0, [r0]
    ldr r2, =dispcnt_config
    ldr r2, [r2]
    strh r2, [r0]

    // VRAM color fill
    // @note
    // - very, very, very slow VRAM update
    // - color the whole VRAM in RED
    // - screen size (w=240,h=160)
    ldr r0, =hw_vram_addr
    ldr r0, [r0]
    mov r2, #31
    mov r1, #(240*160)
color_loop:
    strh r2, [r0]
    sub r1, #1
    add r0, #2
    cmp r1, #0
    bne color_loop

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
hw_vram_addr:
    .long 0x06000000
hw_lcd_dispcnt_addr:
    .long 0x04000000
dispcnt_config:
    .word 0x0403
hw_wram_stack_addr:
    .long 0x03007F00
