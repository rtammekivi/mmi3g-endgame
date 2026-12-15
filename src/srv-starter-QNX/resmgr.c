#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/neutrino.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include <sys/slog.h>
#include "srv-starter.h"

struct resmgr_info {
    char pad00[12];
    int coid;
    int ifAvailCode;
    int pkgChangedCode;
    int changedPackage;
    char pad1c[84];
    struct dispatch_info {
        dispatch_t *dpp;
        dispatch_context_t *ctp;
    } disp;
};

extern struct resmgr_info *resmgr_info __asm__("d_0804e438");

int srv_running(void) __asm__("FUN_08045034");

void resmgr_interfaceAvail(void)
{
    MsgSendPulse(resmgr_info->coid, -1, resmgr_info->ifAvailCode, 0);
}

void resmgr_packageChanged(int package)
{
    resmgr_info->changedPackage = package;
    MsgSendPulse(resmgr_info->coid, -1, resmgr_info->pkgChangedCode, 0);
}

void resmgr_start(struct resmgr_info *info)
{
    struct dispatch_info *disp;

    if (info != NULL) {
        disp = &info->disp;
        disp->ctp = dispatch_context_alloc(disp->dpp);
        while (srv_running()) {
            if ((disp->ctp = dispatch_block(disp->ctp)) != NULL) {
                dispatch_handler(disp->ctp);
            } else {
                utils_error(_SLOG_ERROR, "resmgr dispatch_block failed: %s", strerror(errno));
            }
        }
    }
}
