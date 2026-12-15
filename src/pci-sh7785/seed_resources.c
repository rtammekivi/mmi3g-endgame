#include <errno.h>
#include <stdio.h>
#include <sys/rsrcdbmgr.h>

int seed_resources(void)
{
	rsrc_alloc_t ra;

	ra.start = 0x3ff0000;
	ra.end = 0xffffffff;
	ra.flags = RSRCDBMGR_MEMORY;
	if (rsrcdbmgr_create(&ra, 1) == -1) {
		perror("Unable to seed resource memory: ");
		return ENOMEM;
	}
	ra.start = 1;
	ra.end = 4;
	ra.flags = RSRCDBMGR_IRQ;
	if (rsrcdbmgr_create(&ra, 1) == -1) {
		perror("Unable to seed resource irqs: ");
		return ENOMEM;
	}
	return 0;
}

int sh7785_probe(void *hdl)
{
	return 0;
}
