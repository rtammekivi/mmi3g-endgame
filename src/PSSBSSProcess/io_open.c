/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "io.h"

struct io_handle *io_open(const char *path, void *config) __asm__("FUN_081d8018");

struct io_handle *io_open(const char *path, void *config)
{
    char buf[20];
    struct io_node *node = io_root;
    const char *next;
    struct io_handle *h;

    if (*path == '/')
        path++;
    while ((next = io_nextComponent(buf, path)) != 0) {
        node = io_findNode(node, buf);
        if (node->type != 3)
            break;
        node = node->child;
        path = next;
    }
    if (next == 0 || node->type != 2)
        return 0;
    h = node->ops->open(next, config);
    if (h)
        h->ops = node->ops;
    return h;
}
