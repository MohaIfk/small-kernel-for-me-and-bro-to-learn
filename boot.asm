; file: boot.asm
bits 32                 ; We are in 32-bit Protected Mode
section .multiboot      ; The Multiboot header must be at the very start
    dd 0x1BADB002       ; Magic number for bootloader
    dd 0x00             ; Flags
    dd - (0x1BADB002 + 0x00) ; Checksum

section .text
global start
extern keyboard_handler_main ; Defined in kernel.cpp
extern kernel_main      ; We will define this in C++

start:
    ; 1. Set up the stack
    ; The stack grows downwards (from high memory to low memory)
    mov esp, stack_top

    ; 2. Call the C++ Kernel
    call kernel_main

    ; 3. Safety Loop
    ; If the kernel returns, we hang the CPU so it doesn't crash
    cli
    hlt
    jmp $

global gdt_flush
gdt_flush:
    mov eax, [esp+4]  ; Get the pointer to the GDT passed as a parameter
    lgdt [eax]        ; Load the new GDT pointer

    mov ax, 0x10      ; 0x10 is the offset in the GDT to our DATA segment
    mov ds, ax        ; Load all data segment selectors
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    
    ; Far jump to reload CS (Code Segment) to 0x08
    jmp 0x08:.flush
.flush:
    ret

global load_idt
load_idt:
    mov eax, [esp+4]  ; Get the pointer passed from C++
    lidt [eax]        ; Load the Interrupt Descriptor Table
    ret

global keyboard_handler_int

keyboard_handler_int:
    pusha                    ; Save all registers (EAX, EBX, etc.) to stack
    call keyboard_handler_main ; Call the C++ function
    popa                     ; Restore all registers
    iretd                    ; "Interrupt Return" - Go back to what we were doing

section .bss
align 16
stack_bottom:
    resb 16384          ; Reserve 16 KB for the stack
stack_top: