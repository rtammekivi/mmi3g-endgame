/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

int Lex_Get(void *a, void *b, void *c, void *d, void *e, void *f, void *g)
{
    int x;
    int y;

    return LexFind_Get(a, b, c, &y, d, e, &x, f, g);
}
