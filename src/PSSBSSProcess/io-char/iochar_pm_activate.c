/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include "iochar.h"

extern int pmd_power_activate(pmd_attr_t *pmd, unsigned flags) __asm__("FUN_0823acc0");

int iochar_pm_activate(TTYDEV *dev, unsigned flags)
{
	pmd_attr_t *pmd = dev->attr.mount->power;
	unsigned hw = pmd->cur_attr->drvprivate.flags;

	if (pmd->cur_attr->mode != pmd->new_attr->mode || pmd->cur_flags != pmd->new_flags)
		return EINPROGRESS;
	if (PM_POWER_MODE(pmd->cur_attr->mode) != PM_MODE_ACTIVE && (hw & flags) != flags)
		return pmd_power_activate(pmd, 0);
	return 0;
}
