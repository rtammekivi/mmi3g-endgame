/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

int LexFind_HasNext(struct LexFind *find, int *more)
{
    if (find == 0 || more == 0)
        return 20737;
    *more = find->pos != find->span.end;
    return 0;
}
