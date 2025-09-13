#include "kdef.h"
#include "tty.h"
#include "serial.h"

void kmain(void)
{
	ssize_t i;

	tty_init();
	if (serial_init(SP_COM1, 10) == -1) { /* COM1 baud rate 10 */
		typrintf("Serial port 0x%x failed\n", SP_COM1);
		typrintf("SPERR: %i | 0x%xh", SPERR(SP_COM1),
			inb(SP_COM1 + SP_LINE_STATUS));
		return;
	}

	i = typrintf("%x%%\n", 0xaf09);
	spprintf(SP_COM1, "%li\n", i);
}
