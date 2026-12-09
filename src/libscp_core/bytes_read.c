#include "scp.h"

typedef struct ByteSrc {
    int a0;
    void *buf;
    int a8[2];
    int cap;
} ByteSrc;

int sByteSrc_Avail(ByteSrc *s) __asm__("FUN_00022f06");
char sByteSrc_Next(ByteSrc *s) __asm__("FUN_00022f42");
int sByteSrc_Read(ByteSrc *s, char *out) __asm__("FUN_00022f70");

int sByteSrc_Read(ByteSrc *s, char *out)
{
    int n;

    if (s == NULL) {
        return 7;
    }
    if (out == NULL) {
        return 4;
    }
    if (s->buf == NULL) {
        return 8;
    }
    if (s->cap <= 1) {
        return 9;
    }
    n = sByteSrc_Avail(s);
    if (n <= 0) {
        return 9;
    }
    while (--n != -1) {
        *out++ = sByteSrc_Next(s);
    }
    *out = 0;
    return 0;
}
