/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "io.h"

struct io_node *io_findNode(struct io_node *node, const char *name)
{
    for (; node->type; node++)
        if (strcmp(name, node->name) == 0)
            break;
    return node;
}
