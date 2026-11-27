/* cflags: -gcc=nto2.95 -O -fno-function-cse -nopad */
#include <errno.h>
#include <sys/neutrino.h>
#include <sys/pm.h>

struct pm_mode_msg {
	_Uint16t type;
	_Uint16t combine_len;
	_Uint16t mgrid;
	_Uint16t subtype;
	_Uint32t cmd;
	pm_power_mode_t mode;
	unsigned flags;
	_Uint32t rsvd[5];
};

struct pm_mode_reply {
	pm_power_mode_t mode;
	unsigned flags;
	_Uint32t seqno;
};

int _pmd_setmode(pmd_attr_t *pmd, pm_power_mode_t mode, unsigned flags)
{
	int ret = 0;
	const pmd_mode_attr_t *attr;

	if ((attr = pmd_validate_mode(pmd, mode, &flags)) == NULL)
		return EINVAL;
	if (pmd->cur_attr == attr && pmd->cur_flags == flags)
		return EOK;
	pmd_lock_upgrade(pmd);
	if (pm_valid_hdl(pmd->hdl)) {
		struct pm_mode_msg msg = { 0x113, sizeof msg, 20, 13, 1 };

		msg.mode = mode;
		msg.flags = flags;
		if ((ret = MsgSend(pmd->hdl.coid, &msg, sizeof msg, &msg, 32)) == 0)
			pmd->seqno = ((struct pm_mode_reply *)&msg)->seqno;
		else
			ret = errno;
	} else if (PM_POWER_MODE(pmd->cur_attr->mode) == PM_MODE_STANDBY || PM_POWER_MODE(pmd->cur_attr->mode) == PM_MODE_OFF)
		ret = (flags & PM_MODE_FORCE) ? EOK : EAGAIN;
	if (ret == EOK) {
		pmd->new_attr = attr;
		pmd->new_flags = flags;
		ret = pmd->setpower(pmd, 0);
	}
	pmd_lock_downgrade(pmd);
	return ret;
}

int pmd_setmode(pmd_attr_t *pmd, pm_power_mode_t mode, unsigned flags)
{
	return _pmd_setmode(pmd, mode, flags | PM_MODE_DRIVER);
}

int pm_setmode(pm_hdl_t hdl, pm_power_mode_t mode, unsigned flags)
{
	struct {
		_Uint16t type;
		_Uint16t combine_len;
		_Uint16t mgrid;
		_Uint16t subtype;
		unsigned flags;
		pm_power_mode_t mode;
	} msg;

	msg.type = 0x113;
	msg.combine_len = sizeof msg;
	msg.mgrid = 20;
	msg.subtype = 9;
	msg.mode = mode;
	msg.flags = flags;
	return MsgSend(hdl.coid, &msg, sizeof msg, 0, 0);
}
