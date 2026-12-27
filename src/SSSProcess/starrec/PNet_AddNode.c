/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer -fno-if-conversion */
#include "signal.h"

int PNet_AddNode(struct PNet *net)
{
    struct PNetNode *node;
    int i;
    int err = DynBuf_AddItem(&net->nodes, &net->size, &net->count, sizeof(struct PNetNode), 10, "AddNewPNetNode");

    if (err != 0)
        return err;
    i = net->count - 1;
    node = &net->nodes[i];
    node->child = -1;
    node->next = -1;
    node->f8 = -1;
    node->f16 = 0;
    node->f24 = -1;
    node->scores = 0;
    return 0;
}
