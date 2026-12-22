#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <sys/dcmd_chr.h>
#include <sys/iofunc.h>
#include <unistd.h>
#include <sys/uio.h>
#include <sys/neutrino.h>
#include <sys/stat.h>
#include "dcmd_sysregs.h"
#include "device.h"
#include "hblog.h"
#include "sysregs.h"

int io_devctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
    int ret;
    int nbytes;
    iofunc_attr_t *attr;
    device_t *dev;
    uint32_t *data;
    uint32_t value;
    uint16_t nbits;

    if (verbose > 6)
        hb_warning("io_devctl start cmd = 0x%x [PID=%d;TID=%d]", msg->i.dcmd, ctp->info.pid, ctp->info.tid);
    ret = iofunc_devctl_default(ctp, msg, ocb);
    if (ret != _RESMGR_DEFAULT)
        return ret;
    attr = ocb->attr;
    nbytes = 0;
    ret = 0;
    if (S_ISDIR(attr->mode)) {
        hb_warning("io_devctl to directory entry [PID=%d;TID=%d]", ctp->info.pid, ctp->info.tid);
        ret = ENOSYS;
        return ret;
    }
    if (!S_ISNAM(attr->mode)) {
        hb_error("Unknown devctl device type [PID=%d;TID=%d]", ctp->info.pid, ctp->info.tid);
        ret = ENOSYS;
        return ret;
    }
    dev = ((device_attr_t *)attr)->dev;
    if (dev == NULL) {
        hb_error("Devctl to root invalid [PID=%d;TID=%d]", ctp->info.pid, ctp->info.tid);
        ret = ENOSYS;
        return ret;
    }
    if (dev->devctl != NULL) {
        hb_error("devctl to dll function invalid [PID=%d;TID=%d]", ctp->info.pid, ctp->info.tid);
        ret = ENXIO;
        return ret;
    }
    data = _DEVCTL_DATA(msg->i);
    switch ((uint32_t)msg->i.dcmd) {
    case DCMD_SYSREGS_READ:
        *data = device_get(dev, NULL, 0);
        nbytes = 4;
        break;
    case DCMD_SYSREGS_WRITE:
        value = *data;
        nbits = 0;
        while (value) {
            nbits++;
            value >>= 1;
        }
        if (nbits > dev->bits) {
            if (verbose > 0)
                hb_error("Numbits too big on device <%s> %d <-> %d [PID=%d;TID=%d]", dev->name, nbits, dev->bits,
                         ctp->info.pid, ctp->info.tid);
            ret = EINVAL;
            return ret;
        }
        device_set(dev, *data, NULL, 0);
        break;
    case DCMD_SYSREGS_WRITE_READ:
        value = *data;
        nbits = 0;
        while (value) {
            nbits++;
            value >>= 1;
        }
        if (nbits > dev->bits) {
            if (verbose > 0)
                hb_error("Numbits too big on device <%s> %d <-> %d [PID=%d;TID=%d]", dev->name, nbits, dev->bits,
                         ctp->info.pid, ctp->info.tid);
            ret = EINVAL;
            return ret;
        }
        *data = device_set(dev, *data, NULL, 0);
        nbytes = 4;
        break;
    case DCMD_CHR_ISATTY:
        ret = ENOTTY;
        break;
    default:
        hb_error("Unknown devctl 0x%x on device <%s> [PID=%d;TID=%d]", msg->i.dcmd, dev->name, ctp->info.pid,
                 ctp->info.tid);
        return ENOSYS;
    }
    if (ret != 0)
        return ret;
    memset(&msg->o, 0, sizeof(msg->o));
    msg->o.ret_val = ret;
    msg->o.nbytes = nbytes;
    if (nbytes > 0) {
        attr->flags |= IOFUNC_ATTR_MTIME | IOFUNC_ATTR_CTIME;
        if (msg->o.nbytes > 0)
            attr->flags |= IOFUNC_ATTR_ATIME;
    }
    return _RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + nbytes);
}
