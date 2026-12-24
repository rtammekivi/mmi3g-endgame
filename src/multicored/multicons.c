#include <arpa/inet.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include "conn.h"
#include "mc_log.h"
#include "sbuff.h"

int multicons_init(conn_t *conn, multicons_t *mc) __asm__("FUN_08046ea0");
buffer_t *multicons_input_buffer(conn_t *conn) __asm__("FUN_08046fc0");
void multicons_flush(conn_t *conn, const char *data) __asm__("FUN_08047140");
void multicons_set_level(conn_t *conn) __asm__("FUN_08047360");
int multicons_select(conn_t *conn, char channel) __asm__("FUN_08047440");
int multicons_write(conn_t *conn, const char *data, int size, char channel) __asm__("FUN_080474a0");
int multicons_write_packet(conn_t *conn, const char *data, int size, int id) __asm__("FUN_080475c0");
int multicons_putc(conn_t *conn, char c, char channel) __asm__("FUN_08047640");
int multicons_switch(multicons_t *mc, char channel, buffer_t *buf) __asm__("FUN_08047700");
multifile_t *multifile_init(multifile_t *mf) __asm__("FUN_080477c0");
int multicons_fill(multicons_t *mc, const char *data, int size, buffer_t *buf) __asm__("FUN_08047820");
void multicons_set_state(multicons_t *mc, unsigned int level) __asm__("FUN_08047fc0");
int notify_channel(conn_t *conn, int channel, void *ocb) __asm__("FUN_08053600");

int multicons_init(conn_t *conn, multicons_t *mc)
{
    unsigned char i = 0;
    int r = 0;

    if (mc != NULL && conn != NULL) {
        mc->out_escape = mc->escape = 0xe5;
        mc->command = 'G';
        mc->escaped = 0;
        mc->pending = 0;
        mc->state = 0;
        mc->level = conn->desc->init_level;
        mc->in_channel = 0;
        mc->out_channel = 'G';
        mc->f2c = 0;
        mc->f28 = 0;
        mc->f1c = 7;
        mc->nbytes = 0;
        mc->f34 = 0;
        mc->f38 = 0;
        do {
            mc->channels[i].id = i;
            mc->channels[i].buffer = NULL;
            mc->channels[i].handler = NULL;
            mc->channels[i].count = 0;
            i++;
        } while ((char)i >= 0);
        r = pthread_mutex_init(&mc->mutex, NULL);
        if (r != 0) {
            if (r != EBUSY)
                MC_DEBUG(0, 64, "mutext_init: %s\n", strerror(r));
        }
        conn->multicons = mc;
        return 0;
    }
    mc_print(0, "malloc() FAILED in multicons_init(): %s\n", strerror(errno));
    exit(-1);
}

buffer_t *multicons_input_buffer(conn_t *conn)
{
    buffer_t *last = NULL;
    buffer_t *buf;

    if (conn->multicons->channels[conn->multicons->in_channel].buffer == NULL) {
        buf = sbuff_list_find_by_channel((sbuff_list_t *)conn->buffers->in_mutex, conn->multicons->in_channel << 24);
        if (buf != NULL) {
            last = buf;
            for (;;) {
                if (buf->size > buf->used)
                    break;
                if (buf->link == last) {
                    last = buf;
                    buf = NULL;
                    break;
                }
                buf = buf->link;
            }
        }
    } else {
        buf = conn->multicons->channels[conn->multicons->in_channel].buffer;
        if (buf->size <= buf->used) {
            last = buf;
            buf = NULL;
        }
    }
    if (buf != NULL) {
        pthread_mutex_lock(&buf->mutex);
        return buf;
    }
    buf = sbuff_init(NULL, 0x400);
    if (buf == NULL) {
        MC_DEBUG(0, 0x40, "FAILED to allocate input buffer for channel %08x\n", conn->multicons->in_channel << 24);
        return NULL;
    }
    pthread_mutex_lock(&buf->mutex);
    buf->channel = conn->multicons->in_channel << 24;
    if (rdbufflist_push(conn, last, buf) == NULL) {
        MC_DEBUG(0, 0x40, "FAILED: to push buffer for channel %c (chid %08x) to list\n", conn->multicons->in_channel,
                 buf->channel);
        sbuff_free(buf);
        return NULL;
    }
    if (conn->multicons->channels[conn->multicons->in_channel].buffer == NULL)
        conn->multicons->channels[conn->multicons->in_channel].buffer = buf;
    conn->multicons->channels[conn->multicons->in_channel].count++;
    return buf;
}

