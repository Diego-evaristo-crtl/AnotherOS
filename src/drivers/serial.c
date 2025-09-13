#include <stdint.h>
#include <stdarg.h>
#include "kdef.h"
#include "math.h"
#include "serial.h"

/*
 * No error checking, must be done afterwards, prints `n` bytes from `x` as
 * a hexadecimal. Returns as soon as an error is found or if there is nothing
 * more to be printed, the return value is the number of character written
 */
static void spprint4x(uint16_t port, uint8_t x) __attribute__((nothrow));
static ssize_t spprintnx(uint16_t port, uint32_t x, uint8_t n)
	__attribute__((nothrow));

/*
 * Prints an integer `i`/`u` to a serial port `port`. The types used are of
 * maximum width to allow for wider-conversion and a single-use function for
 * each signess. Returns as soon as an error is found or if there is nothing
 * more to be written. The return value is the number of characters writtten
 */
static ssize_t spprintlu(uint16_t port, uint32_t u) __attribute__((nothrow));
static ssize_t spprintli(uint16_t port, int32_t i) __attribute__((nothrow));


/* Uses the OUTb x86 instruction with source `port` and dest `data` */
void outb(uint16_t port, uint8_t data)
{
	asm volatile(	"outb %b0, %w1"
			:
			: "a"(data), "Nd"(port)
			: "memory");
}

/* Uses the INb x86 instruction with source `port` and returns the output */
uint8_t inb(uint16_t port)
{
	uint8_t data;
	asm volatile(	"inb %w1, %b0"
			: "=a"(data)
			: "Nd"(port)
			: "memory");
	return data;
}



/*
 * Initializes a serial port `serial` with a baud rate `baud`, returns -1
 * if it detects an error on the port while testing on loopback, and 0 otherwise
 */
int serial_init(uint16_t port, uint16_t baud)
{
	size_t i;
	static const uint8_t test[] = {
		0xff, 0xee, 0xdd, 0xcc, 0xbb, 0xaa, 0x99, 0x88, 0x77, 0x66,
		0x55, 0x44, 0x33, 0x22, 0x11, 0x00, 0xf0, 0x0f, 0x17, 0x89,
		0x9a, 0x01, 0x10, 0xce, 0xba, 0xfa, 0x5f, 0x7c, 0x15, 0x43
	};

	while (!SP_CANWRITE(port))
		;

	/* TODO: decide on parity stuff for better error-checking */
	outb(port + SP_LINE_CONTROL, 1 << 7); /* DLAB on */
	outb(port + SP_DLAB_LEASTB, (uint8_t)(baud & 0x00ff));
	outb(port + SP_DLAB_MOSTB, (uint8_t)((baud & 0xff00) >> 8));
	outb(port + SP_LINE_CONTROL, 0x07); /* no DLAB data=8 stop=1 parity=odd*/
	outb(port + SP_FIFO_CONTROL, 0x0f); /* 1 bit FIFO, clear and enable */

	/* Testing: IRQS + RTS/DTR and loopback on */
	outb(port + SP_MODEM_CONTROL, 0x0b);
	outb(port + SP_MODEM_CONTROL, 0x1e);

	/* Testing if values sent are the same being returned */
	for (i = 0; i < ARRAY_SIZE(test); ++i) {
		outb(port + SP_WRITE, test[i]);
		while (!SP_CANREAD(port))
			;

		if (inb(port + SP_READ) != test[i] || SPERR(port))
			return -1;
	}

	/* Unsetting loopback and setting IRQS + OUT1 and OUT2 */
	outb(port + SP_MODEM_CONTROL, 0x0e);
	return 0;
}

ssize_t spprintf(uint16_t port, const char *restrict fmt, ...)
{
	size_t i;
	ssize_t n;
	ssize_t ret;
	va_list args;

	va_start(args, fmt);

	while (!SP_CANWRITE(port))
		;

	for (i = 0, n = 0; fmt[i]; ++i) {
		if (fmt[i] != '%') {
			outb(port + SP_WRITE, (uint8_t)fmt[i]);
			if (SPERR(port)) {
				va_end(args);
				return -1;
			}
			++n;
			continue;
		}

		++i;
		if (fmt[i] == '%') {
			outb(port + SP_WRITE, (uint8_t)fmt[i]);
			if (SPERR(port)) {
				va_end(args);
				return -1;
			}
			++n;
		} else if (fmt[i] == 'l' && fmt[i + 1] == 'u') {
			ret = spprintlu(port, va_arg(args, uint32_t));
			if (ret < 0 || SPERR(port)) {
				va_end(args);
				return ret;
			}
			n += ret;
			++i;
		} else if (fmt[i] == 'u' && fmt[i + 1] == 'h') {
			ret = spprintlu(port, (uint8_t)va_arg(args, unsigned));
			if (ret < 0 || SPERR(port)) {
				va_end(args);
				return ret;
			}
			n += ret;
			++i;
		} else if (fmt[i] == 'u') {
			ret = spprintlu(port, (uint16_t)va_arg(args, unsigned));
			if (ret < 0 || SPERR(port)) {
				va_end(args);
				return ret;
			}
			n += ret;
		} else if (fmt[i] == 'l' && fmt[i + 1] == 'i') {
			ret = spprintli(port, va_arg(args, int32_t));
			if (ret < 0 || SPERR(port)) {
				va_end(args);
				return ret;
			}
			n += ret;
			++i;
		} else if (fmt[i] == 'i' && fmt[i + 1] == 'h') {
			ret = spprintli(port, (int8_t)va_arg(args, int));
			if (ret < 0 || SPERR(port)) {
				va_end(args);
				return ret;
			}
			n += ret;
			++i;
		} else if (fmt[i] == 'i') {
			ret = spprintli(port, (int16_t)va_arg(args, int));
			if (ret < 0 || SPERR(port)) {
				va_end(args);
				return ret;
			}
			n += ret;
		} else if (fmt[i] == 'l' && fmt[i + 1] == 'x') {
			ret = spprintnx(port, va_arg(args, uint32_t),
					sizeof(uint32_t));
			if (ret < 0 || SPERR(port)) {
				va_end(args);
				return ret;
			}
			n += ret;
			++i;
		} else if (fmt[i] == 'x' && fmt[i + 1] == 'h') {
			ret = spprintnx(port, (uint8_t)va_arg(args, unsigned),
					sizeof(uint8_t));
			if (ret < 0 || SPERR(port)) {
				va_end(args);
				return ret;
			}
			n += ret;
			++i;
		} else if (fmt[i] == 'x') {
			ret = spprintnx(port, (uint16_t)va_arg(args, unsigned),
					sizeof(uint16_t));
			if (ret < 0 || SPERR(port)) {
				va_end(args);
				return ret;
			}
			n += ret;
		}  else if (fmt[i] == 's') {
			ret = sp_strwrite(port, va_arg(args, const char *));
			if (ret < 0 || SPERR(port)) {
				va_end(args);
				return ret;
			}
			n += ret;
		} else if (fmt[i] == 'c') {
			outb(port + SP_WRITE, (uint8_t)va_arg(args, int));
			if (SPERR(port)) {
				va_end(args);
				return -1;
			}
			++n;
		}
	}

	va_end(args);
	return n;
}

