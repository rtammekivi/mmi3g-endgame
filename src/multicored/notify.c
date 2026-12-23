#include <errno.h>
#include <pthread.h>
#include <signal.h>
#include <string.h>
#include <sys/iofunc.h>
#include <sys/neutrino.h>
#include <sys/resmgr.h>
#include "buffer_ocb.h"
#include "mc_log.h"
#include "sbuff.h"

buffer_t *check_for_rdbuff(file_attr_t *attr, int create) __asm__("FUN_08052440");
int io_notify(resmgr_context_t *ctp, io_notify_t *msg, buffer_ocb_t *ocb) __asm__("FUN_08052640");
int reply_blocked(buffer_ocb_t *ocb) __asm__("FUN_08053280");
int notify_channel(conn_t *conn, int channel, buffer_ocb_t *ocb) __asm__("FUN_08053600");
int io_unblock(resmgr_context_t *ctp, io_pulse_t *msg, buffer_ocb_t *ocb) __asm__("FUN_08053860");
int io_close_ocb(resmgr_context_t *ctp, void *reserved, buffer_ocb_t *ocb) __asm__("FUN_08053a20");
int line_buffer_flush(conn_t *conn, int pid) __asm__("FUN_08045940");
multifile_t *multifile_init(multifile_t *mf) __asm__("FUN_080477c0");

buffer_t *check_for_rdbuff(file_attr_t *attr, int create)
{
    conn_t *conn;
    int channel;

    if (attr == NULL) {
        MC_DEBUG(2, 0x1000, "check_for_rdBuff: NULL == attr\n");
        return NULL;
    }
    conn = attr->conn;
    if (attr->buffer == NULL) {
        if (create) {
            channel = attr->attr.inode;
        } else {
            if ((attr->f60 & 0xff000000) == 0x44000000)
                channel = attr->f60;
            else
                channel = attr->f60 & 0xff000000;
        }
        attr->buffer = sbuff_list_find_by_channel((sbuff_list_t *)conn->buffers->in_mutex, channel);
        if (attr->buffer == NULL) {
            if (create) {
            attr->buffer = sbuff_init(NULL, 0x400);
            if (attr->buffer == NULL) {
                MC_DEBUG(0, 0x2000, "check_for_rdBuff: no rd buffer, total failure\n");
                return NULL;
            }
            attr->buffer->channel = channel;
            MC_DEBUG(2, 0x2000, "check_for_rdBuff: created buffer for chid %08x '%c'\n", channel, channel >> 24);
            pthread_mutex_lock(&attr->buffer->mutex);
            if (rdbufflist_push(conn, NULL, attr->buffer) == NULL)
                mc_print(0, "check_for_rdBuff: failed to push file_attr->rdbuff to list\n");
            pthread_mutex_unlock(&attr->buffer->mutex);
            }
        }
        MC_DEBUG(2, 0x2000, "check_for_rdBuff: %08x, chid %08x\n", attr->buffer, channel);
    }
    return attr->buffer;
}

int io_notify(resmgr_context_t *ctp, io_notify_t *msg, buffer_ocb_t *ocb)
{
    int trig = 0;
    int ret = 0;
    int armed = 0;
    int blocks = 0;
    conn_t *conn = ocb->attr->conn;

    MC_DEBUG(2, 0x100, "  io_notify\n\"%s\"\t%08x PID\t%08d, TID\t%08d\n", ocb->attr->name, (int)ocb->attr->attr.inode,
             ctp->info.pid, ctp->info.tid);
    ocb->pid = ctp->info.pid;
    if (ocb->attr->attr.inode == conn->fc0) {
        if (conn->multicons->level != ocb->level) {
            MC_DEBUG(2, 0x400, "\tcurrent dbglvl %2d, ocb dbglvl %2d\n", conn->multicons->level, ocb->level);
            trig = _NOTIFY_COND_INPUT;
        }
    } else {
        if (conn->flags & 10)
            trig = _NOTIFY_COND_OUTPUT;
        if (check_for_rdbuff(ocb->attr, 0) != NULL && attr_list_fsize(ocb->attr, &blocks) > 0)
            trig = _NOTIFY_COND_INPUT;
    }
    ret = iofunc_notify(ctp, msg, ocb->notify, trig, NULL, &armed);
    if (ocb->f2c != NULL) {
        MC_DEBUG(2, 0x400, "ocb->notify[%d].cnt : %d\tlist : 0x%p\n", 0, ocb->notify[0].cnt, ocb->notify[0].list);
        MC_DEBUG(2, 0x400, "ocb->notify[%d].cnt : %d\tlist : 0x%p\n", 1, ocb->notify[1].cnt, ocb->notify[1].list);
        MC_DEBUG(2, 0x400, "ocb->notify[%d].cnt : %d\tlist : 0x%p\n", 2, ocb->notify[2].cnt, ocb->notify[2].list);
        MC_DEBUG(2, 0x400, "resmgr armed: %1d, trig %08x, bytes %04d\n", armed, trig, ocb->f2c->used);
    }
    return ret;
}

