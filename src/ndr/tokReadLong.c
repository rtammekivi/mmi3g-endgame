#include <stdio.h>
#include "tokenizer.h"

long tokReadLong(CTokenizer *t) __asm__("FUN_08081178");
long tokReadLong(CTokenizer *t)
{
    long v;
    if (!t->mValid)
        return 0;
    v = 0;
    if (sscanf(t->mBuf + t->mPos, " %ld", &v) != 1 && t->mLenient) {
        t->mValid = 0;
        return 0;
    }
    tokSkip(t);
    return v;
}
