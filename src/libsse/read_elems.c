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
static int mem_alloc(SseMem *m, int size, int count, void **out);
static void pool_free(SseMem *m, void *b);
extern int fn_1ead4(Rd *c, void *p) __asm__("FUN_0001ead4");

int read_elems(SseMem *pool, Rd *c, void **pp, int size, int a, int b, ReadFn cb)
{
    int ret, n;

    ret = 0;
    if (pp == 0)
        ret = 0x101;
    else {
        *pp = 0;
        ret = check_fields(c, a, b);
        if (ret == 0) {
            ret = check_size(c, 0);
            if (ret == 0) {
                if (c->cnt > 39)
                    ret = 0x100;
                if (ret == 0) {
                    n = c->f28;
                    if (mem_alloc(pool, n, size, pp) == 0) {
                        __asm__ volatile ("" : : "r"(size));
                        ret = 0x309;
                        if (cb(&c->s, *pp, n) == n) {
                            ret = fn_1ead4(c, *pp);
                            c->ff4 = 1;
                        }
                        if (ret != 0) {
                            pool_free(pool, *pp);
                            *pp = 0;
                        } else
                            c->f80[c->cnt++] = *pp;
                        c->ff0 = ret;
                    }
                }
            }
        }
    }
    return ret;
}
