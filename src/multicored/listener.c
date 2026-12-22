#include <errno.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include "conn.h"
#include "mc_log.h"

typedef struct listener {
    int type;
    int port;
    int f8;
    int (*accepted)(mc_config_t *config, conn_socket_t *sock);
} listener_t;

listener_t *listener_init(listener_t *l, int type, int port, int (*accepted)(mc_config_t *, conn_socket_t *)) __asm__("FUN_08057a00");
conn_socket_t *listener_create(int port, int (*accepted)(mc_config_t *, conn_socket_t *)) __asm__("FUN_08057d40");
int listener_receive(mc_config_t *config, conn_socket_t *sock) __asm__("FUN_08057600");
int listener_activate(mc_config_t *config, conn_socket_t *sock) __asm__("FUN_08057a60");
conn_socket_t *conn_socket_init(conn_socket_t *sock, unsigned char closing, int (*receive)(mc_config_t *, conn_socket_t *)) __asm__("FUN_08056060");

listener_t *listener_init(listener_t *l, int type, int port, int (*accepted)(mc_config_t *, conn_socket_t *))
{
    listener_t *p = l;

    if (type < 1 || type > 2)
        return NULL;
    if (p == NULL) {
        p = malloc(sizeof(*p));
        if (p == NULL)
            return NULL;
    }
    p->type = type;
    p->port = port;
    p->accepted = accepted;
    p->f8 = 0;
    return p;
}

conn_socket_t *listener_create(int port, int (*accepted)(mc_config_t *, conn_socket_t *))
{
    listener_t *l;
    conn_socket_t *sock;

    l = listener_init(NULL, 1, port, accepted);
    if (l == NULL)
        return NULL;
    sock = conn_socket_init(NULL, 1, listener_receive);
    if (sock == NULL) {
        free(l);
        return NULL;
    }
    sock->closing = 0x10;
    sock->priv = l;
    sock->activate = listener_activate;
    return sock;
}

int listener_activate(mc_config_t *config, conn_socket_t *sock)
{
    struct sockaddr_in addr;
    int on = 1;
    struct protoent *proto;

    if (mc_signals & 1) {
        proto = getprotobyname("tcp");
        if (proto == NULL) {
            MC_DEBUG(0, 4, "unable to get protocol entry\n");
            return -1;
        }
        sock->fd = socket(AF_INET, SOCK_STREAM, proto->p_proto);
        if (sock->fd < 0) {
            mc_print(0, "creating socket : %s\n", strerror(errno));
            return -1;
        }
        if (fcntl(sock->fd, F_SETFL, O_NONBLOCK | O_RDWR) == -1)
            mc_print(0, "fcntl failed\n");
        sock->flags |= 1;
        memset(&addr, 0, sizeof(addr));
        addr.sin_family = AF_INET;
        addr.sin_port = htons((unsigned short)((listener_t *)sock->priv)->port);
        addr.sin_addr.s_addr = htonl(INADDR_ANY);
        if (setsockopt(sock->fd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on)) != 0)
            MC_DEBUG(0, 4, "SO_REUSEADDR %d : %s\n", sock->fd, strerror(errno));
        if (bind(sock->fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
            MC_DEBUG(0, 4, "bind %d : %s\n", sock->fd, strerror(errno));
            return -1;
        }
        if (listen(sock->fd, 0) == -1) {
            MC_DEBUG(0, 4, "listen %d : %s\n", sock->fd, strerror(errno));
            return -1;
        }
        sock->flags |= 2;
        mc_print(0, "listener on port %d active, fd=%d\n", ((listener_t *)sock->priv)->port, sock->fd);
    }
    return 0;
}
