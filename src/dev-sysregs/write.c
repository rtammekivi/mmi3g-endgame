#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/iofunc.h>
#include <sys/stat.h>
#include "device.h"
#include "hblog.h"
#include "sysregs.h"

int io_write(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb)
{
    int ret;
    int len;
    int nbytes;
    char *buffer;
    char *p;
    int i;
    int n;
    iofunc_attr_t *attr;
    device_t *dev;
    uint32_t value;
    uint32_t rest;
    uint16_t nbits;
    uint32_t offset;

    if (verbose > 6)
        hb_warning("io_write start [PID=%d;TID=%d]", ctp->info.pid, ctp->info.tid);
    len = 0;
    nbytes = msg->i.nbytes;
    buffer = malloc(nbytes);
    if (buffer == NULL)
        return ENOMEM;
    ret = iofunc_write_verify(ctp, msg, ocb, NULL);
    if (ret != EOK) {
        free(buffer);
        return ret;
    }
    if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE) {
        free(buffer);
        return ENOSYS;
    }
    attr = ocb->attr;
    if (S_ISDIR(attr->mode)) {
        hb_warning("io_write to directory entry [PID=%d;TID=%d]", ctp->info.pid, ctp->info.tid);
        free(buffer);
        return ENOSYS;
    }
    if (!S_ISNAM(attr->mode)) {
        hb_error("Unknown write device type [PID=%d;TID=%d]", ctp->info.pid, ctp->info.tid);
        free(buffer);
        return ENOSYS;
    }
    value = 0;
    if (resmgr_msgread(ctp, buffer, nbytes, sizeof(msg->i)) == -1)
        hb_error("resmgr_read failed during io_write: %s [PID=%d;TID=%d]", strerror(errno), ctp->info.pid,
                 ctp->info.tid);
    dev = ((device_attr_t *)attr)->dev;
    if (dev->devctl != NULL) {
        offset = ocb->offset;
        value = dev->devctl(dev, 1, 0, &len, NULL, offset);
    } else if (nbytes <= 4) {
        p = buffer;
        for (n = 0; n < nbytes; n++)
            value |= (uint8_t)*p++ << (n * 8);
        len = nbytes;
        value = device_set(dev, value, &len, 0);
        if (nbytes != len) {
            hb_error("Binary write <%s> req=%d len=%d [PID=%d;TID=%d]", dev->name, nbytes, len, ctp->info.pid,
                     ctp->info.tid);
            free(buffer);
            return EINVAL;
        }
    } else {
        p = buffer;
        i = 0;
        while (*p == ' ' && i < nbytes) {
            p++;
            i++;
        }
        value = strtoul(p, NULL, 0);
        rest = value;
        nbits = 0;
        while (rest) {
            nbits++;
            rest >>= 1;
        }
        if (nbits > dev->bits) {
            if (verbose > 0)
                hb_error("Numbits too big %d <-> %d [PID=%d;TID=%d]", nbits, dev->bits, ctp->info.pid, ctp->info.tid);
            free(buffer);
            return EINVAL;
        }
        device_set(dev, value, NULL, 0);
    }
    if (verbose > 2)
        hb_warning("io_write, Device= '%s', WriteVal= 0x%08X, nbytes %d [PID=%d;TID=%d]", dev->name, value, len,
                   ctp->info.pid, ctp->info.tid);
    if (len == 0) {
        free(buffer);
        return ENXIO;
    }
    _IO_SET_WRITE_NBYTES(ctp, msg->i.nbytes);
    if (msg->i.nbytes > 0)
        attr->flags |= IOFUNC_ATTR_MTIME | IOFUNC_ATTR_CTIME;
    free(buffer);
    return EOK;
}
