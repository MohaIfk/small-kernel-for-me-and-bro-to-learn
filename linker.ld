/* file: linker.ld */
ENTRY(start)

SECTIONS
{
    /* Start at 1MB */
    . = 1M;

    .text :
    {
        /* Keep the Multiboot header first! */
        *(.multiboot)
        *(.text)
    }

    .rodata :
    {
        *(.rodata)
    }

    .data :
    {
        *(.data)
    }

    .bss :
    {
        *(.bss)
    }
}