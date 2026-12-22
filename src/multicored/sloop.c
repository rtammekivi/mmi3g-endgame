#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <sys/neutrino.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>
#include "conn.h"
#include "mc_log.h"

typedef struct sloop {
    int f0[32];
    fd_set readable;
    fd_set wr;
    char fc0[32];
    fd_set wanted;
    char f100[32];
    char f120[28];
    int f13c;
    unsigned char max;
    unsigned char f141;
    unsigned char count;
    unsigned char flags;
    int f144;
    int (*timeout)(void);
    conn_socket_t **sockets;
    conn_socket_t **pending;
    pthread_mutexattr_t mutexattr;
    pthread_mutex_t mutex;
    pthread_attr_t attr;
    pthread_t thread;
    int f1cc;
    int period;
} sloop_t;

extern int sloop_pid __asm__("d_080606b8");
extern pthread_t sloop_thread __asm__("d_080606bc");

int sloop_add(sloop_t *loop, conn_socket_t *sock) __asm__("FUN_08056300");
int sloop_wr_check(sloop_t *loop, unsigned int fd, int mode) __asm__("FUN_08056a00");
void sloop_cleanup(sloop_t *loop) __asm__("FUN_08056b20");
void sloop_dump_set(char c, fd_set *set) __asm__("FUN_08056c60");
void *sloop_run(void *arg) __asm__("FUN_08056d40");
int sloop_start(sloop_t *loop, int threaded) __asm__("FUN_08057580");

int sloop_add(sloop_t *loop, conn_socket_t *sock)
{
    unsigned char i = 0;
    char added = 0;
    unsigned int slot = 0;
    int found = 0;

    if (loop == NULL || sock == NULL)
        return -1;
    pthread_mutex_lock(&loop->mutex);
    if (loop->f141 >= loop->max - 1 || loop->count >= loop->max - 1) {
        pthread_mutex_unlock(&loop->mutex);
        return -1;
    }
    if (sock->flags & 1) {
        fcntl(sock->fd, F_GETFL, 0);
        if (fcntl(sock->fd, F_SETFL, O_NONBLOCK | O_RDWR) == -1) {
            pthread_mutex_unlock(&loop->mutex);
            return -1;
        }
    }
    for (; i < loop->max; i++) {
        if (loop->sockets[i] == sock) {
            if (added) {
                loop->pending[slot] = NULL;
                added = 0;
            }
            found = 0x10;
            break;
        }
        if (loop->pending[i] == NULL && !added) {
            loop->pending[i] = sock;
            slot = i;
            loop->count++;
            added = 1;
        }
    }
    if (slot < loop->max && added && !found)
        loop->flags |= 0x40;
    pthread_mutex_unlock(&loop->mutex);
    return 0;
}

int sloop_wr_check(sloop_t *loop, unsigned int fd, int mode)
{
    if (loop == NULL)
        return -1;
    MC_DEBUG(2, 0x80, "sloop_wr_check: fd %d, mode %d\n", fd, mode);
    if (mode != 0) {
        FD_SET(fd, &loop->wanted);
        loop->flags |= 0x20;
        SignalKill_r(0, sloop_pid, sloop_thread, 21, 0, 0);
    } else {
        if (FD_ISSET(fd, &loop->wanted))
            FD_CLR(fd, &loop->wanted);
        if (loop->flags & 0x20)
            loop->flags ^= 0x20;
    }
    loop->flags |= 0x10;
    return 0;
}

void sloop_cleanup(sloop_t *loop)
{
    int i = 0;
    int ret;

    if (loop == NULL)
        return;
    for (; i < loop->max; i++) {
        if (loop->sockets[i] != NULL) {
            MC_DEBUG(2, 4, "sloop_cleanup i=%d, fd=%d, flags=0x%08x\n", i, loop->sockets[i]->fd, loop->sockets[i]->flags);
            if ((loop->sockets[i]->flags & 1) && loop->sockets[i]->fd >= 0) {
                ret = shutdown(loop->sockets[i]->fd, 2);
                if (ret < 0)
                    MC_DEBUG(0, 4, "shutdown returns %d\n", ret);
                ret = close(loop->sockets[i]->fd);
                if (ret < 0)
                    mc_print(0, "close for fd %d returns %d\n", loop->sockets[i]->fd, ret);
                loop->sockets[i]->flags |= 0x40;
            }
        }
    }
}

void sloop_dump_set(char c, fd_set *set)
{
    char text[33];
    unsigned int i = 0;

    if (!(mc_scope & 4))
        return;
    for (; i < 32; i++) {
        if (FD_ISSET(i, set))
            text[i] = '|';
        else
            text[i] = '.';
    }
    text[i] = '\0';
    MC_DEBUG(2, 4, "%c:%s flags 0x%08x\n", c, text, mc_signals);
}

int sloop_start(sloop_t *loop, int threaded)
{
    int ret;

    if (loop == NULL)
        return -1;
    sloop_thread = pthread_self();
    if (threaded) {
        ret = pthread_create(&loop->thread, &loop->attr, sloop_run, loop);
        if (ret != 0)
            return -1;
    } else {
        sloop_run(loop);
    }
    return 0;
}

sloop_t *sloop_init(sloop_t *loop, unsigned char max) __asm__("FUN_080560e0");
void *net_entities_init(void) __asm__("FUN_08058880");
int conn_socket_expire(void) __asm__("FUN_08056040");
extern int sloop_signals __asm__("d_080606c0");
