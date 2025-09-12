#ifndef ANOTHEROS_DRIVERS_SERIAL_H
#define ANOTHEROS_DRIVERS_SERIAL_H


#define SP_COM1 0x3f8
#define SP_COM2 0x2f8

#define SP_READ 		0
#define SP_WRITE 		0
#define SP_INTERRUPT_ENABLE	1
#define SP_DLAB_LEASTB		0
#define SP_DLAB_MOSTB		1
#define SP_INTERRUPT_IDENT	2
#define SP_FIFO_CONTROL		2
#define SP_LINE_CONTROL		3
#define SP_MODEM_CONTROL	4
#define SP_LINE_STATUS		5
#define SP_MODEM_STATUS		6
#define SP_SCRATCH		7


#include <stdint.h>

/* Uses the OUTb x86 instruction with source `port` and dest `data` */
void outb(uint16_t port, uint8_t data) __attribute__((nothrow));

/* Uses the INb x86 instruction with source `port` and returns the output */
uint8_t inb(uint16_t port) __attribute__((nothrow));

/*
 * Initializes a serial port `serial` with a baud rate `baud`, returns -1
 * if it detects an error on the port while testing on loopback, and 0 otherwise
 */
int serial_init(uint16_t port, uint16_t baud) __attribute__((nothrow, cold));


/* For error checking with serial port operations */
#define SP_CANREAD(port)	(inb((port) + SP_LINE_STATUS) & (1 << 0))
#define SP_EDATALOST(port)	(inb((port) + SP_LINE_STATUS) & (1 << 1))
#define SP_EPARITY(port)	(inb((port) + SP_LINE_STATUS) & (1 << 2))
#define SP_EFRAME(port)		(inb((port) + SP_LINE_STATUS) & (1 << 3))
#define SP_EBREAK(port)		(inb((port) + SP_LINE_STATUS) & (1 << 4))
#define SP_CANWRITE(port) 	(inb((port) + SP_LINE_STATUS) & (1 << 5))
#define SP_EEMPTYTRANS(port)	(inb((port) + SP_LINE_STATUS) & (1 << 6))
#define SP_EIMPENDING(port)	(inb((port) + SP_LINE_STATUS) & (1 << 7))

/* If any error happened */
#define SPERR(port) (SP_EDATALOST(port) || SP_EPARITY(port) \
	|| SP_EFRAME(port) || SP_EBREAK(port) || SP_EIMPENDING(port))

#include "kdef.h"

/*
 * Writes `n` characters from `s` to `port` when it is writable, returns -1 if
 * and error occurs, and the number of characters written otherwise
 */
ssize_t sp_write(uint16_t port, const char *s, size_t n) __attribute__((nothrow,
	nonnull_if_nonzero(2, 3), access(read_only, 2, 3)));

/*
 * Writes the NUL terminated string `s` to the serial port `port`, returns -1
 * if an error occurs, and the number of characters written otherwise
 */
ssize_t sp_strwrite(uint16_t port, const char *s) __attribute__((nothrow,
	nonnull, access(read_only, 2)));

/*
 * Writes a formated string `fmt` to a serial port `port`, returns the amount
 * of characters written, or -1 if an error occurs, at which case the SP_E*
 * macros should be used to inspect it
 */
ssize_t spprintf(uint16_t port, const char *restrict fmt, ...) __attribute__((
	nothrow, nonnull, access(read_only, 2), format(__printf__, 2, 3)));


#endif /* ANOTHEROS_DRIVERS_SERIAL_H */
