#include "tty.h"
#include "serial.h"

void kmain(void)
{
	size_t i;
	const char str[] = "Hello, World!\n";

	tty_init();
	if (serial_init(SP_COM1, 3) == -1) {
		typrintf("Serial port 0x%x failed\n", SP_COM1);
		return;
	}

	for (i = 0; i < sizeof(str); ++i)
		outb(SP_COM1 + SP_WRITE, (uint8_t)str[i]);
}
