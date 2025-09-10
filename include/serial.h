#ifndef ANOTHEROS_DRIVERS_SERIAL_H
#define ANOTHEROS_DRIVERS_SERIAL_H

#define SP_COM1 0x3f8
#define SP_COM2 0x2f8

/* Uses the OUTb x86 instruction with source `port` and dest `data` */
void outb(uint16_t port, uint8_t data) __attribute__((nothrow));

/* Uses the INb x86 instruction with source `port` and returns the output */
uint8_t inb(uint16_t port) __attribute__((nothrow));

#endif /* ANOTHEROS_DRIVERS_SERIAL_H */