void multicons_flush(conn_t *conn, const char *data)
{
    multicons_t *mc;
    buffer_t *buf;
    int done = 0;
    int locked;
    int n;

    if (conn == NULL)
        return;
    mc = conn->multicons;
    MC_DEBUG(2, 0x2040, "multicons_flush: nbytes %04d\n", mc->nbytes);
    if (mc->nbytes <= 0)
        return;
    if (mc->channels[mc->in_channel].handler != NULL) {
        mc->channels[mc->in_channel].handler(mc->in_channel, data, mc->nbytes);
        mc->nbytes = 0;
        return;
    }
    pthread_mutex_lock(conn->buffers->in_mutex);
    buf = multicons_input_buffer(conn);
    if (buf == NULL) {
        buf = multicons_input_buffer(conn);
        if (buf == NULL) {
            pthread_mutex_unlock(conn->buffers->in_mutex);
            mc_print(0, "no buffer for me 1\n");
            return;
        }
    }
    locked = 1;
    while (done < mc->nbytes) {
        n = buf->size - buf->used;
        if (n <= 0) {
            pthread_mutex_unlock(&buf->mutex);
            locked = 0;
            buf = multicons_input_buffer(conn);
            if (buf == NULL) {
                pthread_mutex_unlock(conn->buffers->in_mutex);
                mc_print(0, "no buffer for me 2\n");
                return;
            }
            continue;
        }
        if (mc->nbytes - done <= n)
            n = mc->nbytes - done;
        done += sbuff_append(buf, data + done, n);
        locked = 1;
    }
    mc->channels[mc->in_channel].buffer = buf;
    if (locked) {
        if (pthread_mutex_unlock(&buf->mutex) != 0)
            MC_DEBUG(0, 0x40, strerror(errno));
    }
    pthread_mutex_unlock(conn->buffers->in_mutex);
    mc->nbytes = 0;
    notify_channel(conn, mc->in_channel << 24, NULL);
}

void multicons_set_level(conn_t *conn)
{
    multicons_t *mc;

    if (conn == NULL)
        return;
    mc = conn->multicons;
    switch (mc->state & 7) {
    case 0:
        if (mc->level == 0)
            return;
        mc->level = 0;
        break;
    case 4:
        if (mc->level == 3)
            return;
        mc->level = 3;
        break;
    case 6:
        if (mc->level == 2)
            return;
        mc->level = 2;
        break;
    case 7:
        if (mc->level == 1)
            return;
        mc->level = 1;
        break;
    default:
        return;
    }
    mc_print(0, "debuglevel changed to %d, connection %s\n", conn->multicons->level, conn->desc->name);
    notify_channel(conn, conn->fc0, NULL);
}

int multicons_select(conn_t *conn, char channel)
{
    multicons_t *mc;

    if (conn == NULL)
        return channel;
    mc = conn->multicons;
    if (mc == NULL)
        return channel;
    if (mc->out_channel == channel && mc->command != channel)
        return channel;
    mc->out_command = channel;
    mc->out_channel = channel;
    conn_write(conn, &conn->multicons->out_escape, 2);
    return channel;
}

