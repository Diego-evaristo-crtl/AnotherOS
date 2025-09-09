/* Entry point for the bootloader */
ENTRY (_start)

/* Sections of the linked object files */
SECTIONS
{
	/* Begin at 2Mb */
	. = 2M;

	.text BLOCK(4K) : ALIGN(4K)
	{
		/* Multiboot header should come first */
		*(.multiboot)
		*(.text)
	}

	.rodata BLOCK(4K) : ALIGN(4K)
	{
		*(.rodata)
	}

	.data BLOCK(4K) : ALIGN (4K)
	{
		*(.data)
	}

	.bss BLOCK(4K) : ALIGN (4K)
	{
		*(COMMON)
		*(.bss)
	}

	/* The compiler may put more things here */
}
