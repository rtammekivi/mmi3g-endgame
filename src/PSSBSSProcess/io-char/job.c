/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include <signal.h>
#include <sys/procmgr.h>
#include "iochar.h"

int job(resmgr_context_t *ctp, TTYDEV *dev, struct _client_info *info, int signo)
{
	struct _client_info buff;

	switch (signo) {
	case SIGTTIN:
	case SIGTTOU:
		if (info == NULL) {
			if (ConnectClientInfo(ctp->info.scoid, info = &buff, 0) == -1)
				return errno;
		}
		if (info->sid == dev->huppid && (info->flags & _NTO_CI_BKGND_PGRP)) {
			if (procmgr_session(ctp->info.nd, ctp->info.pid, signo, PROCMGR_SESSION_SIGNAL_PID) == -1)
				return errno;
			return ERESTART;
		}
		break;
	case SIGINT:
	case SIGQUIT:
	case SIGTSTP:
	case SIGWINCH:
		if (dev->huppid && procmgr_session(ctp->info.nd, dev->huppid, signo, PROCMGR_SESSION_SIGNAL_PGRP) == -1)
			return errno;
		return EOK;
	case SIGHUP:
		if (dev->huppid && procmgr_session(ctp->info.nd, dev->huppid, signo, PROCMGR_SESSION_SIGNAL_LEADER) == -1)
			return errno;
		break;
	}
	return EOK;
}
