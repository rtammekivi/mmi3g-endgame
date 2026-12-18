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

static int check_fields(Rd *c, int k, int m);
static int check_size(Rd *c, int len);
static int mem_alloc(SseMem *m, int size, int count, void **out);
static void pool_free(SseMem *m, void *b);
extern int fn_1f32c(Rd *c, int k, int count, signed char *types, int *out) __asm__("FUN_0001f32c");
extern int fn_1ec34(Rd *c, int sum) __asm__("FUN_0001ec34");
static int read_typed(MStream *s, int count, signed char *types, int *vals, char *base, int *psum, int *psum2, int *rem);

int read_array(SseMem *pool, Rd *c, int count, signed char *types, int *vals, int size, void **pp)
{
    int len;
    int sum;
    int rem;
    int ret, k, n, i;
    int *p;
    char *dst;

    ret = 0;
    if (pp == 0 || vals == 0 || types == 0)
        ret = 0x101;
    else {
        *pp = 0;
        ret = check_fields(c, 10, 11);
    }
    if (ret == 0) {
        if (c->cnt > 39)
            ret = 0x100;
        if (ret == 0) {
            len = 0;
            k = c->f16;
            ret = fn_1f32c(c, k, count, types, &len);
            if (ret == 0) {
                ret = check_size(c, len);
                if (ret == 0) {
                    sum = 0;
                    n = c->f28;
                    ret = mem_alloc(pool, n, size, pp);
                    if (ret == 0) {
                        dst = *pp;
                        p = 0;
                        rem = n;
                        if (k == 10)
                            p = &sum;
                        for (i = 0; i < n && ret == 0; i++) {
                            ret = read_typed(&c->s, count, types, vals, dst, &sum, p, &rem);
                            dst += size;
                        }
                        if (ret == 0) {
                            ret = fn_1ec34(c, sum);
                            if (ret == 0) {
                                c->f80[c->cnt++] = *pp;
                                c->ff4 = 1;
                            }
                        }
                        if (ret != 0) {
                            pool_free(pool, *pp);
                            *pp = 0;
                        }
                    }
                }
            }
            c->ff0 = ret;
        }
    }
    return ret;
}
