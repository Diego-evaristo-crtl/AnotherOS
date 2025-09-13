#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>
#include "tty.h"
#include "math.h"
#include "kdef.h"

/* Scrolls one line in the console */
static void tty_scroll(void) __attribute__((nothrow));

/* Prints unsigned and signed integers to the console */
static size_t tty_printlu(unsigned long u) __attribute__((nothrow));
static size_t tty_printli(long i) __attribute__((nothrow));

/* Prints the first 4 bits of a number `x` as a hexadecimal to the console */
static inline void tty_print4x(uint8_t x) __attribute__((nothrow));

/* Prints the first `n` bits of a number `x` as a hexadecimal to the console */
static size_t tty_printnx(unsigned long x, uint8_t n) __attribute__((nothrow));


static uint8_t tty_x;
static uint8_t tty_y;
static uint8_t _tty_color; /* Cannot use `tty_color` because of naming issues */
static tty_entry_t *const tty_buff = VGA_MEM;

/* Initializing the color and cordinates of the console */
void tty_init(void)
{
	tty_x = 0;
	tty_y = 0;
	_tty_color = tty_color(VGA_WHITE, VGA_BLACK);
}

/* Encapsulating the _tty_color variable */
void tty_set_color(uint8_t c)
{
	_tty_color = c;
}

static void tty_scroll(void)
{
	size_t x;
	size_t y;

	/* Line(y) = Line(y + 1) for every y that is not the last line */
	for (y = 0; y < TTY_MAXY - 1; ++y)
		for (x = 0; x < TTY_MAXX; ++x)
			tty_buff[y * TTY_MAXX + x] = tty_buff[(y + 1) *
							TTY_MAXX + x];

	/* Clearing the last line */
	for (y = TTY_MAXY - 1, x = 0; x < TTY_MAXX; ++x)
		tty_buff[y * TTY_MAXX + x] = tty_entry(' ', _tty_color);
	--tty_y;
}

void tty_putchar(char ch)
{

	/* Handling special characters */
	switch (ch) {
		case '\n': /* Skips a line and scrolls if needed */
			tty_x = 0;
			if (++tty_y >= TTY_MAXY)
				tty_scroll();
			break;
		case '\t': /* Skips 8 characters, handling scrolling when needed */
			if (tty_x + 8 >= TTY_MAXX && ++tty_y >= TTY_MAXY)
				tty_scroll();
			if (tty_x + 8 >= TTY_MAXX)
				tty_x = 8 - (TTY_MAXX - tty_x);
			else
				tty_x += 8;
			break;
		default: /* Writes `ch` and deals with scrolling */
			tty_buff[tty_y * TTY_MAXX + tty_x] = tty_entry(ch,
								_tty_color);
			if (++tty_x >= TTY_MAXX) {
				tty_x = 0;
				if (++tty_y >= TTY_MAXY)
					tty_scroll();
			}
	}
}

/* Writes `n` characters from `s` to the console */
size_t tty_write(const char *s, size_t n /* s[n] */)
{
	size_t i;
	for (i = 0; i < n; ++i)
		tty_putchar(s[i]);
	return i;
}

/* Writes all characters in `s` untill a NUL character is found */
size_t tty_strwrite(const char *s)
{
	size_t i;
	for (i = 0; s[i]; ++i)
		tty_putchar(s[i]);
	return i;
}

ssize_t typrintf(const char *restrict fmt, ...)
{
	size_t i;
	size_t n;
	va_list args;

	va_start(args, fmt);

	for (i = 0, n = 0; fmt[i]; ++i) {
		if (fmt[i] != '%') {
			tty_putchar(fmt[i]);
			continue;
		}

		++i; /* Skipping '%' */
		if (fmt[i] == '%') {
			tty_putchar(fmt[i]);
			++n;
		} else if (fmt[i] == 'u' && fmt[i + 1] == 'h') {
		/* uint8_t */
			n += tty_printlu((uint8_t)va_arg(args, uint32_t));
			++i;
		/* uint16_t */
		} else if (fmt[i] == 'u') {
			n += tty_printlu((uint16_t)va_arg(args, unsigned));
		/* uint32_t */
		} else if (fmt[i] == 'l' && fmt[i + 1] == 'u') {
			n += tty_printlu(va_arg(args, uint32_t));
			++i;
		/* int8_t */
		} else if (fmt[i] == 'i' && fmt[i + 1] == 'h') {
			n += tty_printli((int8_t)va_arg(args, int));
			++i;
		/* int16_t */
		} else if (fmt[i] == 'i' || fmt[i] == 'd') {
			n += tty_printli((int16_t)va_arg(args, int));
		/* int32_t */
		} else if (fmt[i] == 'l' && fmt[i + 1] == 'i') {
			n += tty_printli(va_arg(args, int32_t));
			++i;
		/* Hexadecimal uint8_t */
		} else if (fmt[i] == 'x' && fmt[i + 1] == 'h') {
			n += tty_printnx((uint8_t)va_arg(args, unsigned int),
					sizeof(uint8_t));
			++i;
		/* Hexadecimal uint16_t */
		} else if (fmt[i] == 'x') {
			n += tty_printnx((uint16_t)va_arg(args, unsigned int),
						sizeof(uint16_t));
		/* Hexadecimal uint32_t */
		} else if (fmt[i] == 'l' && fmt[i + 1] == 'x') {
			n += tty_printnx(va_arg(args, uint32_t), sizeof(uint32_t));
			++i;
		/* const char *s (string) */
		} else if (fmt[i] == 's') {
			n += tty_strwrite(va_arg(args, const char *));
		/* char */
		} else if (fmt[i] == 'c') {
			tty_putchar((char)va_arg(args, int));
			++n;
		}
	}

	va_end(args);
	return (ssize_t)n;
}

static size_t tty_printlu(unsigned long u)
{
	uint8_t maxpo;
	unsigned long po;

	/* maxpo = (uint8_t)log10(u) */
	for (maxpo = 0, po = u; po > 0; po /= 10, ++maxpo)
		;
	--maxpo;

	for (po = (unsigned long)pow(10, maxpo); po > 0; po /= 10)
		tty_putchar((char)(((u / po) % 10)) + '0');
	return maxpo + 1;
}

static size_t tty_printli(long i)
{
	size_t s = 0;

	if (i < 0) {
		tty_putchar('-');
		i = abs(i); /* Safe sign conversion */
		++s;
	}

	return tty_printlu((unsigned long)i) + s;
}

static inline void tty_print4x(uint8_t x)
{
	if (x <= 9)
		tty_putchar((char)x + '0');
	else if (x <= 15)
		tty_putchar((char)(x - 10) + 'a');
}

static size_t tty_printnx(unsigned long x, uint8_t n)
{
	size_t s = 0;

	if (n >= 4) {
		tty_print4x((uint8_t)((x & 0xf0000000) >> 28)); ++s;
		tty_print4x((uint8_t)((x & 0x0f000000) >> 24)); ++s;
		tty_print4x((uint8_t)((x & 0x00f00000) >> 20)); ++s;
		tty_print4x((uint8_t)((x & 0x000f0000) >> 16)); ++s;
	}

	if (n >= 2) {
		tty_print4x((uint8_t)((x & 0x0000f000) >> 12)); ++s;
		tty_print4x((uint8_t)((x & 0x00000f00) >> 8)); ++s;
	}

	if (n >= 1) {
		tty_print4x((uint8_t)((x & 0x000000f0) >> 4)); ++s;
		tty_print4x((uint8_t)((x & 0x0000000f) >> 0)); ++s;
	}

	return s;
}
