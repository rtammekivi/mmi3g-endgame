#include <fcntl.h>
#include <unistd.h>
#include "conn.h"

conn_socket_t *conn_socket_init(conn_socket_t *sock, unsigned char closing, int (*receive)(mc_config_t *, conn_socket_t *)) __asm__("FUN_08056060");
conn_socket_t *device_socket_create(const char *path, int (*receive)(mc_config_t *, conn_socket_t *)) __asm__("FUN_0804e820");

conn_socket_t *device_socket_create(const char *path, int (*receive)(mc_config_t *, conn_socket_t *))
{
    conn_socket_t *sock = NULL;
    int fd;

    if (path != NULL) {
        fd = open(path, O_RDWR);
        if (fd >= 0) {
            sock = conn_socket_init(NULL, 0, receive);
            if (sock == NULL) {
                close(fd);
                return NULL;
            }
            sock->fd = fd;
            sock->flags |= 1;
        }
    }
    return sock;
}
