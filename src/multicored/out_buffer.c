#include <pthread.h>
#include <string.h>
#include "conn.h"
#include "mc_log.h"

buffer_t *get_next_outbuff(conn_t *conn, buffer_t *cur) __asm__("FUN_08050360");

buffer_t *get_next_outbuff(conn_t *conn, buffer_t *cur)
{
    int err = 0;
    buffer_t *buf;

    if (cur == NULL)
        return cur;
    pthread_mutex_lock((pthread_mutex_t *)conn->buffers->out);
    buf = conn->buffers->out->first;
    if (buf->used != buf->size) {
        pthread_mutex_unlock((pthread_mutex_t *)conn->buffers->out);
        return buf;
    }
    if (buf->next->size == buf->next->used) {
        if (conn->flags & 0x2a) {
            conn->overrun_in = 1;
            if ((conn->buffers->sock == buf->next || conn->buffers->sock == buf) && (conn->flags & 8)) {
                pthread_mutex_unlock((pthread_mutex_t *)conn->buffers->out);
                return buf;
            }
            if (conn->buffers->file == buf->next && ((conn->flags & 2) || (conn->state & 2))) {
                pthread_mutex_unlock((pthread_mutex_t *)conn->buffers->out);
                return buf;
            }
            if (conn->buffers->file == buf && conn->buffers->sync == 0 && ((conn->flags & 2) || (conn->state & 2))) {
                pthread_mutex_unlock((pthread_mutex_t *)conn->buffers->out);
                return buf;
            }
            if (conn->buffers->file == conn->buffers->sock) {
                conn->overrun_in = 1;
                if (conn->f100 && conn->buffers->sync == 0) {
                    mc_print(0, "overrun, data lost, %s, %04x, 1\n", conn->desc->name, conn->flags);
                    conn->f100 = 0;
                }
                conn->buffers->sock = buf->next->next;
                pthread_mutex_lock(&buf->next->mutex);
                buf->next->used = 0;
                pthread_mutex_unlock(&buf->next->mutex);
            } else {
                conn->overrun_in = 1;
                if (conn->f101) {
                    mc_print(0, "overrun, data lost for socket connection\n");
                    conn->f101 = 0;
                }
                if (conn->flags & 0x20) {
                    conn->buffers->sock = buf->next->next;
                    pthread_mutex_lock(&buf->next->mutex);
                    buf->next->used = 0;
                    pthread_mutex_unlock(&buf->next->mutex);
                }
            }
        } else {
            conn->overrun_in = 1;
            if (conn->f100) {
                mc_print(0, "overrun, data lost, %s, %04x, 0\n", conn->desc->name, conn->flags);
                conn->f100 = 0;
            }
            conn->buffers->sock = buf->next->next;
            pthread_mutex_lock(&buf->next->mutex);
            buf->next->used = 0;
            pthread_mutex_unlock(&buf->next->mutex);
        }
    }
    if (conn->buffers->sock == buf->next) {
        if (!(conn->flags & 0xa)) {
            conn->buffers->sock = conn->buffers->file = buf->next->next;
            conn->buffers->out->first = buf->next;
            while ((err = pthread_mutex_lock(&conn->buffers->out->first->mutex)) != 0)
                mc_print(0, "pthread_mutex_lock on next_list in get_next_outbuff FAILED: %s\n", strerror(err));
            conn->buffers->out->first->used = 0;
            pthread_mutex_unlock(&conn->buffers->out->first->mutex);
            if (++conn->used == -1)
                conn->used = 0;
            MC_DEBUG(2, 0x1000, "buffer#%03d, %s\n", conn->used, conn->desc->name);
        }
    } else {
        conn->buffers->out->first = buf->next;
        if (++conn->used == -1)
            conn->used = 0;
        MC_DEBUG(2, 0x1000, "buffer#%03d, %s\n", conn->used, conn->desc->name);
    }
    if (conn->buffers->sync != 0)
        conn->buffers->sync = 0;
    pthread_mutex_unlock((pthread_mutex_t *)conn->buffers->out);
    return conn->buffers->out->first;
}
