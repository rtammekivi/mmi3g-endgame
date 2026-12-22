/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

int LexCols_Grow(struct LexCols *cols, int index)
{
    if (cols->size > index)
        return 0;
    cols->size = index + 1;
    cols->a = internStarRec_PAL_realloc(cols->a, cols->size * 2);
    if (cols->a == 0)
        return 0xc910;
    cols->b = internStarRec_PAL_realloc(cols->b, cols->size * 2);
    if (cols->b == 0)
        return 0xc910;
    cols->c = internStarRec_PAL_realloc(cols->c, cols->size * 2);
    if (cols->c == 0)
        return 0xc910;
    return 18822;
}
