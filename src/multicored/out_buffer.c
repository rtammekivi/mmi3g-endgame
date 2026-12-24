#include <pthread.h>
#include <string.h>
#include <unistd.h>
#include "conn.h"
#include "mc_log.h"

int source_account(unsigned int id, unsigned int now, int size) __asm__("FUN_08045ca0");
int fill_outbuff(conn_t *conn, const char *data, int size, int channel, int wait, int source) __asm__("FUN_08045f40");
int multicons_switch(multicons_t *mc, char channel, buffer_t *buf) __asm__("FUN_08047700");
int multicons_fill(multicons_t *mc, const char *data, int size, buffer_t *buf) __asm__("FUN_08047820");
buffer_t *get_next_outbuff(conn_t *conn, buffer_t *cur) __asm__("FUN_08050360");

int fill_outbuff(conn_t *conn, const char *data, int size, int channel, int wait, int source)
{
    int done = 0;
    int switched = 0;
    buffer_t *buf;
    buffer_t *next;
    unsigned int start = mc_time_ms();

    if (done >= size || data == NULL)
        return 0;
    if (wait == 0)
        wait = 1;
    source_account(source, start, size);
    MC_DEBUG(2, 0x4000, " -2- MUTEX on Multiconsole.mutex\n");
    pthread_mutex_lock(&conn->multicons->mutex);
    while (size > done) {
        MC_DEBUG(2, 0x4000, " -2- MUTEX on outBuffs->mutex\n");
        pthread_mutex_lock((pthread_mutex_t *)conn->buffers->out);
        buf = conn->buffers->out->first;
        MC_DEBUG(2, 0x4000, " -2- MUTEX on buff->mutex\n");
        if (pthread_mutex_trylock(&buf->mutex) == 0) {
            if (buf->used == 0)
                buf->channel = channel;
            if (!switched && multicons_switch(conn->multicons, channel, buf) != 0)
                switched = 1;
            if (buf->size - buf->used <= 0) {
                switched = 0;
                pthread_mutex_unlock(&buf->mutex);
                pthread_mutex_unlock((pthread_mutex_t *)conn->buffers->out);
                next = get_next_outbuff(conn, buf);
                if (conn->flags & 8) {
                    MC_DEBUG(1, 0x1080, "t3 buff %03d (%d)\n", buf->number, conn->events & 0x1000);
                    conn_trigger(conn, conn->events & 0x1000);
                }
                if (next == buf) {
                    if (!conn->overrun_out) {
                        MC_DEBUG(0, 0x1080, "full buff %03d (%04x,%04x)\n", buf->number, conn->events & 0x1000,
                                 conn->flags);
                        conn->overrun_out = 1;
                    }
                    delay(wait);
                } else if (buf->size - buf->used <= 0 && !(conn->flags & 0xa)) {
                    next->used = 0;
                }
            } else {
                done += multicons_fill(conn->multicons, data + done, size - done, buf);
                pthread_mutex_unlock((pthread_mutex_t *)conn->buffers->out);
                if (-done < 0)
                    switched = 0;
                pthread_mutex_unlock(&buf->mutex);
            }
        } else {
            pthread_mutex_unlock((pthread_mutex_t *)conn->buffers->out);
            delay(wait);
        }
    }
    pthread_mutex_unlock(&conn->multicons->mutex);
    if (conn->flags != 0)
        conn->events |= 0x2000;
    if (mc_time_ms() - start > 9) {
        MC_DEBUG(0, 0x1080, "fill_outbuff() took %03d ms\n", mc_time_ms() - start);
        if (conn->overrun_out)
            conn->overrun_out = 0;
    }
    return 0;
}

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
