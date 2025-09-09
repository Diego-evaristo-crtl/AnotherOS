#include "tty.h"

void kmain(void)
{
	tty_init();
	tty_strwrite("Hello, World!");
	return;
}
