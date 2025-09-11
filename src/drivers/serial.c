#include <stdint.h>
#include "kdef.h"
#include "serial.h"


/* Uses the OUTb x86 instruction with source `port` and dest `data` */
void outb(uint16_t port, uint8_t data)
{
	asm volatile(	"movw %0, %%dx\n\t"
			"movb %1, %%al\n\t"
			"outb %%al, %%dx"
			: /* No output */
			: "g" (port), "g" (data)
			: "al", "dx");
}

/* Uses the INb x86 instruction with source `port` and returns the output */
uint8_t inb(uint16_t port)
{
	uint8_t data;

	asm volatile(	"movw %1, %%dx\n\t"
			"inb %%dx, %%al\n\t"
			"movb %%al, %0"
			: "=g" (data)
			: "g" (port)
			: "al", "dx");

	return data;
}

/*
 * Initializes a serial port `serial` with a baud rate `baud`, returns -1
 * if it detects an error on the port while testing on loopback, and 0 otherwise
 */
int serial_init(uint16_t port, uint16_t baud)
{
	/* TODO: decide on parity stuff for better error-checking */
	outb(port + SP_LINE_CONTROL, 1 << 7); 	/* DLAB on */
	outb(port + SP_DLAB_LEASTB, (uint8_t)(baud & 0x00ff));
	outb(port + SP_DLAB_MOSTB, (uint8_t)((baud & 0xff00) >> 8));
	outb(port + SP_LINE_CONTROL, 0x02); 	/* DLAB off, data = 8, stop = 1 */
	outb(port + SP_FIFO_CONTROL, 0x0f); 	/* 1 bit FIFO, clear and enable */

	/* Testing: IRQS + RTS/DTR and loopback on */
	outb(port + SP_MODEM_CONTROL, 0x0b);
	outb(port + SP_MODEM_CONTROL, 0x1e);

	/* Testing if values sent are the same being returned */
	outb(port + SP_WRITE, 0xff);
	if (inb(port + SP_READ) != 0xff)
		return -1;

	/* Unsetting loopback and setting IRQS + OUT1 and OUT2 */
	outb(port + SP_MODEM_CONTROL, 0x0e);
	return 0;
}

/*
 * Writes `n` characters from `s` to `port` when it is writable, returns -1 if
 * and error occurs, and the number of characters written otherwise
 */
ssize_t sp_write(uint16_t port, const char *s, size_t n)
{
	size_t i;
	for (i = 0; i < n; ++i) {
		while (!sp_canwrite(port))
			;
		/* TODO: check errors (parity, stop bits, etc) */
		outb(port + SP_WRITE, (uint8_t)s[i]);
	}

	return (ssize_t)i;
}

/*
 * Writes the NUL terminated string `s` to the serial port `port`, returns -1
 * if an error occurs, and the number of characters written otherwise
 */
ssize_t sp_strwrite(uint16_t port, const char *s)
{
	size_t i;
	for (i = 0; s[i]; ++i) {
		while (!sp_canwrite(port))
			;
		/* TODO: check errors (parity, stop bits, etc) */
		outb(port + SP_WRITE, (uint8_t)s[i]);
	}

	return (ssize_t)i;
}
