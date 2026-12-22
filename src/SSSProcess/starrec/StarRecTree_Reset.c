/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

void StarRecTree_Reset(struct StarRecTree *tree)
{
    int *words = tree->words;
    int i;
    int n;

    if (tree->maxNodes > 0) {
        StarRec_PAL_memset(tree->marks, 0, tree->maxNodes);
        n = tree->maxNodes;
        for (i = 0; i < n; i++)
            words[i] = -1;
    }
}
