/* cflags: -gcc=nto2.95 -O -fno-function-cse -nopad */
#include <errno.h>
#include <sys/neutrino.h>
#include <sys/pm.h>

int pmd_activate(pmd_attr_t *pmd, unsigned flags)
{
	pm_power_mode_t mode = PM_POWER_MODE(pmd->cur_attr->mode);
	const struct sigevent *ev;

	if (mode == PM_MODE_ACTIVE)
		return EOK;
	if (pm_valid_hdl(pmd->hdl))
		return pm_setmode(pmd->hdl, pmd->last_active, flags | PM_MODE_DRIVER) == 0 ? EINPROGRESS : EAGAIN;
	if (mode != PM_MODE_IDLE && !(flags & (PM_MODE_FORCE | PM_MODE_HWEVENT)))
		return EAGAIN;
	ev = &pmd->event;
	if (ev->sigev_notify != SIGEV_PULSE)
		return EAGAIN;
	if (MsgSendPulse_r(ev->sigev_coid, pmd->event.sigev_priority, pmd->event.sigev_code, ev->sigev_value.sival_int) != EOK)
		return EAGAIN;
	__asm__ volatile ("" : : "r" (mode));
	return EINPROGRESS;
}
