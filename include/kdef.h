#ifndef ANOTHEROS_LIBK_KDEF_H
#define ANOTHEROS_LIBK_KDEF_H

/* Just to make sure */
#ifdef __linux__
# error "gcc Is detecting linux"
#endif

#ifndef __i386__
# error "gcc Is not using i386"
#endif

#include <stdbool.h>
#include <stddef.h>


typedef signed long int ssize_t; /* ssize_t is a POSIX defined type */

/* Usefull macros (TODO: add more, as needed): */
#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))


#endif /* ANOTHEROS_LIBK_KDEF_H */
