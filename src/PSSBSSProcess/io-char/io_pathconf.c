/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include <unistd.h>
#include "iochar.h"

int io_pathconf(resmgr_context_t *ctp, io_pathconf_t *msg, RESMGR_OCB_T *ocb)
{
	int status = EOK;

	switch (msg->i.name) {
	case _PC_MAX_CANON:
		_RESMGR_STATUS(ctp, ocb->attr->cbuf.size);
		break;
	case _PC_MAX_INPUT:
		_RESMGR_STATUS(ctp, ocb->attr->ibuf.size);
		break;
	case _PC_VDISABLE:
		_RESMGR_STATUS(ctp, 0);
		break;
	default:
		status = iofunc_pathconf_default(ctp, msg, ocb);
		if (status == _RESMGR_DEFAULT)
			status = EINVAL;
		break;
	}
	return status;
}
