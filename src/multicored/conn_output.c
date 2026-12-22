#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include "conn.h"
#include "mc_log.h"

int sloop_wr_check(void *loop, unsigned int fd, int mode) __asm__("FUN_08056a00");
int conn_buffers_advance(conn_buffers_t *buffers) __asm__("FUN_0804a580");
void conn_write_version(conn_t *conn) __asm__("FUN_0804a920");

extern pthread_cond_t mc_cond __asm__("d_08060284");
extern unsigned short mc_config_flags __asm__("d_08060294");

int conn_close(conn_t *conn, int flag)
{
    conn->flags |= flag;
    if (conn->sock->flags & 1) {
        shutdown(conn->sock->fd, SHUT_RDWR);
        conn->sock->flags ^= 1;
    }
    conn->sock->flags |= 0x40;
    ((mc_config_t *)conn->poll)->overrun |= 0x40;
    if (conn->flags & 0x800)
        pthread_cond_signal(&mc_cond);
    if (mc_signals & 1)
        mc_signals ^= 1;
    if (mc_signals & 8)
        mc_signals ^= 8;
    return 0;
}

int conn_write(conn_t *conn, const void *data, int size)
{
    int off = 0;
    int n;

    if (conn->sock != NULL) {
        if (conn->state & 5) {
            while (off < size) {
                MC_DEBUG(0, 0x20, "conn_write, conn 0x%08x, fd %d, off %03d, len %03d\n", conn, conn->sock->fd, off, size);
                if (conn->flags & 0xc00) {
                    conn->flags |= 0x400;
                    return off;
                }
                n = write(conn->sock->fd, (const char *)data + off, size - off);
                if (n < 0) {
                    if (errno == EAGAIN) {
                        if (!(conn->state & 4)) {
                            conn->events |= 0x1000;
                            sloop_wr_check(conn->poll, conn->sock->fd, 1);
                            return off;
                        }
                        conn->events |= 0x1000;
                    }
                    mc_print(0, "closing connection %s (write), fd %d : %s\n", conn->desc->name, conn->sock->fd,
                             strerror(errno));
                    conn_close(conn, 0x400);
                    return -1;
                }
                conn->last_write = mc_time_ms();
                off += n;
            }
            if (conn->events & 0x2000)
                conn->events ^= 0x2000;
            if (conn->events & 0x1000)
                conn->events ^= 0x1000;
        }
        if ((conn->flags & 0xc00) == 0x800)
            conn->flags |= 0x400;
    }
    return off;
}

void conn_write_version(conn_t *conn)
{
    char buf[0x200];
    int len = 2;
    int i = 0;

    buf[0] = 0xe5;
    buf[1] = 'I';
    mc_timestamp(buf + 2, &len);
    len += snprintf(buf + len, sizeof(buf) - len, "version %d.%d.%s", 4, 1, "d");
    for (; i < mc_config.nconns; i++) {
        len += snprintf(buf + len, sizeof(buf) - len, ", conn %d: used buffs %d", i, mc_config.conns[i]->used);
        if (mc_config.conns[i]->overrun_in == 1)
            len += snprintf(buf + len, sizeof(buf) - len, " OVERRUN");
    }
    len += snprintf(buf + len, sizeof(buf) - len, "\n");
    conn_write(conn, buf, len);
}

int conn_trigger(conn_t *conn, int events)
{
    int ret = 0;

    MC_DEBUG(1, 0x80, "outputTrigger, sig %d\n", events);
    if (conn->sock != NULL && !(conn->flags & 0xc00)) {
        if (conn->state == 0) {
            if (conn->events & 0x8000) {
                ret = conn_buffers_advance(conn->buffers);
                if (ret != 0)
                    return ret;
                conn->events ^= 0x8000;
            }
            conn->state = 1;
            if (mc_config_flags & 0x1000) {
                mc_config_flags ^= 0x1000;
                conn_write_version(conn);
            }
        } else {
            conn->events |= 0x2000;
            if (conn->state == 4 && !(conn->flags & 8))
                conn->flags |= 8;
        }
        if (events == 0)
            ret = pthread_cond_signal(&mc_cond);
    }
    return ret;
}
