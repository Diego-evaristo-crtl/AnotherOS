#include "kdef.h"
#include "tty.h"
#include "serial.h"

void kmain(void)
{
	const char str[] = "Hello, World!\n";

	tty_init();
	if (serial_init(SP_COM1, 3) == -1) {
		typrintf("Serial port 0x%x failed\n", SP_COM1);
		return;
	}

	sp_strwrite(SP_COM1, str);
	sp_write(SP_COM1, str, sizeof(str));
}
