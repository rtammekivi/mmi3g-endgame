#include "sse.h"

typedef struct {
    char pad[16];
    int f16;
    char pad2[8];
    int f28;
    char pad3[16];
    MStream s;
    short cnt;
    void *f80[40];
    int ff0;
    int ff4;
} Rd;

typedef int (*ReadFn)(MStream *s, void *dst, int n);

static int check_fields(Rd *c, int k, int m);
static int check_size(Rd *c, int len);
extern int fn_1ead4(Rd *c, void *p) __asm__("FUN_0001ead4");

int read_item(Rd *c, void *p, int a, int b, ReadFn cb)
{
    int ret, n;

    ret = 0x101;
    if (p != 0) {
        ret = check_fields(c, a, b);
        if (ret == 0)
            ret = check_size(c, 0);
    }
    if (ret == 0) {
        n = c->f28;
        if (cb(&c->s, p, n) != n)
            ret = 0x309;
        else {
            ret = fn_1ead4(c, p);
            c->ff4 = 1;
        }
        c->ff0 = ret;
    }
    return ret;
}
