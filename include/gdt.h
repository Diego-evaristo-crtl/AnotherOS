#ifndef ANOTHEROS_ARCH_GDT_H
#define ANOTHEROS_ARCH_GDT_H

/* Initializes the gdt */
void gdt_init(void) __attribute__((nothrow));

#endif /* ANOTHEROS_ARCH_GDT_H */
