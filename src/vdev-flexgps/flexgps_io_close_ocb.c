#include "flexgps.h"
#include "flexgps_resmgr.h"

int flexgps_io_close_ocb(resmgr_context_t *ctp, void *reserved, iofunc_ocb_t *ocb)
{
    int ret;

    DbgLvlOut(DbgFd, DbgLvlInfo, "%s: io_close_ocb received (PID %d,TID %d)\n", __progname, ctp->info.pid,
              ctp->info.tid);
    ret = iofunc_close_ocb_default(ctp, reserved, ocb);
    if (ret == 0) {
        flexgps_open_pid = 0;
        flexgps_open_tid = 0;
    }
    return ret;
}
