/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-reorder-blocks -fno-strict-aliasing -fno-gcse */
#include "dun.h"

struct io_config {
    int (*callback)(int *event, struct dun *self);
    void *ctx;
};

void *dun_Open(const char *path, void *ctx)
{
    struct io_config config;

    config.callback = dun_io_callback;
    config.ctx = ctx;
    return _io_open(path, &config);
}
