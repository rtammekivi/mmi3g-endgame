/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

void LexCols_Free(struct LexCols **handle)
{
    struct LexCols *cols = *handle;

    if (cols != 0) {
        LEX_FREE(cols->d);
        LEX_FREE(cols->c);
        LEX_FREE(cols->b);
        LEX_FREE(cols->a);
        LEX_FREE(*handle);
    }
}
