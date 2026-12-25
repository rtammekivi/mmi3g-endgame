/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

struct PNetNode *PNet_GetLastChild(struct PNet *net, int index)
{
    int sz = sizeof(struct PNetNode);
    char *nodes = (char *)net->nodes;
    int i = ((struct PNetNode *)(nodes + index * sz))->child;
    struct PNetNode *node = 0;

    if (i < 0)
        return 0;
    for (;;) {
        node = (struct PNetNode *)(nodes + i * sz);
        i = node->next;
        if (i < 0)
            break;
    }
    return node;
}
