#include "ser8250hb.h"

void set_defaults(TTYINIT *dip)
{
	if (dip == NULL)
		return;
	dip->clk = 1846154;
	dip->div = 16;
}
