#include "kdef.h"
#include "tty.h"
#include "serial.h"

void kmain(void)
{
	const char str[] = "Hello, World!\n";

	tty_init();
	if (serial_init(SP_COM1, 10) == -1) { /* COM1 baud rate 10 */
		typrintf("Serial port 0x%x failed\n", SP_COM1);
		typrintf("SPERR: %i | 0x%xh", SPERR(SP_COM1),
			inb(SP_COM1 + SP_LINE_STATUS));
		return;
	}

	sp_strwrite(SP_COM1, str);
	sp_write(SP_COM1, str, sizeof(str));
}
