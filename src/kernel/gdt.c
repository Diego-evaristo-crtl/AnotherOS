#include <stdint.h>

#define GDT_SIZE	3

struct gdt {
	uint8_t limit_b0;
	uint8_t limit_b1;
	uint8_t base_b0;
	uint8_t base_b1;
	uint8_t base_b2;
	uint8_t access;
	uint8_t limit_flags;
	uint8_t base_b3;

} __attribute__((packed));

struct gdt_entry {
	uint16_t limit; /* sizeof(gdt) - 1 */
	struct gdt *entry;
} __attribute__((packed));

extern void __load_gdt(struct gdt_entry *entry) __attribute__((nothrow, cdecl));
void gdt_init(void) __attribute__((nothrow));

static struct gdt __GDT[GDT_SIZE] = {
	[0] = {0},
	[1] = { /* Kernel code segment */
		.limit_b0	= 0xff,
		.limit_b1	= 0xff,
		.base_b0	= 0x00,
		.base_b1	= 0x00,
		.base_b2	= 0x00,
		.access		= 0x9b,
		.limit_flags	= 0xcf,
		.base_b3	= 0x00,
	},

	[2] = { /* Kernel data segment */
		.limit_b0	= 0xff,
		.limit_b1	= 0xff,
		.base_b0	= 0x00,
		.base_b1	= 0x00,
		.base_b2	= 0x00,
		.access		= 0x93,
		.limit_flags	= 0xcf,
		.base_b3	= 0x00,
	}

	/* TODO?: Add user segments */
};

static struct gdt_entry __GDT_entry = {.limit = sizeof(__GDT) - 1, .entry = __GDT};


void gdt_init(void)
{
	__load_gdt(&__GDT_entry);
}
