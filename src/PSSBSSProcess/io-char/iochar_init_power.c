/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include <string.h>
#include <stdlib.h>
#include "iochar.h"

extern void pmd_attr_init_x(pmd_attr_t *pmd) __asm__("FUN_0823af80");
extern void pmd_attr_setmodes_x(pmd_attr_t *pmd, pm_power_mode_t mode, const pmd_mode_attr_t *modes, int nmodes) __asm__("FUN_0823b0e0");
extern void pmd_attr_setpower_x(pmd_attr_t *pmd, pmd_setpower_t func, void *data) __asm__("FUN_0823afc0");
extern int pmd_attach_x(const char *name, pmd_attr_t *pmd, const struct sigevent *event, mode_t mode) __asm__("FUN_0823ada0");
extern int pm_valid_hdl_x(pm_hdl_t hdl) __asm__("FUN_0823abe0");
extern int pmd_lock_exclusive_x(pmd_attr_t *pmd) __asm__("FUN_0823b140");
extern int pmd_unlock_exclusive_x(pmd_attr_t *pmd) __asm__("FUN_0823b1e0");
extern pmd_mode_attr_t iochar_default_modes[] __asm__("d_083b749c");
int iochar_pm_confirm(void *pmd);
int pstore_create(TTYDEV *dev) __asm__("FUN_08239940");
int pstore_restore_state(TTYDEV *dev) __asm__("FUN_08239bc0");
void set_fwd(TTYDEV *dev, int fwd);

int iochar_init_power(TTYDEV *dev)
{
	TTYCTRL *tc = &ttyctrl;
	size_t len;

	if (dev->power.pmm_parent) {
		len = strlen(&dev->name[5]) + 2;
		if (len + strlen(dev->power.pmm_parent) > IO_CHAR_PMM_NAME_MAX) {
			strncpy(dev->power.pmm_name, &dev->name[5], IO_CHAR_PMM_NAME_MAX);
			slogf(6, 3, "pmm_parent too long.  Using default pmm pathname for %s", dev->name);
		} else {
			strncpy(dev->power.pmm_name, dev->power.pmm_parent, IO_CHAR_PMM_NAME_MAX);
			strcat(dev->power.pmm_name, "/");
			strcat(dev->power.pmm_name, &dev->name[5]);
		}
	} else
		strncpy(dev->power.pmm_name, &dev->name[5], IO_CHAR_PMM_NAME_MAX);
	pmd_attr_init_x(&dev->power.pmd);
	if (dev->power.init_flags & PWR_INIT_DRVREG) {
		pmd_attr_setmodes_x(&dev->power.pmd, dev->power.init_mode, dev->power.modes, dev->power.nmodes);
		pmd_attr_setpower_x(&dev->power.pmd, dev->power.iochar_setpower, dev);
	} else {
		pmd_attr_setmodes_x(&dev->power.pmd, PM_MODE_ACTIVE, iochar_default_modes, 1);
		pmd_attr_setpower_x(&dev->power.pmd, (pmd_setpower_t)iochar_pm_confirm, dev);
	}
	dev->mount.power = &dev->power.pmd;
	SIGEV_PULSE_INIT(&dev->power.event, tc->coid, tc->event.sigev_priority, tc->pm_pulse, dev);
	if (pmd_attach_x(dev->power.pmm_name, &dev->power.pmd, &dev->power.event, S_IFNAM | 0664) == -1) {
		slogf(6, 3, "io-char: pmd_attach (%d) - %s", errno, strerror(errno));
		exit(1);
	}
	if (!pm_valid_hdl_x(dev->power.pmd.hdl)) {
		dev->power.init_flags |= PWR_INIT_NOPMM;
		if (dev->verbose > 4) {
			slogf(6, 3, "io-char: Invalid power management handle for %s", dev->name);
			slogf(6, 3, "io-char: Power Manager may not be running for %s", dev->name);
		}
	}
	if (!(dev->power.pmd.pmm_flags & 1) && (dev->power.init_flags & PWR_INIT_DRVREG)) {
		if (dev->verbose > 4)
			slogf(6, 3, "io-char: iochar_init_power - intializing PSTORE on %s", dev->name);
		dev->power.pschar = _smalloc(sizeof(TTYPSTORE));
		dev->power.pschar->instance = 0;
		dev->power.pschar->size = sizeof(PSDATA);
		dev->power.pschar->data = _smalloc(dev->power.pschar->size);
		dev->power.pschar->hdl = NULL;
		if (pstore_create(dev) == -1)
			exit(1);
		if (!(dev->power.pmd.pmm_flags & 2)) {
			if (pstore_restore_state(dev) == -1) {
				slogf(6, 3, "io-char: iochar_init_power - Unable to initialize from persistent storage for %s", dev->name);
				exit(1);
			}
			set_fwd(dev, (dev->c_lflag & ICANON) ? 0 : dev->c_cc[VFWD]);
			tto(dev, TTO_STTY, 0);
		}
	}
	pmd_lock_exclusive_x(&dev->power.pmd);
	dev->power.pmd.setpower(&dev->power.pmd, 0);
	pmd_unlock_exclusive_x(&dev->power.pmd);
	return 0;
}
