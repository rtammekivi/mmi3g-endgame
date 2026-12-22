#include <errno.h>
#include <string.h>
#include <sys/iofunc.h>
#include <sys/iomsg.h>
#include <sys/resmgr.h>
#include "file_attr.h"
#include "mc_log.h"

file_attr_t *isodd_open(const char *path, int sflag, file_attr_t *dir, int *err) __asm__("FUN_0804f600");
int io_open(resmgr_context_t *ctp, io_open_t *msg, file_attr_t *handle, void *extra) __asm__("FUN_08050120");

int io_open(resmgr_context_t *ctp, io_open_t *msg, file_attr_t *handle, void *extra)
{
    int ret = 0;
    char *path;
    file_attr_t *attr;

    MC_DEBUG(2, 0x300, "- io_open\t\"%s\"\tioflag\t%04o\n,\tpid\t% 8d, tid\t% 8d\n", msg->connect.path, msg->connect.ioflag,
             ctp->info.pid, ctp->info.tid);
    MC_DEBUG(3, 0x200, "\t\t\t0x%08x\n", handle);
    if (msg->connect.subtype > 2 || msg->connect.extra_type != 0)
        return ENOENT;
    if (msg->connect.path == NULL) {
        mc_print(0, "path is NULL in open");
        return EINVAL;
    }
    path = msg->connect.path;
    attr = isodd_open(path, msg->connect.sflag, handle, &ret);
    if (attr == NULL) {
        mc_print(0, "isodd_open \"%s\" failed: %s\n", path, strerror(ret));
        return ret;
    }
    if ((attr->attr.inode & 0x44000000) && attr->f5c < 0)
        return EPERM;
    ret = iofunc_open_default(ctp, msg, &attr->attr, extra);
    if (ret != 0)
        mc_print(0, "iofunc_open_default \"%s\" failed %s\n", path, strerror(ret));
    MC_DEBUG(2, 0x300, "- io_open\tmode %04o\n", attr->attr.mode);
    iofunc_attr_unlock(&attr->attr);
    return ret;
}
