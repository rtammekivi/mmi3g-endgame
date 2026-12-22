/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

void StarRecTree_Free(struct StarRecTree **handle)
{
    struct StarRecTree *tree = *handle;

    if (tree != 0) {
        STARREC_FREE(tree->nodes);
        STARREC_FREE(tree->words);
        STARREC_FREE(tree->syms);
        STARREC_FREE(tree->links);
        STARREC_FREE(tree->cands);
        STARREC_FREE(tree->marks);
        tree->nnodes = 0;
        tree->maxNodes = 0;
        tree->nsyms = 0;
        tree->maxSyms = 0;
        STARREC_FREE(*handle);
    }
}
