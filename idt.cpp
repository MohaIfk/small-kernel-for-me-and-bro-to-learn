/* file: idt.cpp */
#include "kernel.h"

// IDT Entry Structure
struct IDTEntry {
    uint16_t base_lo;  // Lower 16 bits of the address to jump to
    uint16_t sel;      // Kernel segment selector (0x08)
    uint8_t  always0;  // Must be zero
    uint8_t  flags;    // Attributes (0x8E = Interrupt Gate)
    uint16_t base_hi;  // Upper 16 bits of the address
} __attribute__((packed));

struct IDTPtr {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

IDTEntry idt[256]; // The CPU supports 256 different interrupts
IDTPtr idtp;

// This function is defined in boot.asm
extern "C" void load_idt(uint32_t);
extern "C" void keyboard_handler_int();

void idt_set_gate(uint8_t num, uint32_t base, uint16_t sel, uint8_t flags) {
    idt[num].base_lo = base & 0xFFFF;
    idt[num].base_hi = (base >> 16) & 0xFFFF;
    idt[num].sel     = sel;
    idt[num].always0 = 0;
    idt[num].flags   = flags;
}

void remap_pic() {
    // 1. Start initialization (ICW1)
    outb(0x20, 0x11);
    outb(0xA0, 0x11);

    // 2. Set Memory Offsets (ICW2)
    // Master PIC starts at 32 (0x20)
    outb(0x21, 0x20);
    // Slave PIC starts at 40 (0x28)
    outb(0xA1, 0x28);

    // 3. Cascade setup (ICW3)
    outb(0x21, 0x04);
    outb(0xA1, 0x02);

    // 4. Environment info (ICW4)
    outb(0x21, 0x01);
    outb(0xA1, 0x01);

    // 5. Mask Interrupts (Turn them OFF)
    outb(0x21, 0xFD);
    outb(0xA1, 0xFF);
}

void init_idt() {
    idtp.limit = (sizeof(IDTEntry) * 256) - 1;
    idtp.base  = (uint32_t)&idt;

    // Remap the PIC so IRQs don't conflict with CPU Exceptions
    remap_pic();

    // Register the Keyboard Handler
    // The Keyboard is IRQ 1. Since we remapped PIC to start at 32...
    // Keyboard = 32 + 1 = 33 (0x21)
    idt_set_gate(33, (uint32_t)keyboard_handler_int, 0x08, 0x8E);

    // Tell the CPU to use this table
    load_idt((uint32_t)&idtp);
}