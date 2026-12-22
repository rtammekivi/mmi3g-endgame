/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

void GdmRes_FreeNodes(struct GdmRes *res, struct GdmResNode *node)
{
    struct GdmResNode *next;

    while (node != 0) {
        GdmRes_Release(res, &node->name);
        switch (node->type) {
        case 0:
        case 1:
            GdmRes_Release(res, &node->value);
            break;
        case 2:
            GdmRes_FreeNodes(res, node->child);
            break;
        }
        next = node->next;
        GdmResPool_Put(res->nodePool, &node);
        node = next;
    }
}
