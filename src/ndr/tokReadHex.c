#include <stdio.h>
#include "tokenizer.h"

unsigned long tokReadHex(CTokenizer *t) __asm__("FUN_080810a4");
unsigned long tokReadHex(CTokenizer *t)
{
    unsigned long v;
    if (!t->mValid)
        return 0;
    v = 0;
    if (sscanf(t->mBuf + t->mPos, " %lx", &v) == 1) {
        tokSkip(t);
        return v;
    }
    t->mValid = 0;
    return 0;
}
