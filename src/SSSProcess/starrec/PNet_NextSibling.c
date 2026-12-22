/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

int PNet_NextSibling(struct PNet *net)
{
    int i = net->current;
    struct PNetNode *node = &net->nodes[i];
    int parent;

    while (i >= 0 && node->next < 0) {
        i = node->parent;
        node = &net->nodes[i];
    }
    if (i >= 0 && node->next >= 0) {
        parent = node->parent;
        i = node->next;
        node = &net->nodes[i];
        node->first = -1;
        node->parent = parent;
        net->nodes[parent].first = i;
    }
    net->current = i;
    return 0;
}
