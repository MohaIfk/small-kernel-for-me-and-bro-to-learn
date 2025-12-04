#!/bin/bash
# file: build.sh

# Stop on error
set -e

echo "1. Assembling boot.asm..."
nasm -f elf32 boot.asm -o boot.o

echo "2. Compiling kernel.cpp..."
# -m32: Compile for 32-bit x86
# -ffreestanding: No standard library
# -fno-rtti -fno-exceptions: Disable complex C++ features we don't support yet
g++ -O3 -m32 -ffreestanding -fno-rtti -fno-exceptions -c kernel.cpp -o kernel.o
g++ -O3 -m32 -ffreestanding -fno-rtti -fno-exceptions -c gdt.cpp -o gdt.o
g++ -O3 -m32 -ffreestanding -fno-rtti -fno-exceptions -c idt.cpp -o idt.o

echo "3. Linking..."
# -T linker.ld: Use our custom memory map
ld -m elf_i386 -T linker.ld -o kernel.bin boot.o kernel.o gdt.o idt.o

echo "4. Running QEMU..."
# -kernel: Tells QEMU to load our binary directly (easier than disk images)
qemu-system-x86_64 -kernel kernel.bin
