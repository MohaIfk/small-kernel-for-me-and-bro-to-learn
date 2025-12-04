#include "kernel.h"

// 2. Hardware Text Mode Constants
static uint16_t* VGA_MEMORY = (uint16_t*)0xB8000;
static const int VGA_WIDTH = 80;
static const int VGA_HEIGHT = 25;

// 3. Helper to make a colored character
uint16_t vga_entry(unsigned char uc, uint8_t color) {
    return (uint16_t)uc | (uint16_t)color << 8;
}

// 4. Calculate string length
size_t strlen(const char* str) {
    size_t len = 0;
    while (str[len])
        len++;
    return len;
}

// 5. The Main Kernel Class
class VGAConsole {
    size_t row;
    size_t column;
    uint8_t color;

public:
    VGAConsole() {}

    void init() {
      row = 0;
      column = 0;
      color = 0x0F; // White text on Black background

      clear();
    }

    void clear() {
        for (size_t y = 0; y < VGA_HEIGHT; y++) {
            for (size_t x = 0; x < VGA_WIDTH; x++) {
                const size_t index = y * VGA_WIDTH + x;
                VGA_MEMORY[index] = vga_entry(' ', color);
            }
        }
    }

    void write(const char* data) {
        for (size_t i = 0; i < strlen(data); i++) {
            // Handle newlines
            if (data[i] == '\n') {
                column = 0;
                row++;
                if (row == VGA_HEIGHT) {
                    clear();
                    column = 0;
                    row = 0;
                }
                continue;
            }

            // Write character
            const size_t index = row * VGA_WIDTH + column;
            VGA_MEMORY[index] = vga_entry(data[i], color);
            
            column++;
            if (column == VGA_WIDTH) {
                column = 0;
                row++;
                if (row == VGA_HEIGHT) {
                    clear();
                    column = 0;
                    row = 0;
                }
            }
        }
    }
};

VGAConsole console;

extern "C" void keyboard_handler_main() {
    uint8_t status = inb(0x64); // Check status register

    // If the lowest bit is set, there is data to read
    if (status & 0x01) {
        uint8_t keycode = inb(0x60); // READ THE KEY!

        // Keycodes are numbers (e.g., 'A' is 0x1E).
        // For now, let's just print that we got something.
        console.write("Key Pressed!\n");
    }

    // Send "End of Interrupt" (EOI) to Master PIC (Port 0x20)
    // If we don't do this, the PIC will never send another interrupt!
    outb(0x20, 0x20);
}

// 6. The Kernel Entry Point
extern "C" void kernel_main() {
    console.init();
    console.write("Welcome to Aura OS!\n");
    
    console.write("Initializing System...\n");
    init_gdt();
    init_idt();
    
    // CRITICAL: Enable Interrupts!
    // The 'sti' instruction tells the CPU "Okay, you can listen now."
    asm volatile("sti"); 
    
    console.write("Waiting for keyboard input...\n");
    
    // Infinite loop so the kernel doesn't exit
    while(1) {
        asm volatile("hlt"); // Sleep until interrupt (saves CPU power)
    }
}