#include "sse.h"

typedef int (*ReadFn)(MStream *s, void *dst, int n);

static int mask_test(unsigned n);
int mstream_read8(MStream *s, void *dst, int n);
void mstream_read16(MStream *s, short *dst, int n);
int mstream_read32n(MStream *s, char *dst, int n);
int mstream_readFloats(MStream *s, float *dst, int n);

int read_typed(MStream *s, int count, signed char *types, int *vals, char *base, int *psum, int *psum2, int *rem)
{
    char buf[512];
    int v;
    int sum;
    ReadFn fn;
    int n, type, size, err, i, j;

    err = 0;
    size = 0;
    sum = *psum;
    fn = 0;
    if (psum2 != 0)
        sum = *psum2;
    for (i = 0; i < count && err == 0; i++) {
        v = vals[i];
        n = 1;
        type = types[i];
        if (mask_test(type)) {
            i++;
            n = -types[i];
            if (n < 1 || n > 127)
                err = 0x303;
        }
        switch (type) {
        case 2:
        case 12:
            fn = (ReadFn)mstream_readFloats;
            size = n * 4;
            break;
        case 3:
        case 4:
        case 13:
        case 14:
            fn = (ReadFn)mstream_read32n;
            size = n * 4;
            break;
        case 5:
        case 6:
        case 15:
        case 16:
            fn = (ReadFn)mstream_read16;
            size = n * 2;
            break;
        case 7:
        case 8:
        case 9:
        case 17:
        case 18:
            fn = (ReadFn)mstream_read8;
            size = n;
            break;
        default:
            err = 0x303;
            break;
        }
        if (err == 0) {
            if (fn(s, buf, n) != n)
                err = 0x309;
        }
        if (err == 0) {
            if (v != -1)
                StarRec_PAL_memcpy(base + v, buf, size);
            if (psum2 == 0) {
                for (j = 0; j < size; j++)
                    sum += (unsigned char)buf[j];
            } else if (*rem > 0) {
                for (j = 0; j < size; j++) {
                    if (*rem > 0) {
                        sum += (unsigned char)buf[j];
                        (*rem)--;
                    } else
                        j = size;
                }
            }
        }
    }
    *psum = sum;
    return err;
}
