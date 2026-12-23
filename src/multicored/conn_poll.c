#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include "conn.h"
#include "mc_log.h"

int conn_demux(conn_t *conn, char *data, int size) __asm__("FUN_08047ae0");
int sender_start(conn_t *conn, int id, int flags) __asm__("FUN_08053600");
int socket_enable_write(void *poll, int fd, int flags) __asm__("FUN_08056a00");
void multicons_reset(multicons_t *mc, int level) __asm__("FUN_08047fc0");
void multicons_set_level(conn_t *conn) __asm__("FUN_08047360");
conn_socket_t *udp_socket_create(int port) __asm__("FUN_08059ae0");
conn_socket_t *listener_create(int port, int (*accepted)(mc_config_t *, conn_socket_t *)) __asm__("FUN_08057d40");
int socket_list_add(void *poll, conn_socket_t *sock) __asm__("FUN_08056300");

int cb_receive(mc_config_t *config, conn_socket_t *sock) __asm__("FUN_0804abc0");
unsigned int cb_timeout(mc_config_t *config, conn_socket_t *sock, unsigned int now) __asm__("FUN_0804ad40");
int cb_closed(mc_config_t *config, conn_socket_t *sock) __asm__("FUN_0804ae60");
int cb_activate(mc_config_t *config, conn_socket_t *sock) __asm__("FUN_0804af80");
int cb_accepted(mc_config_t *config, conn_socket_t *sock) __asm__("FUN_0804b0e0");
unsigned int cb_check_timeout(mc_config_t *config, unsigned int now) __asm__("FUN_0804b1e0");
int conn_open_sockets(mc_config_t *config) __asm__("FUN_0804b360");

static inline int conn_open(conn_t *conn)
{
    return !(conn->flags & 0x400);
}

int cb_receive(mc_config_t *config, conn_socket_t *sock)
{
    char buf[0x1000];
    conn_t *conn;
    int n = -1;

    if (config == NULL || sock == NULL)
        return -1;
    if (sock->conn != NULL) {
        conn = sock->conn;
        if (conn->flags & 0x400) {
            conn->flags |= 0x800;
            return 0;
        }
        n = read(sock->fd, buf, sizeof(buf));
        if (n == 0) {
            if (!sock->closing)
                return 0;
            mc_print(0, "closing connection %s (receive), fd %d : closed by peer\n", conn->desc->name, sock->fd);
            conn_close(conn, 0x800);
            return 0;
        }
        if (n < 0) {
            if (errno == EINTR || errno == EAGAIN)
                return 0;
            mc_print(0, "closing connection %s (receive), fd %d : %s\n", conn->desc->name, sock->fd, strerror(errno));
            conn_close(conn, 0x800);
            return -1;
        }
        conn->last_receive = mc_time_ms();
        MC_DEBUG(2, 0x20, "conn 0x%08x multi 0x%08x buff 0x%08x nbytes %d\n", conn, conn->multicons, buf, n);
        conn_demux(conn, buf, n);
    }
    return n;
}

unsigned int cb_timeout(mc_config_t *config, conn_socket_t *sock, unsigned int now)
{
    conn_t *conn;
    unsigned int elapsed = 0;
    unsigned int last;

    if (config == NULL || sock == NULL)
        return -1;
    if (sock->conn != NULL) {
        conn = sock->conn;
        last = conn->last_receive;
        elapsed = -last + now;
        if (conn->flags & 8) {
            if (conn->flags & 0x400) {
                conn->flags |= 0x800;
                return 0;
            }
            if (elapsed > 3999) {
                MC_DEBUG(0, 0x40000, "[%12d]\n[%12d]\n[%12d] %08x %02x %04x\n", now, last, elapsed, mc_signals, config->overrun,
                         conn->flags);
                mc_print(0, "closing connection %s, receive timed out\n", conn->desc->name);
                conn_close(conn, 0x800);
                return 0;
            }
        }
    }
    return elapsed;
}

int cb_closed(mc_config_t *config, conn_socket_t *sock)
{
    conn_t *conn;
    int ret = -1;

    if (config == NULL || sock == NULL)
        return ret;
    conn = sock->conn;
    ret = 0;
    if (conn == NULL)
        return ret;
    while (conn_open(conn) && !mc_exiting)
        delay(20);
    pthread_mutex_lock(&mc_conn_mutex);
    if (conn->flags & 8)
        conn->flags = (conn->flags ^ 8) | 0x20;
    close(sock->fd);
    conn->sock = NULL;
    conn->state = 0;
    conn->close_time = mc_time_ms();
    if (conn->flags & 0x800)
        conn->flags ^= 0x800;
    if (conn->flags & 0x400)
        conn->flags ^= 0x400;
    mc_print(0, "removed client, port %d\n", conn->port);
    pthread_mutex_unlock(&mc_conn_mutex);
    return 0;
}

