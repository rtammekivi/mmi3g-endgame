/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

int LexCols_Grow(struct LexCols *cols, int index)
{
    if (cols->size > index)
        return 0;
    cols->size = index + 1;
    cols->right = internStarRec_PAL_realloc(cols->right, cols->size * 2);
    if (cols->right == 0)
        return 0xc910;
    cols->mid = internStarRec_PAL_realloc(cols->mid, cols->size * 2);
    if (cols->mid == 0)
        return 0xc910;
    cols->left = internStarRec_PAL_realloc(cols->left, cols->size * 2);
    if (cols->left == 0)
        return 0xc910;
    return 18822;
}
