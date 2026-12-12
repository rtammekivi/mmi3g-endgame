#include <stdlib.h>
#include "flexgps.h"
#include "flexgps_resmgr.h"

void *flexgps_ocb_calloc(resmgr_context_t *ctp, iofunc_attr_t *attr)
{
    DbgLvlOut(DbgFd, DbgLvlInfo, "%s: flexgps_ocb_calloc received (PID %d,TID %d)\n", __progname, ctp->info.pid,
              ctp->info.tid);
    return calloc(1, 24);
}