int cb_activate(mc_config_t *config, conn_socket_t *sock)
{
    conn_t *conn;

    if (sock == NULL)
        return -1;
    conn = sock->conn;
    if (conn == NULL)
        return -1;
    if (!(sock->flags & 2)) {
        sock->closed = cb_closed;
        conn->events = 0x6000;
        conn->flags |= 8;
        sender_start(conn, conn->fc8, 0);
        sock->flags |= 2;
        conn->sock = sock;
        conn->events ^= 0x8000;
        conn->last_receive = mc_time_ms();
        mc_print(0, "connection established, port %d\n", conn->port);
    }
    if (conn->events & 0x1000)
        socket_enable_write(conn->poll, sock->fd, 0);
    MC_DEBUG(2, 0x80, "activ --- trigger, port %d ---  --  -   -\n", conn->port);
    conn_trigger(conn, conn->events & 0x1000);
    return 0;
}

int cb_accepted(mc_config_t *config, conn_socket_t *sock)
{
    int value = 1;
    conn_t *conn;

    if (sock == NULL)
        return -1;
    conn = sock->conn;
    if (conn == NULL)
        return -1;
    mc_nodelay = 1;
    if (setsockopt(sock->fd, 6, 1, &value, sizeof(value)))
        mc_print(0, " setsockopt TCP_NODELAY FAILED\n");
    if (fcntl(sock->fd, F_GETFL, value) == 0) {
        value = O_RDWR | O_NONBLOCK | 8;
        if (fcntl(sock->fd, F_SETFL, value))
            mc_print(0, " fcntl FAILED\n");
    }
    sock->receive = cb_receive;
    sock->activate = cb_activate;
    sock->timeout = cb_timeout;
    conn->f100 = 1;
    conn->f101 = 1;
    mc_print(0, "accepted client, session id sh4 %d, st10 %d, debuglevel %d, connection %s\n", conn->desc->sh4_session,
             conn->desc->st10_session, conn->multicons->level, conn->desc->name);
    return 0;
}

unsigned int cb_check_timeout(mc_config_t *config, unsigned int now)
{
    int i = 0;
    unsigned int timeout = 1000;
    unsigned int elapsed;
    unsigned int t;

    
    if (config != NULL) for (i = 0; i < config->nconns; i++) {
        if (config->conns[i]->state & 1) {
            t = now - config->conns[i]->last_write;
            if (t <= 499) {
                t = 500 - t;
            } else {
                t = 498;
                conn_trigger(config->conns[i], config->conns[i]->events & 0x1000);
            }
            MC_DEBUG(0, 0x80, "cb_check_timeout: conn %d, ms=%09d t=%04d, flg_tout 0x%04x\n", i, now, t,
                     config->conns[i]->events & 0x2000);
            if (timeout > t)
                timeout = t;
        }
        if ((config->conns[i]->flags & 0x2a) == 0x20) {
            if (now > config->conns[i]->close_time &&
                config->conns[i]->startup_time <= now - config->conns[i]->close_time) {
                config->conns[i]->flags ^= 0x20;
                multicons_reset(config->conns[i]->multicons, config->conns[i]->desc->level);
                multicons_set_level(config->conns[i]);
                mc_print(0, "startup phase ending for %d\n", i);
            }
        }
    }
    return timeout;
}

int conn_open_sockets(mc_config_t *config)
{
    conn_t *conn;
    int i = 0;

    if (config == NULL)
        return -1;
    for (i = 0; i < config->nconns; i++) {
        conn = config->conns[i];
        if (conn == NULL)
            continue;
        if (conn->udp == NULL) {
            conn->udp = udp_socket_create(conn->port);
            if (conn->udp == NULL) {
                MC_DEBUG(1, 4, "creating udp socket failed\n");
                return -1;
            }
            conn->udp->conn = conn;
            socket_list_add(config->poll, conn->udp);
        }
        if (conn->listener == NULL) {
            conn->listener = listener_create(conn->port, cb_accepted);
            if (conn->listener == NULL) {
                MC_DEBUG(1, 4, "creating listener socket failed\n");
                return -1;
            }
            conn->listener->conn = conn;
            socket_list_add(config->poll, conn->listener);
        }
    }
    return i;
}
