#include "sse.h"

typedef struct {
    char pad[16];
    int f16;
    char pad2[8];
    int f28;
    char pad3[16];
    MStream s;
    char pad4[0xf0 - 48 - sizeof(MStream)];
    int ff0;
    int ff4;
} Rd;

static int check_fields(Rd *c, int k, int m);
static int check_size(Rd *c, int len);
extern int fn_1f32c(Rd *c, int k, int count, signed char *types, int *out) __asm__("FUN_0001f32c");
extern int fn_1ec34(Rd *c, int sum) __asm__("FUN_0001ec34");
static int read_typed(MStream *s, int count, signed char *types, int *vals, char *base, int *psum, int *psum2, int *rem);

int read_types(Rd *c, int count, signed char *types, int *vals, char *e)
{
    int len;
    int sum;
    int rem;
    int ret, k;
    int *p;

    if (e == 0 || vals == 0 || types == 0)
        ret = 0x101;
    else {
        ret = check_fields(c, 10, 11);
        if (ret == 0 && c->f28 != 1)
            ret = 0x30d;
    }
    if (ret == 0) {
        len = 0;
        k = c->f16;
        ret = fn_1f32c(c, k, count, types, &len);
        if (ret == 0) {
            ret = check_size(c, len);
            if (ret == 0) {
                sum = 0;
                p = 0;
                rem = 1;
                if (k == 10)
                    p = &sum;
                ret = read_typed(&c->s, count, types, vals, e, &sum, p, &rem);
                if (ret == 0) {
                    ret = fn_1ec34(c, sum);
                    if (ret == 0)
                        c->ff4 = 1;
                }
            }
        }
        c->ff0 = ret;
    }
    return ret;
}
