#include <errno.h>
#include <string.h>
#include <sys/iofunc.h>
#include "device.h"
#include "hblog.h"
#include "sysregs.h"

int io_open(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra)
{
    device_t *dev;

    if (*msg->connect.path == 0) {
        if (verbose > 2)
            hb_error("in io_open, base path access [PID=%d;TID=%d]", ctp->info.pid, ctp->info.tid);
    } else {
        if (verbose > 2)
            hb_error("in io_open, access to %s  [PID=%d;TID=%d]", msg->connect.path, ctp->info.pid, ctp->info.tid);
        handle = NULL;
        for (dev = devices; dev != NULL; dev = dev->next) {
            if (strcmp(msg->connect.path, dev->name) == 0 && dev->visible == VISIBLE_YES) {
                handle = (RESMGR_HANDLE_T *)dev->attr;
                if (verbose > 2)
                    hb_error("in io_open, device found [PID=%d;TID=%d]", ctp->info.pid, ctp->info.tid);
                break;
            }
        }
    }
    if (handle != NULL)
        return iofunc_open_default(ctp, msg, handle, extra);
    if (verbose > 2)
        hb_error("in io_open, not found [PID=%d;TID=%d]", ctp->info.pid, ctp->info.tid);
    return ENOENT;
}
