#include <errno.h>
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include "conn.h"
#include "mc_log.h"

typedef struct announce {
    int type;
    char name[32];
} announce_t;

typedef struct udp_priv {
    int f0[4];
    int address_len;
    int protocol;
    int f18;
} udp_priv_t;

int announce_set_path(conn_t *conn, announce_t *msg, const char *path) __asm__("FUN_08058ba0");
int udp_fail(mc_config_t *config, conn_socket_t *sock, const char *text) __asm__("FUN_08058c00");
int udp_receive(mc_config_t *config, conn_socket_t *sock) __asm__("FUN_08058f40");
int udp_activate(mc_config_t *config, conn_socket_t *sock) __asm__("FUN_080594a0");
int udp_closed(mc_config_t *config, conn_socket_t *sock) __asm__("FUN_08059720");
unsigned int udp_timeout(mc_config_t *config, conn_socket_t *sock, unsigned int now) __asm__("FUN_080597e0");
conn_socket_t *udp_socket_create(int port) __asm__("FUN_08059ae0");
conn_socket_t *conn_socket_init(conn_socket_t *sock, unsigned char closing, int (*receive)(mc_config_t *, conn_socket_t *)) __asm__("FUN_08056060");

int announce_set_path(conn_t *conn, announce_t *msg, const char *path)
{
    if (msg == NULL || path == NULL || conn == NULL)
        return EINVAL;
    msg->type = 1;
    snprintf(msg->name + conn->desc->f10, sizeof(msg->name) - conn->desc->f10, "/%s", path);
    return 0;
}

int udp_fail(mc_config_t *config, conn_socket_t *sock, const char *text)
{
    mc_print(0, "udp: %s\n", text);
    if (sock->flags & 1)
        sock->flags ^= 1;
    if (sock->flags & 2)
        sock->flags ^= 2;
    sock->flags |= 0x40;
    config->overrun |= 0x40;
    return -1;
}

int udp_closed(mc_config_t *config, conn_socket_t *sock)
{
    if (sock != NULL) {
        shutdown(sock->fd, 2);
        close(sock->fd);
        MC_DEBUG(1, 0x40000, "udp: broadcaster closed, fd %d\n", sock->fd);
    }
    if (sock->conn != NULL)
        sock->conn->udp = NULL;
    MC_DEBUG(1, 0x40000, "udp: broadcaster clean_up\n");
    mc_signals |= 0x10;
    return 0;
}

conn_socket_t *udp_socket_create(int port)
{
    udp_priv_t *priv;
    conn_socket_t *sock;
    struct protoent *proto;

    priv = malloc(sizeof(*priv));
    if (priv == NULL)
        return NULL;
    sock = conn_socket_init(NULL, 0x81, udp_receive);
    if (sock == NULL) {
        free(priv);
        return NULL;
    }
    sock->priv = priv;
    priv->address_len = 16;
    proto = getprotobyname("udp");
    if (proto == NULL) {
        free(priv);
        free(sock);
        return NULL;
    }
    priv->protocol = proto->p_proto;
    sock->activate = udp_activate;
    sock->closed = udp_closed;
    sock->timeout = udp_timeout;
    mc_print(0, "udp: broadcaster created\n");
    return sock;
}
