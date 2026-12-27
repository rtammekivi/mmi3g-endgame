/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-rerun-cse-after-loop -funswitch-loops -fweb */
#include <stdio.h>
#include <string.h>
#include "tokenizer.h"

void skipDelims(CTokenizer *t)
{
    if (!t->mValid)
        return;
    while (t->mBuf[t->mPos]) {
        int i = 0;
        int found = 0;
        while (!found && t->mDelims[i]) {
            if (t->mBuf[t->mPos] == t->mDelims[i])
                found = 1;
            i++;
        }
        if (!found)
            break;
        t->mPos++;
        if (!t->mLenient)
            break;
    }
}

void tokSkip(CTokenizer *t)
{
    if (!t->mValid)
        return;
    int found = 0;
    if (!t->mBuf[t->mPos]) {
        t->mValid = 0;
        return;
    }
    while (!found && t->mBuf[t->mPos]) {
        int i = 0;
        while (!found && t->mDelims[i]) {
            if (t->mBuf[t->mPos] == t->mDelims[i])
                found = 1;
            i++;
        }
        if (!found)
            t->mPos++;
    }
    t->mCount++;
    skipDelims(t);
}

float tokReadFloat(CTokenizer *t) __asm__("FUN_08081110");
float tokReadFloat(CTokenizer *t)
{
    float v;
    if (!t->mValid)
        return 0.0f;
    v = 0.0f;
    if (sscanf(t->mBuf + t->mPos, " %f", &v) != 1) {
        t->mValid = 0;
        return 0.0f;
    }
    tokSkip(t);
    return v;
}

char tokReadChar(CTokenizer *t) __asm__("FUN_080811ec");
char tokReadChar(CTokenizer *t)
{
    if (!t->mValid)
        return 0;
    char c;
    if (t->mBuf[t->mPos]) {
        c = t->mBuf[t->mPos];
        t->mPos++;
        t->mCount++;
        skipDelims(t);
    } else {
        c = 0;
        t->mValid = 0;
    }
    return c;
}

char tokPeekChar(CTokenizer *t) __asm__("FUN_08081230");
char tokPeekChar(CTokenizer *t)
{
    if (!t->mValid)
        return 0;
    char c;
    if (t->mBuf[t->mPos]) {
        c = t->mBuf[t->mPos];
    } else {
        c = 0;
        t->mValid = 0;
    }
    return c;
}

char *tokQuoted(CTokenizer *t, char *dst, int size) __asm__("FUN_08081258");
char *tokQuoted(CTokenizer *t, char *dst, int size)
{
    int n;
    int esc;
    memset(dst, 0, size);
    if (!t->mValid)
        return 0;
    if (!t->mBuf[t->mPos]) {
        t->mValid = 0;
        return 0;
    }
    while (t->mBuf[t->mPos]) {
        if (t->mBuf[t->mPos] == '"') {
            t->mPos++;
            break;
        }
        t->mPos++;
    }
    n = 0;
    if (!t->mBuf[t->mPos])
        goto fail;
    esc = 0;
    goto loop;
end:
    tokSkip(t);
    return dst;
loop:
    do {
        if (!esc && t->mBuf[t->mPos] == '"')
            goto end;
        if (n >= size) {
            t->mValid = 0;
            return 0;
        }
        if (esc) {
            switch (t->mBuf[t->mPos]) {
            case 't':
                dst[n++] = '\t';
                break;
            case 'r':
                dst[n++] = '\r';
                break;
            case 'n':
                dst[n++] = '\n';
                break;
            case 'f':
                dst[n++] = '\f';
                break;
            default:
                dst[n++] = t->mBuf[t->mPos];
                break;
            }
            t->mPos++;
            esc = 0;
        } else {
            if (t->mBuf[t->mPos] == '\\')
                esc = 1;
            else
                dst[n++] = t->mBuf[t->mPos];
            t->mPos++;
        }
    } while (t->mBuf[t->mPos]);
    t->mValid = 0;
    return 0;
fail:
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
