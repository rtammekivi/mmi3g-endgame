#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/neutrino.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include <sys/slog.h>
#include "srv-starter.h"

extern struct resmgr *resmgr __asm__("d_0804e438");

void resmgr_interfaceAvail(void)
{
    MsgSendPulse(resmgr->coid, -1, resmgr->ifAvailCode, 0);
}

void resmgr_packageChanged(int package)
{
    resmgr->changedPackage = package;
    MsgSendPulse(resmgr->coid, -1, resmgr->pkgChangedCode, 0);
}

void resmgr_start(struct starter_info *info)
{
    struct resmgr *disp;

    if (info != NULL) {
        disp = &info->resmgr;
        disp->ctp = dispatch_context_alloc(disp->dpp);
        while (startmgr_running()) {
            if ((disp->ctp = dispatch_block(disp->ctp)) != NULL) {
                dispatch_handler(disp->ctp);
            } else {
                utils_error(_SLOG_ERROR, "resmgr dispatch_block failed: %s", strerror(errno));
            }
        }
    }
}
