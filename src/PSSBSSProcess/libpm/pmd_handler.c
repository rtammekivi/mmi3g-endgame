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

void pmd_handler(pmd_attr_t *pmd)
{
	int ret;

	pmd_lock_exclusive(pmd);
	if (!pm_valid_hdl(pmd->hdl)) {
		pmd->new_attr = pmd_validate_mode(pmd, pmd->last_active, 0);
		pmd->new_flags = 0;
		if (pmd->new_attr == NULL) {
			pmd->new_attr = pmd->cur_attr;
			pmd->new_flags = pmd->cur_flags;
			pmd_unlock_exclusive(pmd);
			return;
		}
	} else {
		struct pm_mode_msg msg = { 0x113, sizeof msg, 20, 13 };

		msg.cmd = 0;
		if ((ret = MsgSend(pmd->hdl.coid, &msg, sizeof msg, &msg, 32)) != 0) {
			pmd_confirm(pmd, ret);
			pmd_unlock_exclusive(pmd);
			return;
		}
		pmd->new_attr = pmd_validate_mode(pmd, ((struct pm_mode_reply *)&msg)->mode, &((struct pm_mode_reply *)&msg)->flags);
		pmd->new_flags = ((struct pm_mode_reply *)&msg)->flags;
		pmd->seqno = ((struct pm_mode_reply *)&msg)->seqno;
		if (pmd->new_attr == NULL) {
			pmd_confirm(pmd, EINVAL);
			pmd_unlock_exclusive(pmd);
			return;
		}
	}
	if (pmd->new_attr == pmd->cur_attr && pmd->new_flags == pmd->cur_flags)
		pmd_confirm(pmd, EOK);
	else
		pmd->setpower(pmd, 0);
	pmd_unlock_exclusive(pmd);
}
