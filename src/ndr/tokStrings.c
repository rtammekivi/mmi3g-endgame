/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-rerun-cse-after-loop -funswitch-loops -fweb */
#include <string.h>
#include "tokenizer.h"

char *tokToken(CTokenizer *t, char *dst, int size) __asm__("FUN_080813cc");
char *tokToken(CTokenizer *t, char *dst, int size)
{
    int n;
    memset(dst, 0, size);
    if (!t->mValid)
        return 0;
    if (!t->mBuf[t->mPos]) {
        t->mValid = 0;
        return 0;
    }
    n = 0;
    while (t->mBuf[t->mPos]) {
        int i = 0;
        int found = 0;
        while (!found && t->mDelims[i]) {
            if (t->mBuf[t->mPos] == t->mDelims[i])
                found = 1;
            i++;
        }
        if (found)
            break;
        if (n < size - 1)
            dst[n++] = t->mBuf[t->mPos++];
        else
            t->mPos++;
    }
    tokSkip(t);
    dst[n] = 0;
    return dst;
}