int multicons_write(conn_t *conn, const char *data, int size, char channel)
{
    const char *start;
    int n = 0;
    multicons_t *mc;
    int i = 0;
    int total = 0;
    const char *p = data;

    start = data;
    if (conn != NULL) {
        if (conn->multicons != NULL) {
            mc = conn->multicons;
            if (mc->out_channel != channel)
                multicons_select(conn, channel);
            for (; i < size; i++) {
                n++;
                if (*p == (char)0xe5) {
                    mc->out_command = mc->escape;
                    if (n == 1) {
                        if (conn_write(conn, &mc->out_escape, 2) == -1)
                            return -1;
                    } else {
                        if (conn_write(conn, start, n - 1) == -1)
                            return -1;
                        conn_write(conn, &mc->out_escape, 2);
                    }
                    total += n;
                    n = 0;
                    start = p + 1;
                }
                p++;
            }
            total += conn_write(conn, start, n);
        }
    }
    return total;
}

int multicons_write_packet(conn_t *conn, const char *data, int size, int id)
{
    unsigned int value = htonl(id);

    if (conn != NULL) {
        if (multicons_write(conn, (char *)&value + 1, 3, 'D') < 0)
            return -1;
        value = htonl(size);
        if (multicons_write(conn, (char *)&value + 2, 2, 'D') < 0)
            return -1;
        if (multicons_write(conn, data, size, 'D') < 0)
            return -1;
    }
    return size;
}

int multicons_putc(conn_t *conn, char c, char channel)
{
    multicons_t *mc;
    int n = 0;

    if (conn == NULL || (mc = conn->multicons) == NULL)
        return 1;
    if (channel > 0) {
        if (channel == '!' || channel == '#') {
            mc->out_command = channel;
            n = 2;
        } else if (channel != mc->out_channel) {
            mc->out_command = channel;
            mc->out_channel = channel;
            n = 2;
        }
        if (c == mc->escape) {
            mc->out_command = c;
            return conn_write(conn, &mc->out_escape, 2);
        }
        if (n != 0) {
            mc->out[n] = c;
            return conn_write(conn, mc->out, n + 1);
        }
    }
    conn_write(conn, &c, 1);
    return 1;
}

int multicons_switch(multicons_t *mc, char channel, buffer_t *buf)
{
    int used = buf->used;
    int room = buf->size - used;
    char *data = buf->data;
    int full = room <= 0 || mc == NULL;

    if (full)
        return 0;
    if (mc->out_channel != channel || mc->command == channel) {
        if (!mc->pending) {
            data[buf->used] = mc->escape;
            buf->used = used + 1;
            room--;
        }
        if (room == 0) {
            mc->pending = 1;
            return 0;
        }
        mc->pending = full;
        mc->out_channel = channel;
        data[buf->used++] = channel;
    }
    return channel;
}

multifile_t *multifile_init(multifile_t *mf)
{
    if (mf == NULL) {
        mc_print(0, "malloc() FAILED in multifile_init(): %s\n", strerror(errno));
        exit(-1);
    }
    mf->state = 0;
    mf->channel = 0;
    mf->offset = 0;
    mf->length = 0;
    return mf;
}

int multicons_fill(multicons_t *mc, const char *data, int size, buffer_t *buf)
{
    int room = buf->size - buf->used;
    int n = 0;
    int out = 0;
    int esc = 0;
    char c;
    char *dst = buf->data;

    if (mc != NULL) {
        if (size <= room)
            room = size;
        for (; room - esc > n; mc->escaped = 0) {
            n++;
            c = data[out + n - esc - 1];
            if (c == (char)mc->escape && !mc->escaped) {
                memcpy(&dst[buf->used + out], &data[out - esc], n);
                out += n;
                room -= n;
                n = 0;
                if (buf->size - (buf->used + out) <= 0) {
                    buf->used += out;
                    mc->escaped = 1;
                    return out - 1;
                }
                dst[buf->used + out] = mc->escape;
                room--;
                esc++;
                out++;
            }
        }
        memcpy(&dst[buf->used + out], &data[out - esc], n);
        out += n;
        buf->used += out;
        mc->escaped = 0;
    }
    return out - esc;
}

void multicons_set_state(multicons_t *mc, unsigned int level)
{
    if (mc == NULL)
        return;
    switch (level) {
    case 1:
        mc->state = 7;
        break;
    case 2:
        mc->state = 6;
        break;
    case 3:
        mc->state = 4;
        break;
    default:
        mc->state = 0;
        break;
    }
}
