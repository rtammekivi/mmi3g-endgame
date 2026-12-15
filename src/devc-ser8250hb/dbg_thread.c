#include <stdio.h>
#include <pthread.h>
#include <sys/neutrino.h>
#include "ser8250hb.h"

void *dbg_thread(void *arg)
{
	uint32_t val;

	puts("----> Starting debug thread!");
	if (arg != NULL) {
		if (ThreadCtl(_NTO_TCTL_IO, 0) != -1) {
			for (;;) {
				delay(500);
				while (dbg_get(arg, &val) == 0)
					printf("> %08x\n", val);
			}
		}
		puts("      Could not obtain IO privity!");
	} else {
		puts("_dbg_thread: started with NULL pointer argument");
	}
	return NULL;
}
