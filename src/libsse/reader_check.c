#include "sse.h"

typedef struct {
    char pad0[16];
    int kind;
    char pad14[8];
    int dim[3];
    int bytes;
    char pad2c[4];
    MStream s;
} Reader;

extern int mstream_read32(MStream *s, void *dst);
extern int mask_a(int kind);

int reader_check(Reader *r, const void *data)
{
    MStream *const s = &r->s;
    unsigned magic, v;
    int ret;

    ret = 0;
    if (mstream_read32(s, &magic) != 1)
        ret = 0x309;
    else if ((magic & 0xffffff00) == 0x0a0d0a00 && magic == (magic & 0xffffff00)) {
        if (mstream_read32(s, &v) != 1)
            ret = 0x309;
        else if (data != 0) {
            unsigned sum = 0;
            int i, n;

            for (i = 0, n = 0; i < 3 && r->dim[i] != 0; i++)
                n++;
            if (n == 1) {
                int len = r->bytes;
                const int words = len >> 2;
                const unsigned *w = data;
                const unsigned char *b;

                for (i = words; i > 0; i--) {
                    unsigned x = *w++;

                    sum += x & 0xff;
                    sum += (x & 0xff00) >> 8;
                    sum += (x & 0xff0000) >> 16;
                    sum += (x & 0xff000000) >> 24;
                }
                b = (const unsigned char *)w;
                len -= words * 4;
                for (i = 0; i < len; i++)
                    sum += *b++;
            } else if (n == 2) {
                const int size = mask_a(r->kind);
                const int cnt = r->dim[0];
                const int len = r->dim[1] * size;
                const unsigned char *const *rows = data;
                int j;

                for (i = 0; i < cnt; i++) {
                    const unsigned char *b = rows[i];

                    for (j = 0; j < len; j++)
                        sum += *b++;
                }
            } else
                ret = 0x30d;
            if (ret == 0 && sum != v)
                ret = 0x308;
        }
    } else
        ret = 0x30c;
    return ret;
}
