#include <errno.h>
#include <stdlib.h>
#include <sys/mman.h>
#include "server.h"
#include "sh7785.h"

extern char *const sh7785_opts[] __asm__("d_080525b4");
extern int sh7785_setup(struct sh7785 *h) __asm__("FUN_0804cd20");
extern int sh7785_pcic_init(struct sh7785 *h) __asm__("FUN_0804d0a0");
extern int sh7785_scan(struct sh7785 *h) __asm__("FUN_0804dd80");

int sh7785_probe(void *hdl);
int errmon_start(struct sh7785 *h);
void errmon_stop(struct sh7785 *h);

int sh7785_init(char *opts, void **hdl)
{
	struct sh7785 *h;
	char *value;
	int ret;

	if ((h = calloc(1, sizeof *h)) == NULL)
		return ENOMEM;
	while (opts && *opts)
		getsubopt(&opts, sh7785_opts, &value);
	if ((ret = sh7785_setup(h)) == 0 && sh7785_probe(h) == 0 && (ret = sh7785_pcic_init(h)) == 0) {
		*hdl = h;
		sh7785_scan(h);
		errmon_start(h);
		return 0;
	}
	free(h);
	return ret;
}

int sh7785_shutdown(void *hdl)
{
	struct sh7785 *h = hdl;

	errmon_stop(h);
	munmap_device_memory(h->regs, 0x40000);
	free(h);
	return 0;
}
