#include "sse.h"

typedef struct {
    float *f0;
    short f4;
} Vec;

int mem_bytes(SseMem *m, int n, void **out);
typedef struct {
    void *f0;
    short f4;
    short f6;
} Buf;

int clear_vec2(Buf *b);

int vec_new2(SseMem *m, int n, Vec **out)
{
    int ret = 0x101;
    Vec *v;

    if (out != 0) {
        if (n >= 0) {
            ret = mem_bytes(m, 8, (void **)out);
            if (ret == 0) {
                v = *out;
                v->f4 = n;
                if (n > 0)
                    ret = mem_alloc(m, n << 2, 4, (void **)v);
                if (ret == 0)
                    ret = clear_vec2((Buf *)v);
            }
        } else
            ret = 0x115;
    }
    return ret;
}
