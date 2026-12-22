/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

void TextNode_FreeList(struct TextNode **list)
{
    struct TextNode *node = *list;
    struct TextNode *old;

    while (node != 0) {
        internStarRec_PAL_free(node->text);
        node->text = 0;
        old = node;
        node = node->next;
        internStarRec_PAL_free(old);
    }
    *list = 0;
}
