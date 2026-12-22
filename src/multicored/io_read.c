#include <errno.h>
#include <pthread.h>
#include <sys/iofunc.h>
#include <sys/iomsg.h>
#include <sys/resmgr.h>
#include <sys/stat.h>
#include <unistd.h>
#include "buffer_ocb.h"
#include "conn.h"
#include "file_attr.h"
#include "mc_log.h"
#include "sbuff.h"

#define min(a, b) ((a) <= (b) ? (a) : (b))

extern char multicored_version[] __asm__("d_080602cc");

buffer_t *check_for_rdbuff(file_attr_t *attr, int create) __asm__("FUN_08052440");
int io_read(resmgr_context_t *ctp, io_read_t *msg, buffer_ocb_t *ocb) __asm__("FUN_08052c00");

int io_read(resmgr_context_t *ctp, io_read_t *msg, buffer_ocb_t *ocb)
{
    int nbytes = 0;
    int nonblock = 0;
    conn_t *conn = ocb->attr->conn;
    unsigned char *level;
    buffer_t *cur;
    buffer_t *next;
    int count;
    int ret;

    MC_DEBUG(2, 0x100, "  io_read\t\"%s\"\t%08x %04d bytes, pid %d, mode %04o\n", ocb->attr->name,
             (int)ocb->attr->attr.inode, msg->i.nbytes, ctp->info.pid, ocb->attr->attr.mode);
    if (!(ocb->attr->attr.mode & (S_IRUSR | S_IRGRP | S_IROTH)))
        return EPERM;
    ret = iofunc_read_verify(ctp, msg, (iofunc_ocb_t *)ocb, &nonblock);
    if (ret != 0) {
        mc_print(0, "read access denied\n");
        return ret;
    }
    if (ocb->attr->attr.mode & S_IFDIR) {
        MC_DEBUG(3, 0x100, "\tis a directory\n");
        count = attr_list_count(ocb->attr);
        if (count > ocb->offset) {
            if (check_for_rdbuff(ocb->attr, 1) != NULL)
                ocb->f2c = ocb->attr->buffer;
            nbytes = min(ocb->f2c->size - ocb->f2c->used, msg->i.nbytes);
            attr_list_read(ocb->attr, ocb->f2c->data + ocb->f2c->used, &nbytes, count, &ocb->offset);
            ocb->f2c->used = 0;
        }
        MC_DEBUG(3, 0x100, "nbytes %d\n", nbytes);
        if (nbytes > 0)
            SETIOV(ctp->iov, ocb->f2c->data, nbytes);
        _IO_SET_READ_NBYTES(ctp, nbytes);
        return _RESMGR_NPARTS(1);
    }
    MC_DEBUG(3, 0x100, "\tio_read\tnonblock %08x, ioflag %08x, xtype %08x\n", nonblock, ocb->ioflag, msg->i.xtype);
    if (ocb->attr->attr.inode == conn->fc0) {
        MC_DEBUG(0, 0x100, "debuglevel request\n");
        if (ocb->offset <= 0 || conn->multicons->level != ocb->level) {
            ocb->offset += 1;
            level = &conn->multicons->level;
            SETIOV(ctp->iov, level, 1);
            ocb->level = conn->multicons->level;
            _IO_SET_READ_NBYTES(ctp, 1);
            return _RESMGR_NPARTS(1);
        }
    } else if (ocb->attr->attr.inode == conn->fbc) {
        nbytes = 0;
        if (ocb->offset <= 1)
            nbytes = 2;
        MC_DEBUG(0, 0x100, "version request\n");
        SETIOV(ctp->iov, multicored_version, nbytes);
        ocb->offset += 2;
        _IO_SET_READ_NBYTES(ctp, nbytes);
        return _RESMGR_NPARTS(1);
    } else {
        if (ocb->attr->name[0] == '.' && ocb->attr->name[1] == '\0')
            return ENOSYS;
        if (msg->i.nbytes > 0) {
            pthread_mutex_lock(conn->buffers->in_mutex);
            if (check_for_rdbuff(ocb->attr, 0) != NULL)
                ocb->f2c = ocb->attr->buffer;
            if (ocb->f2c != NULL) {
                pthread_mutex_lock(&ocb->f2c->mutex);
                for (;;) {
                    cur = ocb->f2c;
                    if (cur->f10 >= cur->used) {
                        next = cur->link;
                        if (cur != next) {
                            sbuff_remove(conn->multicons, (sbuff_list_t *)conn->buffers->in_mutex, cur);
                            sbuff_free(ocb->f2c);
                            ocb->attr->buffer = next;
                            ocb->f2c = next;
                            pthread_mutex_lock(&next->mutex);
                            ocb->offset = 0;
                            continue;
                        }
                        break;
                    }
                    nbytes = min(cur->used - cur->f10, msg->i.nbytes);
                    SETIOV(ctp->iov, cur->data + cur->f10, nbytes);
                    cur->f10 += nbytes;
                    pthread_mutex_unlock(&cur->mutex);
                    goto unlock;
                }
                cur->used = 0;
                cur->f10 = 0;
                pthread_mutex_unlock(&cur->mutex);
                pthread_mutex_unlock(conn->buffers->in_mutex);
                nbytes = 0;
            }
unlock:
            pthread_mutex_unlock(conn->buffers->in_mutex);
        }
        if (nbytes != 0) {
            MC_DEBUG(0, 0x100, "\tio_read\treturns %d\n", nbytes);
            _IO_SET_READ_NBYTES(ctp, nbytes);
            return _RESMGR_NPARTS(1);
        }
    }
    if (nonblock)
        return EAGAIN;
    MC_DEBUG(3, 0x100, "\tio_read\t(BLOCKING), rcvid %d\n", ctp->rcvid);
    ocb->reply->f0 = 1;
    ocb->reply->blocked = msg->i.nbytes;
    ocb->reply->rcvid = ctp->rcvid;
    MC_DEBUG(3, 0x100, "\tio_read\treturn _RESMGR_NOREPLY\n");
    return _RESMGR_NOREPLY;
}
