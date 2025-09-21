.globl __load_gdt
/*
 * void __load_gdt(struct gdt_entry *entry)
 *	Loads GDT, enters in protected mode, and reloads all segment registers.
 *	The Code segment descriptor is expected to be at offset 0x08 of the GDT.
 *	Interrupts are disabled during this function and not turned back on after
 */
.type __load_gdt, @function
__load_gdt:
	cli /* Cannot load GDT with interrupts on */

	/* Loading GDT */
	movl 4(%esp), %eax
	lgdt (%eax)

	/* Setting protected mode bit in register CR0 */
	movl %cr0, %eax
	or $0x01, %al
	movl %eax, %cr0

	/* %cs Can only be loaded with far-jump instructions */
	ljmp $0x08, $.reload_cs
.reload_cs:

	/* Reloading data segments */
	movw $0x10, %ax
	movw %ax, %ss
	movw %ax, %ds
	movw %ax, %es
	movw %ax, %fs
	movw %ax, %gs
	ret