int notify_channel(conn_t *filter, int channel, buffer_ocb_t *ocb)
{
    buffer_ocb_t *cur = ocb;
    conn_t *conn;
    int err;

    if (channel == 0)
        return 0;
    conn = filter;
    if (ocb == NULL) {
        buffer_ocb_lock();
        cur = buffer_ocbs;
    } else if (conn == NULL) {
        conn = ocb->attr->conn;
    }
    while (cur != NULL) {
        if (cur->attr != NULL && channel == (cur->attr->attr.inode & channel) && cur->attr->conn == conn) {
            if (conn->fc0 == channel) {
                cur->offset = 0;
                if ((cur->notify_flags & 1) && cur->notify_signal != 0) {
                    MC_DEBUG(0, 0x400, "notify_channel\tpid %d, tid %d\n", cur->pid, cur->tid);
                    err = SignalKill_r(0, cur->pid, cur->tid, cur->notify_signal, -1, conn->multicons->level);
                    if (err != 0)
                        MC_DEBUG(0, 0x400, "notify_channel\tSignalKill %d FAILED (%s), pid %d, tid %d\n",
                                 cur->notify_signal, strerror(err), cur->pid, cur->tid);
                    cur = cur->next;
                    continue;
                }
            }
            MC_DEBUG(0, 0x400, "notify_channel\tino %08x, ioflag %08x, %08x\n", (int)cur->attr->attr.inode,
                     cur->ioflag, cur->ioflag & 0x80);
            if (cur->reply->f0 != 0) {
                reply_blocked(cur);
            } else if (cur->ioflag & 0x80) {
                iofunc_notify_trigger(cur->notify, 2, 0);
                iofunc_notify_trigger(cur->notify, 1, 1);
            }
        }
        if (ocb != NULL)
            break;
        cur = cur->next;
    }
    if (ocb == NULL)
        buffer_ocb_unlock();
    return 0;
}

int io_unblock(resmgr_context_t *ctp, io_pulse_t *msg, buffer_ocb_t *ocb)
{
    int status = 0;

    MC_DEBUG(3, 0x100, "  io_unblock\t\"%s\"\n", ocb->attr->name);
    status = iofunc_unblock_default(ctp, msg, (iofunc_ocb_t *)ocb);
    if (status != _RESMGR_DEFAULT)
        return status;
    if (ocb->reply->blocked > 0) {
        MC_DEBUG(0, 0x400, "io_unblock: rcvid %d\n", ocb->reply->rcvid);
        if (MsgReply(ocb->reply->rcvid, 0, &status, 0) < 0)
            MC_DEBUG(0, 0x100, "io_unblock: %s\n", strerror(errno));
        ocb->reply->rcvid = 0;
        ocb->reply->blocked = 0;
    } else {
        notify_channel(NULL, ocb->attr->attr.inode, ocb);
    }
    return status;
}

int io_close_ocb(resmgr_context_t *ctp, void *reserved, buffer_ocb_t *ocb)
{
    int channel = ocb->attr->attr.inode;
    conn_t *conn = ocb->attr->conn;
    iofunc_attr_t *attr;
    int err;
    int ret;

    if ((ocb->attr->attr.inode & 0xff000000) == 0x44000000)
        line_buffer_flush(conn, ctp->info.pid);
    notify_channel(conn, channel, ocb);
    err = attr_list_lock((file_conn_t *)conn);
    if (err != 0)
        return err;
    MC_DEBUG(2, 0x200, "\tio_close_ocb\t\"%s\"\n", ocb->attr->name);
    if (ocb->attr->attr.inode == conn->fc4)
        multifile_init(conn->multifile);
    iofunc_notify_remove(ctp, ocb->notify);
    attr = &ocb->attr->attr;
    iofunc_attr_lock(attr);
    ret = iofunc_ocb_detach(ctp, (iofunc_ocb_t *)ocb);
    if (attr->mount != NULL && attr->mount->funcs != NULL && attr->mount->funcs->nfuncs >= 2) {
        if (attr->mount->funcs->ocb_free != NULL)
            attr->mount->funcs->ocb_free((iofunc_ocb_t *)ocb);
        else
            iofunc_ocb_free((iofunc_ocb_t *)ocb);
    } else {
        iofunc_ocb_free((iofunc_ocb_t *)ocb);
    }
    iofunc_attr_unlock(attr);
    attr_list_unlock((file_conn_t *)conn);
    return ret;
}
