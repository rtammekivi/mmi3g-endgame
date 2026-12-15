#include <stddef.h>
#include <signal.h>
#include "ser8250hb.h"

extern void stackdump(int signo, siginfo_t *info, void *ctx) __asm__("FUN_08044920");

void stackdump_init(const int *sigs)
{
	struct sigaction act;
	int i;

	if (sigs == NULL)
		return;
	act.sa_flags = SA_SIGINFO;
	sigemptyset(&act.sa_mask);
	act.sa_sigaction = stackdump;
	for (i = 0; sigs[i]; i++)
		sigaction(sigs[i], &act, NULL);
}

void set_defaults(DEV8250 *dev)
{
	if (dev == NULL)
		return;
	dev->clk = 1846154;
	dev->div = 16;
}
