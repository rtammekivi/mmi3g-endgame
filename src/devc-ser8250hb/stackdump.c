#include <stdio.h>
#include <signal.h>
#include <sys/storage.h>
#include "ser8250hb.h"

#undef putchar

extern char *__progname;

static void stackdump(int signo, siginfo_t *info, void *ctx)
{
	uint32_t *regs = (uint32_t *)((char *)ctx + 8);
	uint32_t *end = (uint32_t *)__tls();
	uint32_t *sp;
	unsigned i;

	printf("%s: Stackdump caused by signal %d:\n", __progname, signo);
	printf("Registers:");
	for (i = 0; i < 16; i++) {
		if ((i & 3) == 0)
			putchar('\n');
		printf("R%02d=%08X  ", i, regs[i]);
	}
	putchar('\n');
	printf("PC =%08X  PR =%08X  SR =%08X\n", regs[17], regs[21], regs[16]);
	printf("Stack:");
	sp = (uint32_t *)regs[15];
	for (i = 0; i < ((uint32_t)sp & 15) >> 2; i++) {
		if (i == 0)
			printf("\n%08X : ", sp);
		printf("         ");
	}
	for (; sp < end; i++) {
		if ((i & 3) == 0)
			printf("\n%08X : ", sp);
		printf("%08X ", *sp++);
	}
	putchar('\n');
	fflush(stdout);
	signal(signo, SIG_DFL);
}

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
