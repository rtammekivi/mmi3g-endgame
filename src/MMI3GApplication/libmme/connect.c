/* cflags: -gcc=2.95 -O1 -fno-delayed-branch */
#include "mme_client.h"

mme_hdl_t *mme_connect(const char *path, int flags)
{
    mme_hdl_t *hdl;

    if ((hdl = calloc(1, sizeof(*hdl))) != 0) {
        if ((hdl->fd = open(path, flags | 2)) != -1)
            return hdl;
        free(hdl);
    }
    return 0;
}

int mme_disconnect(mme_hdl_t *hdl)
{
    close(hdl->fd);
    free(hdl);
    return 0;
}
