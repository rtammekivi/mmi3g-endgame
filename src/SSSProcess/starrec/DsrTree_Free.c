/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

struct DsrTree {
    struct DsrTree *left;
    struct DsrTree *right;
    int count;
    void *data;
};

void DsrTree_Free(struct DsrTree **tree) __asm__("FUN_080abad8");

void DsrTree_Free(struct DsrTree **tree)
{
    struct DsrTree *node = *tree;

    if (node != 0) {
        node->count = 0;
        if (node->data != 0) {
            internStarRec_PAL_free(node->data);
            node->data = 0;
        }
        if (node->right != 0)
            DsrTree_Free(&node->right);
        if (node->left != 0)
            DsrTree_Free(&node->left);
        internStarRec_PAL_free(*tree);
        *tree = 0;
    }
}
