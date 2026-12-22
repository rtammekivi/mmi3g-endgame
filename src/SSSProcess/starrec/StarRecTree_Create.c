/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

struct StarRecTree *StarRecTree_Create(int size)
{
    struct StarRecTree *tree;
    struct StarRecNode *node;
    struct StarRecCand *cand;
    int i;

    tree = internStarRec_PAL_calloc(1, sizeof(struct StarRecTree));
    if (tree == 0)
        return 0;
    tree->f0 = -1;
    tree->f4 = -1;
    tree->root = -1;
    tree->maxNodes = size * 2;
    tree->nnodes = 0;
    node = tree->nodes = internStarRec_PAL_calloc(tree->maxNodes, sizeof(struct StarRecNode));
    if (node == 0) {
        StarRecTree_Free(&tree);
        return 0;
    }
    tree->words = internStarRec_PAL_calloc(tree->maxNodes, sizeof(int));
    if (tree->words == 0) {
        StarRecTree_Free(&tree);
        return 0;
    }
    for (i = 0; i < tree->maxNodes; i++) {
        node[i].child = -1;
        node[i].prev = -1;
        node[i].next = i + 1;
    }
    tree->f20 = 0;
    tree->nsyms = 0;
    tree->maxSyms = size * 10;
    if ((tree->syms = internStarRec_PAL_calloc(tree->maxSyms, sizeof(short))) == 0) {
        StarRecTree_Free(&tree);
        return 0;
    }
    tree->maxCands = size;
    tree->maxLinks = size;
    tree->ncands = 0;
    cand = tree->cands = internStarRec_PAL_calloc(size, sizeof(struct StarRecCand));
    if (cand == 0) {
        StarRecTree_Free(&tree);
        return 0;
    }
    for (i = 0; i < size; i++)
        cand[i].end = -1;
    tree->used = 1;
    return tree;
}
