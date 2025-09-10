#include <stdint.h>
#include "math.h"

double pow(double a, int exp)
{
	double tmp;

	/* Base cases */
	if (!exp)
		return 1;
	if (exp == 1)
		return a;

	/* Fast-exponentiation, O(log(n)) */
	if (!(exp & 1)) {
		tmp = pow(a, exp << 1);
		return tmp * tmp;
	} else {
		return a * pow(a, exp - 1);
	}
}
