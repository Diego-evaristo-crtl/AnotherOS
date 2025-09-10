#include "tty.h"

void kmain(void)
{
	tty_init();

	typrintf("%i\n", -10);
	typrintf("%s\n", "Hello, World!");
	typrintf("0x%lx\n", 0xabcdef01lu);
	typrintf("%u\n", 10);

	return;
}
