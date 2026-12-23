/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

void LexCols_Free(struct LexCols **handle)
{
    struct LexCols *cols = *handle;

    if (cols != 0) {
        LEX_FREE(cols->marks);
        LEX_FREE(cols->left);
        LEX_FREE(cols->mid);
        LEX_FREE(cols->right);
        LEX_FREE(*handle);
    }
}
