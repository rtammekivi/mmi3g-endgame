#include <errno.h>
#include "flexgps.h"
#include "flexgps_resmgr.h"

int flexgps_io_open(resmgr_context_t *ctp, io_open_t *msg, iofunc_attr_t *attr, void *extra)
{
    DbgLvlOut(DbgFd, DbgLvlInfo, "%s: io-open received (PID %d,TID %d)\n", __progname, ctp->info.pid, ctp->info.tid);
    if (flexgps_open_pid == 0) {
        flexgps_open_pid = ctp->info.pid;
        flexgps_open_tid = ctp->info.tid;
    }
    if (attr->count != 0) {
        if (msg->connect.ioflag == 2) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "Driver device is already opened, try to open an other driver device\n");
            return EAGAIN;
        }
        DbgLvlOut(DbgFd, DbgLvlInfo + 3,
              "%s: ERROR Pid %d Tid %d tries to open dev - device still %d used by Pid %d Tid %d\n", __progname,
              ctp->info.pid, ctp->info.tid, attr->count, flexgps_open_pid, flexgps_open_tid);
        return EAGAIN;
    }
    return iofunc_open_default(ctp, msg, attr, extra);
}
