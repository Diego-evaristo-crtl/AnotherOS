#include <stdint.h>
#include "serial.h"

void outb(uint16_t port, uint8_t data)
{
	asm volatile(	"movw %0, %%dx\n\t"
			"movb %1, %%al\n\t"
			"outb %%al, %%dx"
			: /* No output */
			: "r" (port), "r" (data)
			: "al", "dx");
}

uint8_t inb(uint16_t port)
{
	uint8_t data;

	asm volatile(	"movw %1, %%dx\n\t"
			"inb %%dx, %%al\n\t"
			"movb %%al, %0"
			: "=r" (data)
			: "r" (port)
			: "al", "dx");

	return data;
}
