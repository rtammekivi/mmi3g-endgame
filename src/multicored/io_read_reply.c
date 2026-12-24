#include <errno.h>
#include <pthread.h>
#include <string.h>
#include <sys/neutrino.h>
#include "buffer_ocb.h"
#include "conn.h"
#include "file_attr.h"
#include "mc_log.h"
#include "sbuff.h"

buffer_t *check_for_rdbuff(file_attr_t *attr, int create) __asm__("FUN_08052440");
int io_read_prepare_reply(buffer_ocb_t *ocb) __asm__("FUN_08053280");

int io_read_prepare_reply(buffer_ocb_t *ocb)
{
    int nbytes = 0;
    conn_t *conn = ocb->attr->conn;
    buffer_t *next;

    MC_DEBUG(0, 0x400, "io_read_prepare_reply: chid %08x, rcvid %d, nbytes %d\n", ocb->attr->f60, ocb->reply->rcvid,
             ocb->reply->blocked);
    if (ocb->reply->blocked > 0) {
        if (conn->fc0 == ocb->attr->f60) {
            if (MsgReply(ocb->reply->rcvid, 1, &conn->multicons->level, 1) < 0) {
                MC_DEBUG(0, 0x100, "io_read_prepare_reply: %s\n", strerror(errno));
                return -1;
            }
            ocb->level = conn->multicons->level;
            ocb->offset++;
            return 0;
        }
        pthread_mutex_lock(conn->buffers->in_mutex);
        if (check_for_rdbuff(ocb->attr, 0) != NULL)
            ocb->f2c = ocb->attr->buffer;
        if (ocb->f2c != NULL) {
            pthread_mutex_lock(&ocb->f2c->mutex);
            while (1) {
                if (ocb->f2c->f10 >= ocb->f2c->used) {
                    next = ocb->f2c->link;
                    if (next == ocb->f2c) {
                        ocb->f2c->used = 0;
                        ocb->f2c->f10 = 0;
                        pthread_mutex_unlock(&ocb->f2c->mutex);
                        nbytes = 0;
                        break;
                    }
                    sbuff_remove(conn->multicons, (sbuff_list_t *)conn->buffers->in_mutex, ocb->f2c);
                    sbuff_free(ocb->f2c);
                    ocb->attr->buffer = next;
                    ocb->f2c = next;
                    pthread_mutex_lock(&next->mutex);
                    ocb->offset = 0;
                    continue;
                }
                nbytes = ocb->reply->blocked < ocb->f2c->used - ocb->f2c->f10 ? ocb->reply->blocked
                                                                              : ocb->f2c->used - ocb->f2c->f10;
                MC_DEBUG(0, 0x400, "io_read_prepare_reply: MsgReply(rcvid %d, nbytes %d, ...)\n", ocb->reply->rcvid,
                         nbytes);
                if (MsgReply(ocb->reply->rcvid, nbytes, ocb->f2c->data + ocb->f2c->f10, nbytes) < 0)
                    MC_DEBUG(0, 0x100, "io_read_prepare_reply: %s\n", strerror(errno));
                ocb->reply->rcvid = 0;
                ocb->reply->blocked = 0;
                ocb->f2c->f10 += nbytes;
                pthread_mutex_unlock(&ocb->f2c->mutex);
                break;
            }
        } else {
            MC_DEBUG(0, 0x400, "io_read_prepare_reply: MsgReply(rcvid %d, nbytes %d, ...), DUMMY?\n", ocb->reply->rcvid,
                     nbytes);
            MsgReply(ocb->reply->rcvid, 0, &nbytes, 0);
            ocb->reply->rcvid = 0;
            ocb->reply->blocked = 0;
        }
        pthread_mutex_unlock(conn->buffers->in_mutex);
    }
    return 0;
}
