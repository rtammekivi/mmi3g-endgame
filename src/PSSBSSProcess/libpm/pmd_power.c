/* cflags: -gcc=nto2.95 -O -fno-function-cse -nopad */
#include <alloca.h>
#include <errno.h>
#include <unistd.h>
#include <sys/neutrino.h>
#include <sys/resmgr.h>
#include <sys/pm.h>

struct pm_power_msg {
	_Uint16t type;
	_Uint16t combine_len;
	_Uint32t subtype;
	_Uint32t flags;
	_Int32t arg;
};

int pmd_power(void *c, void *m, pmd_attr_t *pmd)
{
	resmgr_context_t *ctp = c;
	struct pm_power_msg *msg = m;
	int ret, n, i;
	pm_power_mode_t *modes;

	switch (msg->subtype) {
	case 0:
		pmd_lock_shared(pmd);
		((_Int32t *)msg)[0] = pmd->cur_attr->mode;
		((_Int32t *)msg)[1] = pmd->new_attr->mode;
		((_Int32t *)msg)[2] = pmd->new_attr->mode;
		((_Int32t *)msg)[3] = pmd->nmodes;
		pmd_unlock_shared(pmd);
		return _RESMGR_PTR(ctp, msg, 16);
	case 1:
		pmd_lock_shared(pmd);
		if (pmd->new_attr->mode != pmd->cur_attr->mode)
			ret = EAGAIN;
		else
			ret = _pmd_setmode(pmd, msg->arg, msg->flags);
		pmd_unlock_shared(pmd);
		return ret;
	case 2:
		_RESMGR_STATUS(ctp, pmd->nmodes);
		if ((n = pmd->nmodes) > msg->arg)
			n = msg->arg;
		if (n == 0)
			return EOK;
		if ((modes = alloca(n * sizeof *modes)) == NULL)
			return ENOMEM;
		for (i = 0; i < n; i++)
			modes[i] = pmd->modes[i].mode;
		return MsgReply(ctp->rcvid, pmd->nmodes, modes, n * sizeof *modes) == -1 ? errno : _RESMGR_NOREPLY;
	case 3:
		if (msg->flags)
			break;
		_RESMGR_STATUS(ctp, pmd->nmodes);
		if ((n = pmd->nmodes) > msg->arg)
			n = msg->arg;
		if (n == 0)
			return EOK;
		return MsgReply(ctp->rcvid, pmd->nmodes, pmd->modes, n * sizeof(pmd_mode_attr_t)) == -1 ? errno : _RESMGR_NOREPLY;
	}
	return ENOSYS;
}
