/* file: gdt.cpp */
#include "kernel.h"

// Represents one entry in the GDT table
struct GDTEntry {
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t base_middle;
    uint8_t access;
    uint8_t granularity;
    uint8_t base_high;
} __attribute__((packed));

// Represents the pointer we give to the CPU
struct GDTPtr {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

// We need 3 entries: NULL, CODE, DATA
GDTEntry gdt[3];
GDTPtr gp;

// Helper to set values (it's just bit shifting)
void gdt_set_gate(int num, uint32_t base, uint32_t limit, uint8_t access, uint8_t gran) {
    gdt[num].base_low = (base & 0xFFFF);
    gdt[num].base_middle = (base >> 16) & 0xFF;
    gdt[num].base_high = (base >> 24) & 0xFF;

    gdt[num].limit_low = (limit & 0xFFFF);
    gdt[num].granularity = (limit >> 16) & 0x0F;
    gdt[num].granularity |= gran & 0xF0;
    gdt[num].access = access;
}

// Function defined in Assembly (we will add this to boot.asm)
extern "C" void gdt_flush(uint32_t);

void init_gdt() {
    gp.limit = (sizeof(GDTEntry) * 3) - 1;
    gp.base = (uint32_t)&gdt;

    // 1. Null Segment (Required)
    gdt_set_gate(0, 0, 0, 0, 0);

    // 2. Code Segment (Base=0, Limit=4GB, Access=0x9A, Gran=0xCF)
    gdt_set_gate(1, 0, 0xFFFFFFFF, 0x9A, 0xCF);

    // 3. Data Segment (Base=0, Limit=4GB, Access=0x92, Gran=0xCF)
    gdt_set_gate(2, 0, 0xFFFFFFFF, 0x92, 0xCF);

    // Load it!
    gdt_flush((uint32_t)&gp);
}