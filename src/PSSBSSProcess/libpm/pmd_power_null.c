/* cflags: -gcc=nto2.95 -O -fno-function-cse -nopad */
#include <sys/pm.h>

void pmd_power_null(void)
{
	pmd_power(0, 0, 0);
}
