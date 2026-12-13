#include <string.h>
#include "../tokenizer.h"

char *tokQuoted(CTokenizer *t, char *dst, int size) __asm__("FUN_08081258");
char *tokQuoted(CTokenizer *t, char *dst, int size)
{
    int n;
    int esc;
    memset(dst, 0, size);
    if (!t->mValid)
        return 0;
    if (t->mBuf[t->mPos]) {
        while (t->mBuf[t->mPos]) {
            if (t->mBuf[t->mPos] == '"') {
                t->mPos++;
                break;
            }
            t->mPos++;
        }
        n = 0;
        esc = 0;
        while (t->mBuf[t->mPos]) {
            if (!esc && t->mBuf[t->mPos] == '"') {
                tokSkip(t);
                return dst;
            }
            if (n >= size) {
                t->mValid = 0;
                return 0;
            }
            if (esc) {
                switch (t->mBuf[t->mPos]) {
                case 'r':
                    dst[n++] = '\r';
                    break;
                case 'n':
                    dst[n++] = '\n';
                    break;
                case 't':
                    dst[n++] = '\t';
                    break;
                case 'f':
                    dst[n++] = '\f';
                    break;
                default:
                    dst[n++] = t->mBuf[t->mPos];
                    break;
                }
                esc = 0;
                t->mPos++;
            } else {
                if (t->mBuf[t->mPos] == '\\')
                    esc = 1;
                else
                    dst[n++] = t->mBuf[t->mPos];
                t->mPos++;
            }
        }
    }
    t->mValid = 0;
    return 0;
}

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
