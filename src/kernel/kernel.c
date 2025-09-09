#include "tty.h"

void kmain(void)
{
	size_t i;

	tty_init();
	tty_strwrite("Line 1\n");
	tty_strwrite("Line 2\n");
	tty_strwrite("\tLine 3\n");

	for (i = 2; i < TTY_MAXY; ++i)
		tty_strwrite("\n");

	return;
}
