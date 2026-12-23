/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

int Lex_Get(struct LexFind *find, const unsigned short *word, int len, void *a, void *b, void *c, int compound)
{
    int x;
    int y;

    return LexFind_Get(find, word, len, &y, a, b, &x, c, compound);
}
