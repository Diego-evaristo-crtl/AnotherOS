#ifndef ANOTHEROS_LIBK_MATH_H
#define ANOTHEROS_LIBK_MATH_H

/* Returns a^exp */
double pow(double a, int exp) __attribute__((pure, nothrow));

#define abs(x) ((x) < 0 ? -(x) : (x))

#endif /* ANOTHEROS_LIBK_MATH_H */
