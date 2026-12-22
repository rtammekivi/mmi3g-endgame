#include <stdlib.h>
#include "conn.h"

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
