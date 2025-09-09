#include <stddef.h>
#include <stdint.h>
#include "tty.h"

static void tty_scroll(void) __attribute__((nothrow));


static uint8_t tty_x;
static uint8_t tty_y;
static uint8_t _tty_color; /* Cannot use `tty_color` because of naming issues */
static tty_entry_t *const tty_buff = VGA_MEM;

void tty_init(void)
{
	tty_x = 0;
	tty_y = 0;
	_tty_color = tty_color(VGA_WHITE, VGA_BLACK);
}

void tty_set_color(uint8_t c)
{
	_tty_color = c;
}

static void tty_scroll(void)
{
	size_t x;
	size_t y;

	for (y = 0; y < TTY_MAXY - 1; ++y)
		for (x = 0; x < TTY_MAXX; ++x)
			tty_buff[y * TTY_MAXX + x] = tty_buff[(y + 1) * TTY_MAXX + x];

	for (y = TTY_MAXY - 1, x = 0; x < TTY_MAXX; ++x)
		tty_buff[y * TTY_MAXX + x] = tty_entry(' ', _tty_color);
	--tty_y;
}

void tty_putchar(char ch)
{

	switch (ch) {
		case '\n':
			tty_x = 0;
			if (++tty_y >= TTY_MAXY)
				tty_scroll();
			break;
		case '\t':
			if (tty_x + 8 >= TTY_MAXX && ++tty_y >= TTY_MAXY)
				tty_scroll();
			if (tty_x + 8 >= TTY_MAXX)
				tty_x = 8 - (TTY_MAXX - tty_x);
			else
				tty_x += 8;
			break;
		default:
			tty_buff[tty_y * TTY_MAXX + tty_x] = tty_entry(ch,
								_tty_color);
			if (++tty_x >= TTY_MAXX) {
				tty_x = 0;
				if (++tty_y >= TTY_MAXY)
					tty_scroll();
			}
	}
}

size_t tty_write(const char *s, size_t n /* s[n] */)
{
	size_t i;
	for (i = 0; i < n; ++i)
		tty_putchar(s[i]);
	return i;
}

size_t tty_strwrite(const char *s)
{
	size_t i;
	for (i = 0; s[i]; ++i)
		tty_putchar(s[i]);
	return i;
}
