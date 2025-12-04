/* file: kernel.h */
#ifndef KERNEL_H
#define KERNEL_H

// Common Types
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned int size_t;

// Function declarations
void init_gdt();
void init_idt();

// Write a byte to a port (e.g., sending a command to the keyboard)
static inline void outb(uint16_t port, uint8_t val) {
    asm volatile ( "outb %0, %1" : : "a"(val), "Nd"(port) );
}

// Read a byte from a port (e.g., reading a key press)
static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    asm volatile ( "inb %1, %0"
                   : "=a"(ret)
                   : "Nd"(port) );
    return ret;
}

#endif
