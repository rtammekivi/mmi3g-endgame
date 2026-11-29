/* cflags: -gcc=nto2.95 -O -fno-function-cse -nopad */
#include <alloca.h>
#include <errno.h>
#include <string.h>
#include <sys/pm.h>

struct pm_attach_msg {
	_Uint16t type;
	_Uint16t combine_len;
	_Uint16t mgrid;
	_Uint16t subtype;
	pm_power_mode_t mode;
	int nmodes;
	struct sigevent event;
	_Uint32t rsvd[8];
};

struct pm_attach_reply {
	pm_power_mode_t mode;
	unsigned pmm_flags;
	unsigned flags;
};

int pmd_attach(const char *name, pmd_attr_t *pmd, const struct sigevent *event, mode_t mode)
{
	struct pm_attach_msg *msg;
	int size;

	pmd->hdl.coid = -1;
	pmd->event = *event;
	if (event == NULL || event->sigev_notify == SIGEV_NONE || pmd->cur_attr == NULL) {
		errno = EINVAL;
		return -1;
	}
	size = sizeof *msg + pmd->nmodes * sizeof(pmd_mode_attr_t);
	if ((msg = alloca(size)) == NULL) {
		errno = ENOMEM;
		return -1;
	}
	memset(msg, 0, sizeof *msg);
	msg->type = 0x113;
	msg->combine_len = size;
	msg->mgrid = 20;
	msg->subtype = 14;
	msg->mode = pmd->cur_attr->mode;
	msg->nmodes = pmd->nmodes;
	msg->event = *event;
	memcpy(msg + 1, pmd->modes, pmd->nmodes * sizeof(pmd_mode_attr_t));
	pmd->hdl.coid = _pm_connect(name, 0x102, mode, msg, size, msg, sizeof(struct pm_attach_msg) / 2);
	pmd->new_flags = 1;
	if (pmd->hdl.coid == -1) {
		if (errno != ENOENT)
			return -1;
		pmd->new_attr = pmd_validate_mode(pmd, PM_MODE_ACTIVE, &pmd->new_flags);
		pmd->pmm_flags = 3;
	} else {
		pmd->new_flags = ((struct pm_attach_reply *)msg)->flags;
		pmd->new_attr = pmd_validate_mode(pmd, ((struct pm_attach_reply *)msg)->mode, &pmd->new_flags);
		pmd->pmm_flags = ((struct pm_attach_reply *)msg)->pmm_flags;
	}
	if (pmd->new_attr == NULL)
		pmd_confirm(pmd, EINVAL);
	__asm__ volatile ("" : : "r" (event));
	return 0;
}