/*
 * Writes `n` characters from `s` to `port` when it is writable, returns -1 if
 * and error occurs, and the number of characters written otherwise
 */
ssize_t sp_write(uint16_t port, const char *s, size_t n)
{
	size_t i;
	while (!SP_CANWRITE(port))
		;

	for (i = 0; i < n; ++i) {
		outb(port + SP_WRITE, (uint8_t)s[i]);
		if (SPERR(port))
			return -1;
	}

	return (ssize_t)i;
}

/*
 * Writes the NUL terminated string `s` to the serial port `port`, returns -1
 * if an error occurs, and the number of characters written otherwise
 */
ssize_t sp_strwrite(uint16_t port, const char *s)
{
	ssize_t i;
	while (!SP_CANWRITE(port))
		;

	for (i = 0; *s; ++i) {
		outb(port + SP_WRITE, (uint8_t)*s++);
		if (SPERR(port))
			return -1;
	}

	return i;
}

static void spprint4x(uint16_t port, uint8_t x)
{
	while (!SP_CANWRITE(port))
		;

	if (x <= 9)
		outb(port + SP_WRITE, x + '0');
	else if (x <= 15)
		outb(port + SP_WRITE, x - 10 + 'a');
}

static ssize_t spprintnx(uint16_t port, uint32_t x, uint8_t n)
{
	while (!SP_CANWRITE(port))
		;

	ssize_t s = 0;

	if (n >= 4) {
		spprint4x(port, (uint8_t)((x & 0xf0000000) >> 28));
		if (SPERR(port))
			return -1;
		spprint4x(port, (uint8_t)((x & 0x0f000000) >> 24));
		if (SPERR(port))
			return -1;
		spprint4x(port, (uint8_t)((x & 0x00f00000) >> 20));
		if (SPERR(port))
			return -1;
		spprint4x(port, (uint8_t)((x & 0x000f0000) >> 16));
		if (SPERR(port))
			return -1;
		s += 4;
	}

	if (n >= 2) {
		spprint4x(port, (uint8_t)((x & 0x0000f000) >> 12));
		if (SPERR(port))
			return -1;
		spprint4x(port, (uint8_t)((x & 0x00000f00) >> 8));
		if (SPERR(port))
			return -1;
		s += 2;
	}

	if (n >= 1) {
		spprint4x(port, (uint8_t)((x & 0x000000f0) >> 4));
		if (SPERR(port))
			return -1;
		spprint4x(port, (uint8_t)((x & 0x0000000f) >> 0));
		if (SPERR(port))
			return -1;
		s += 2;
	}

	return s;
}

static ssize_t spprintlu(uint16_t port, uint32_t u)
{
	uint8_t maxpo;
	unsigned long po;

	while (!SP_CANWRITE(port))
		;

	if (!u) {
		outb(port + SP_WRITE, (uint8_t)'0');
		return 1;
	}

	/* maxpo = (int)log10(u) */
	for (maxpo = 0, po = u; po > 0; po /= 10, ++maxpo)
		;
	--maxpo;

	/* Printing each character */
	for (po = (unsigned long)pow(10, maxpo); po > 0; po /= 10) {
		outb(port + SP_WRITE, (uint8_t)(((u / po) % 10) + '0'));
		if (SPERR(port))
			return -1;
	}

	return (ssize_t)maxpo + 1;
}

static ssize_t spprintli(uint16_t port, int32_t i)
{
	ssize_t s = 0;

	while (!SP_CANWRITE(port))
		;




	if (i < 0) {
		s = 1;
		outb(port + SP_WRITE, (uint8_t)'-');
		if (SPERR(port))
			return -1;
		i = abs(i);
	}

	/* Safe because of i = abs(i) */
	return spprintlu(port, (uint32_t)i) + s;
}
