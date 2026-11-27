/* cflags: -gcc=nto2.95 -O -fno-function-cse -nopad */
#include <sys/pm.h>

int pm_valid_hdl(pm_hdl_t hdl)
{
	return hdl.coid != -1;
}
