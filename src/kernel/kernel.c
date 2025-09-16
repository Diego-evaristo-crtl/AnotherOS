#include "kdef.h"
#include "tty.h"
#include "serial.h"

void gdt_init(void) __attribute__((nothrow));

void kmain(void)
{
	gdt_init();
	tty_init();
	if (serial_init(SP_COM1, 10) == -1) {
		typrintf("Serial port 0x%x failed\n", SP_COM1);
		typrintf("SPERR: %i | 0x%xh", SPERR(SP_COM1),
			inb(SP_COM1 + SP_LINE_STATUS));
		return;
	}
}
