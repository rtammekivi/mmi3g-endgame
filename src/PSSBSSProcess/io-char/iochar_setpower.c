/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include "iochar.h"

extern int pmd_confirm_x(pmd_attr_t *pmd, int status) __asm__("FUN_0823b4e0");
int tto_checkclients(TTYDEV *dev) __asm__("FUN_08235ea0");
int pstore_create(TTYDEV *dev) __asm__("FUN_08239940");
int pstore_delete(TTYDEV *dev) __asm__("FUN_08239a00");
int pstore_save_state(TTYDEV *dev) __asm__("FUN_08239a80");
int tti_page(TTYDEV *dev);
void tti_unpage(TTYDEV *dev);
int tcflush_dev(TTYDEV *dev, int queue);
void timer_queue(TTYDEV *dev);
int timer_expire(TTYDEV *dev, unsigned flags);

int iochar_setpower(pmd_attr_t *pmd, unsigned flags)
{
	TTYDEV *dev = pmd->data;
	pm_power_mode_t cur = PM_POWER_MODE(pmd->cur_attr->mode);
	pm_power_mode_t new = PM_POWER_MODE(pmd->new_attr->mode);
	unsigned cur_hw = pmd->cur_attr->drvprivate.flags;
	unsigned new_hw = pmd->new_attr->drvprivate.flags;
	short status = 0;
	int flushed = 0;
	uintptr_t cnt;
	int ret;

	if (pmd->cur_attr->mode == pmd->new_attr->mode && pmd->cur_flags == pmd->new_flags)
		return EOK;
	if (!(new_hw & PM_MODE_HW_RX) && !(dev->c_lflag & ICANON) && !(dev->power.init_flags & PWR_INIT_DRVNOFLOWCTL)) {
		atomic_set(&dev->power.flags, PWR_FLOW_PAGED);
		if (tti_page(dev))
			iochar_send_event(dev);
	}
	if (!(new_hw & PM_MODE_HW_TX) && (cur_hw & PM_MODE_HW_TX)) {
		if (pmd->new_flags & PM_MODE_URGENT) {
			flushed = 1;
			tcflush_dev(dev, TCOFLUSH);
		}
		dev_lock(dev);
		if (dev->obuf.cnt) {
			atomic_set(&dev->power.flags, PWR_WAITING_DRAIN);
			dev_unlock(dev);
			return EINPROGRESS;
		}
		if (drain_check(dev, &cnt) == 0) {
			atomic_set(&dev->flags, EVENT_DRAIN);
			atomic_set(&dev->power.flags, PWR_WAITING_DRAIN);
			dev_unlock(dev);
			if (dev->un.s.spare_tmr == 0)
				dev->un.s.spare_tmr = cnt;
			timer_queue(dev);
			return EINPROGRESS;
		}
		dev_unlock(dev);
		if (flushed)
			status |= tto_checkclients(dev);
	}
	if (!(dev->power.pmd.pmm_flags & 1) && cur == PM_MODE_OFF && new != PM_MODE_OFF) {
		if (pstore_create(dev) == -1)
			goto fail;
		if (dev->verbose > 4)
			slogf(6, 3, "io-char: iochar_setpower - re-creating PSTORE on %s", dev->name);
	}
	switch (new) {
	case PM_MODE_STANDBY:
		if (dev->power.devstate && !(pmd->cur_flags & (PM_MODE_NORAM | PM_MODE_HWVOL)) && (pmd->new_flags & (PM_MODE_NORAM | PM_MODE_HWVOL))) {
			if (dev->verbose > 4)
				slogf(6, 3, "io-char: iochar_setpower - STANDBY saving device hw state for %s", dev->name);
			dev->power.devstate(dev);
		}
		if ((pmd->new_flags & PM_MODE_NORAM) && !(dev->power.pmd.pmm_flags & 1)) {
			if (dev->verbose > 4)
				slogf(6, 3, "io-char: iochar_setpower - saving driver state to persistent storage for %s", dev->name);
			if (pstore_save_state(dev) == -1) {
				slogf(6, 3, "io-char: iochar_setpower - Unable to save state to persistent storage for %s", dev->name);
fail:
				pmd_confirm_x(pmd, EINVAL);
				return EINVAL;
			}
		}
		break;
	case PM_MODE_OFF:
		if (dev->power.devstate && !(pmd->cur_flags & (PM_MODE_NORAM | PM_MODE_HWVOL)) && (pmd->new_flags & PM_MODE_HWVOL)) {
			if (dev->verbose > 4)
				slogf(6, 3, "io-char: iochar_setpower - OFF saving device hw state for %s", dev->name);
			dev->power.devstate(dev);
		}
		if (dev->verbose > 4)
			slogf(6, 3, "io-char: iochar_setpower - delete persistent storage for %s", dev->name);
		if (!(dev->power.pmd.pmm_flags & 1)) {
			if (pstore_delete(dev) == -1)
				slogf(6, 3, "io-char: iochar_setpower - Unable to delete persistent storage for %s", dev->name);
		}
		break;
	case PM_MODE_IDLE:
		status = status;
		break;
	}
	status |= timer_expire(dev, new_hw);
	ret = dev->power.driver_setpower(pmd, flags);
	if (ret == EINPROGRESS)
		return ret;
	pmd_confirm_x(pmd, ret);
	if (ret == EOK) {
		cur = PM_POWER_MODE(pmd->cur_attr->mode);
		new = PM_POWER_MODE(pmd->new_attr->mode);
		cur_hw = pmd->cur_attr->drvprivate.flags;
		if ((cur_hw & PM_MODE_HW_RX) && !(dev->power.init_flags & PWR_INIT_DRVNOFLOWCTL)) {
			atomic_clr(&dev->power.flags, PWR_FLOW_PAGED);
			tti_unpage(dev);
		}
		if ((cur_hw & PM_MODE_HW_TX) && dev->obuf.cnt)
			kick(dev);
		if ((cur_hw & PM_MODE_HW_TX) && dev->waiting_write && dev->obuf.cnt < dev->obuf.size / 4) {
			atomic_set(&dev->flags, EVENT_WRITE);
			status = 1;
		}
		if (dev->waiting_devctl && cur) {
			atomic_set(&dev->power.flags, PWR_EVENT_DEVCTL);
			status = 1;
		}
	}
	if (status)
		iochar_send_event(dev);
	return ret;
}
