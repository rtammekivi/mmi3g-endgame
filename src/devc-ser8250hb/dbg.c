#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/neutrino.h>
#include "ser8250hb.h"

int dbg_get(DEV8250 *dev, uint32_t *val)
{
	struct dbg_ring *r;
	int ret = 0;

	if (dev == NULL)
		return -1;
	r = *dev->dbg_ring;
	InterruptDisable();
	if (r->head == r->tail) {
		ret = -1;
	} else {
		if (++r->tail == r->size)
			r->tail = 0;
		if (val)
			*val = r->buf[r->tail];
	}
	InterruptEnable();
	return ret;
}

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

static inline int dbg_alloc(struct dbg_ring **ring, int size)
{
	*ring = malloc(sizeof(**ring));
	if (*ring != NULL) {
		(*ring)->buf = calloc(size, 4);
		if ((*ring)->buf != NULL) {
			(*ring)->size = size;
			(*ring)->head = 0;
			(*ring)->tail = 0;
			return 0;
		}
		free(*ring);
	}
	return -1;
}

int dbg_start(DEV8250 *dev)
{
	pthread_attr_t attr;

	if (dev == NULL)
		return -1;
	if (dev->dbg_enable == 0)
		return 0;
	dev->dbg_ring = malloc(sizeof(*dev->dbg_ring));
	if (dev->dbg_ring == NULL)
		return -1;
	if (dbg_alloc(dev->dbg_ring, 0x2000) != 0)
		return -1;
	pthread_attr_init(&attr);
	if (pthread_create(NULL, &attr, dbg_thread, dev))
		return -1;
	return 0;
}
