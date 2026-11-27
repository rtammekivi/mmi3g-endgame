/* cflags: -gcc=nto2.95 -O -fno-function-cse -nopad */
#include <string.h>
#include <errno.h>
#include <sys/pm.h>

static int pmd_setpower_default(pmd_attr_t *pmd, unsigned flags)
{
	pmd_confirm(pmd, EINVAL);
	return EINVAL;
}

void pmd_attr_init(pmd_attr_t *pmd)
{
	memset(pmd, 0, sizeof *pmd);
	pmd->hdl.coid = -1;
	pmd->cur_attr = 0;
	pmd->new_attr = 0;
	pmd->last_active = PM_MODE_ACTIVE;
	pmd->setpower = pmd_setpower_default;
}

void pmd_attr_setpower(pmd_attr_t *pmd, pmd_setpower_t func, void *data)
{
	pmd->setpower = func;
	pmd->data = data;
}

const pmd_mode_attr_t *pmd_validate_mode(pmd_attr_t *pmd, pm_power_mode_t mode, unsigned *flags)
{
	pm_power_mode_t pm = PM_POWER_MODE(mode);
	unsigned mask = 0;
	int i;

	if (pm == PM_MODE_UNKNOWN)
		return 0;
	if (flags) {
		if (pm == PM_MODE_ACTIVE || pm == PM_MODE_IDLE)
			*flags &= ~(PM_MODE_URGENT | PM_MODE_NORAM | PM_MODE_HWVOL | PM_MODE_WAKEUP);
		else if (pm == PM_MODE_OFF)
			*flags &= ~(PM_MODE_NORAM | PM_MODE_WAKEUP);
		mask = *flags & (PM_MODE_NORAM | PM_MODE_HWVOL | PM_MODE_WAKEUP);
	}
	for (i = 0; i < pmd->nmodes; i++) {
		if ((pmd->modes[i].flags & mask) == mask) {
			if (PM_IS_DEVICE_MODE(mode)) {
				if (pmd->modes[i].mode == mode)
					return &pmd->modes[i];
			} else if (PM_POWER_MODE(pmd->modes[i].mode) == pm)
				return &pmd->modes[i];
		}
	}
	return 0;
}

void pmd_attr_setmodes(pmd_attr_t *pmd, pm_power_mode_t mode, const pmd_mode_attr_t *modes, int nmodes)
{
	pmd->modes = modes;
	pmd->nmodes = nmodes;
	pmd->new_attr = pmd->cur_attr = pmd_validate_mode(pmd, mode, 0);
	if (PM_POWER_MODE(mode) == PM_MODE_ACTIVE)
		pmd->last_active = mode;
}
