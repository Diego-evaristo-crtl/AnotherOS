/* Multiboot header values */
.set ALIGN,	1 << 0
.set MEMINFO,	1 << 1
.set FLAGS,	ALIGN | MEMINFO
.set MAGIC,	0x1BADB002
.set CHECKSUM,	-(MAGIC + FLAGS)

/* Definining multiboot header */
.section .multiboot
.align 4
.long MAGIC
.long FLAGS
.long CHECKSUM

/* Defining a 16 bit algigned 16Kb stack in the buffer section (.bss) */
.section .bss
.align 16
stack_bottom: /* Stack goes up when decreasing */
.skip 16384
stack_top:

/* Defining basic initialization */
.section .text
.globl _start
.type _start, @function
_start:
	leal stack_top, %esp

	/* TODO: have an _init and _fini in libk */

	/* Calling the kernel */
	call kmain

	/* Hanging forever */
hang:
	cli
	hlt
	jmp hang /* If hanging fails, try again */

/* Setting the size of the _start_ symbol */
.size _start, . - _start
