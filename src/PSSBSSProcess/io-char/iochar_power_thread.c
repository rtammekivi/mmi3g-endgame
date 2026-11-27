/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include <pthread.h>
#include <signal.h>
#include <stdlib.h>
#include "iochar.h"

extern int pmd_lock_shared_x(pmd_attr_t *pmd) __asm__("FUN_0823b280");
extern int pmd_unlock_shared_x(pmd_attr_t *pmd) __asm__("FUN_0823b320");
extern int pmd_setmode_x(pmd_attr_t *pmd, pm_power_mode_t mode, unsigned flags) __asm__("FUN_0823ba40");

extern ps_objid_t *ps_objid_addr64(uint64_t addr, ps_objid_t *objid) __asm__("FUN_0823bd00");
extern int iochar_setpower(pmd_attr_t *pmd, unsigned flags) __asm__("FUN_082364a0");

void *iochar_power_thread(void *arg)
{
	PM_DEV *pm = arg;
	siginfo_t info;
	struct sigaction act;
	sigset_t set;

	sigemptyset(&set);
	sigaddset(&set, SIGINT);
	sigaddset(&set, SIGTERM);
	act.sa_flags = SA_SIGINFO;
	act.sa_handler = SIG_DFL;
	sigaction(SIGINT, &act, NULL);
	sigaction(SIGTERM, &act, NULL);
	for (;;) {
		if (SignalWaitinfo(&set, &info) == -1)
			continue;
		if (info.si_signo == SIGINT || info.si_signo == SIGTERM) {
			for (; pm; pm = pm->next) {
				pm->dev->c_cflag &= ~IHFLOW;
				pm->dev->c_iflag &= ~IXOFF;
				pmd_lock_shared_x(&pm->dev->power.pmd);
				pmd_setmode_x(&pm->dev->power.pmd, PM_MODE_OFF, pm->dev->power.pmd.cur_flags | PM_MODE_FORCE | PM_MODE_URGENT);
				pmd_unlock_shared_x(&pm->dev->power.pmd);
			}
			exit(0);
		}
		exit(1);
	}
}

int iochar_regdrv_power(TTYDEV *dev, TTYINITPOWER *init, unsigned flags)
{
	PM_DEV *pm = NULL;
	pthread_attr_t attr;

	if (ttyctrl.pm_dev_list == NULL) {
		ttyctrl.pm_dev_list = _smalloc(sizeof(PM_DEV));
		ttyctrl.pm_dev_list->dev = dev;
		ttyctrl.pm_dev_list->next = pm;
		pthread_attr_init(&attr);
		pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
		pthread_create(NULL, &attr, iochar_power_thread, ttyctrl.pm_dev_list);
	} else {
		for (pm = ttyctrl.pm_dev_list; pm->next; pm = pm->next)
			;
		pm->next = _smalloc(sizeof(PM_DEV));
		pm = pm->next;
		pm->dev = dev;
		pm->next = NULL;
	}
	dev->power.modes = init->modes;
	dev->power.nmodes = init->nmodes;
	dev->power.init_mode = init->init_mode;
	dev->power.driver_setpower = init->setpower;
	dev->power.init_flags = flags | PWR_INIT_DRVREG;
	dev->power.pmm_parent = init->pmm_parent;
	if (ps_objid_addr64(init->psunique, &dev->power.psid) == NULL) {
		slogf(6, 3, "io-char: Unable to obtain unique persistent storage handle for %s", dev->name);
		exit(1);
	}
	if (dev->power.init_flags & PWR_INIT_DRVPSTORE) {
		if (init->psdata && init->pssize) {
			dev->power.psdev = _smalloc(sizeof(TTYPSTORE));
			dev->power.psdev->instance = 1;
			dev->power.psdev->data = init->psdata;
			dev->power.psdev->size = init->pssize;
			dev->power.psdev->hdl = NULL;
		} else
			dev->power.init_flags &= ~PWR_INIT_DRVPSTORE;
	}
	if (dev->power.init_flags & PWR_INIT_DRVSAVE)
		dev->power.devstate = init->devstate;
	else
		dev->power.devstate = NULL;
	if (flags & PWR_INIT_DRVOVERRIDE)
		dev->power.iochar_setpower = dev->power.driver_setpower;
	else
		dev->power.iochar_setpower = iochar_setpower;
	return 0;
}
