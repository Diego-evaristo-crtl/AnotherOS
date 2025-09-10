#ifndef ANOTHEROS_DRIVER_TTY_H
#define ANOTHEROS_DRIVER_TTY_H	1

#include <stdint.h>
#include <stddef.h>

#define VGA_MEM 	((uint16_t *)0xb8000)
#define TTY_MAXX	80
#define TTY_MAXY	25

/* All values fit in half a byte: [0x0, 0xf] */
enum tty_color {
	VGA_BLACK = 0,
	VGA_BLUE,
	VGA_GREEN,
	VGA_CYAN,
	VGA_RED,
	VGA_MAGENTA,
	VGA_BROWN,
	VGA_LIGHT_GREY,
	VGA_DARK_GREY,
	VGA_LIGHT_BLUE,
	VGA_LIGHT_GREEN,
	VGA_LIGHT_CYAN,
	VGA_LIGHT_RET,
	VGA_LIGHT_MAGENTA,
	VGA_LIGHT_BROWN,
	VGA_WHITE,
};

typedef uint16_t tty_entry_t;

/* Returns a console color composed of backgrounda and foreground */
static inline uint8_t tty_color(enum tty_color fg, enum tty_color bg)
	__attribute__((pure, always_inline, nothrow, unused));

/* Returns an entry for the console with character `ch` and color `color` */
static inline tty_entry_t tty_entry(char ch, uint8_t color) __attribute__((pure,
	always_inline, nothrow, unused));

/* Initializes the console */
void tty_init(void) __attribute__((nothrow, cold));

/* Sets the tty color */
void tty_set_color(uint8_t c) __attribute__((nothrow));

/* Puts a character on the console */
void tty_putchar(char ch) __attribute__((nothrow));

/* Writes `n` characters from `s` to the tty and returns how many were written */
size_t tty_write(const char *s, size_t n /* s[n] */) __attribute__((nothrow,
	access(read_only, 1, 2), nonnull_if_nonzero(1, 2)));

/* Writes NUL terminated string `s` to the console and returns it's size */
size_t tty_strwrite(const char *s) __attribute__((nothrow, access(read_only, 1),	nonnull));

/* Printf() version that works on the console */
size_t typrintf(const char *restrict fmt, ...) __attribute__((nonnull, nothrow,
	access(read_only, 1), format(__printf__, 1, 2)));


/* These functions not only can, they MUST be here, as they are inlined */
static inline uint8_t tty_color(enum tty_color fg, enum tty_color bg)
{
	return ((uint8_t)fg | (((uint8_t)bg) << 4u));
}

static inline tty_entry_t tty_entry(char ch, uint8_t color)
{
	return ((tty_entry_t)ch | (((tty_entry_t)color) << 8u));
}


#endif /* ANOTHEROS_DRIVER_TTY_H */
