#include <dirent.h>
#include <errno.h>
#include <process.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/iofunc.h>
#include <sys/neutrino.h>
#include <sys/stat.h>
#include "device.h"
#include "hblog.h"
#include "sysregs.h"

int io_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
    int ret;
    size_t len;
    iofunc_attr_t *attr;
    int nbytes;
    char *buffer;
    char *p;
    device_t *dev;
    uint32_t value;
    int i;
    int n;
    off64_t off;
    uint32_t offset;
    int size;
    int used = 0;
    int namelen;
    struct dirent *dir;

    if (verbose > 6)
        hb_error("in io_read, offset= %lld, requested bytes= %d [PID=%d;TID=%d]", ocb->offset, msg->i.nbytes,
                 ctp->info.pid, ctp->info.tid);
    len = 0;
    ret = iofunc_read_verify(ctp, msg, ocb, NULL);
    if (ret != EOK)
        return ret;
    if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE)
        return ENOSYS;
    attr = ocb->attr;
    nbytes = msg->i.nbytes;
    buffer = malloc(nbytes);
    if (buffer == NULL)
        return ENOMEM;
    if (S_ISDIR(attr->mode)) {
        off = ocb->offset;
        if (ocb->offset > num_devices) {
            hb_error("Offset behind last device in io_read: %d (found:%d) [PID=%d;TID=%d]", ocb->offset, num_devices,
                     ctp->info.pid, ctp->info.tid);
            free(buffer);
            return EINVAL;
        }
        dev = devices;
        dir = (struct dirent *)buffer;
        i = 0;
        while (dev != NULL) {
            if (dev->visible == VISIBLE_YES) {
                if (i == off)
                    break;
                i++;
            }
            dev = dev->next;
        }
        while (dev != NULL) {
            if (dev->visible == VISIBLE_YES) {
                namelen = strlen(dev->name);
                size = offsetof(struct dirent, d_name) + namelen + 1;
                size = size & 3 ? (size | 3) + 1 : size;
                if (used + size > nbytes) {
                    if (MsgReply(ctp->rcvid, used, buffer, used) == -1) {
                        hb_error("MsgReply dir failed during io_read: %s [PID=%d;TID=%d]", strerror(errno),
                                 ctp->info.pid, ctp->info.tid);
                        free(buffer);
                        return ENOSYS;
                    }
                    attr->flags |= IOFUNC_ATTR_MTIME | IOFUNC_ATTR_CTIME;
                    free(buffer);
                    return _RESMGR_NOREPLY;
                }
                dir->d_ino = dev->attr->inode;
                dir->d_offset = ocb->offset;
                dir->d_reclen = size;
                dir->d_namelen = namelen;
                strcpy(dir->d_name, dev->name);
                dir = (struct dirent *)((char *)dir + size);
                off = ocb->offset + 1;
                ocb->offset = off;
                used += size;
            }
            dev = dev->next;
        }
        if (MsgReply(ctp->rcvid, used, buffer, used) == -1) {
            hb_error("MsgReply dir failed during io_read: %s [PID=%d;TID=%d]", strerror(errno), ctp->info.pid,
                     ctp->info.tid);
            free(buffer);
            return ENOSYS;
        }
    } else if (S_ISNAM(attr->mode)) {
        dev = ((device_attr_t *)attr)->dev;
        if (dev == NULL) {
            hb_error("Read to root invalid [PID=%d;TID=%d]", ctp->info.pid, ctp->info.tid);
            free(buffer);
            return ENOSYS;
        }
        if (dev->devctl != NULL) {
            len = msg->i.nbytes;
            offset = ocb->offset;
            value = dev->devctl(dev, 0, 0, (int *)&len, buffer, offset);
            ocb->offset += len;
        } else if (nbytes <= 4) {
            value = device_get(dev, (int *)&len, 0);
            if (nbytes != len) {
                hb_error("Binary read to <%s> req=%d len=%d [PID=%d;TID=%d]", dev->name, nbytes, len, ctp->info.pid,
                         ctp->info.tid);
                free(buffer);
                return EINVAL;
            }
            p = buffer;
            for (n = 0; n < nbytes; n++) {
                *p++ = value;
                value >>= 8;
            }
        } else if (ocb->offset == 0) {
            value = device_get(dev, (int *)&len, 0);
            len = snprintf(buffer, msg->i.nbytes - 1, "0x%08X\n", value);
            buffer[len] = 0;
            len++;
            off = ocb->offset + len;
            ocb->offset = off;
        } else {
            value = 0;
            len = 0;
        }
        if (verbose > 2)
            hb_error("in io_read, Device= '%s', ReadVal= 0x%08X, nbytes %d [PID=%d;TID=%d]", dev->name, value, len,
                     ctp->info.pid, ctp->info.tid);
        if ((int)len > msg->i.nbytes) {
            hb_error("io_read, Not enough memory to return result [%d bytes], pid=%d [PID=%d;TID=%d]", len, getpid(),
                     ctp->info.pid, ctp->info.tid);
            free(buffer);
            return ENOMEM;
        }
        if (MsgReply(ctp->rcvid, len, buffer, len) == -1) {
            hb_error("MsgReply failed during io_read: %s [PID=%d;TID=%d]", strerror(errno), ctp->info.pid,
                     ctp->info.tid);
            free(buffer);
            return ENOSYS;
        }
    } else {
        hb_error("Unknown read device type [PID=%d;TID=%d]", ctp->info.pid, ctp->info.tid);
        free(buffer);
        return ENOSYS;
    }
    if (msg->i.nbytes > 0)
        attr->flags |= IOFUNC_ATTR_ATIME;
    free(buffer);
    return _RESMGR_NOREPLY;
}
