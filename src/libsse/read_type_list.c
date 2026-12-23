#include "sse.h"

typedef struct {
    char pad[48];
    MStream s;
} Rd;

int mstream_getc(MStream *s, signed char *v);
int mstream_read32(MStream *s, void *dst);
static int mask_a(int n);
static int mask_test(int n);

int read_type_list(Rd *c, int kind, int count, signed char *types, int *out)
{
    signed char b;
    int num;
    int v;
    int size, total, n, ret, i, type;
    MStream *s;
    unsigned char sum;

    ret = 0;
    num = 0;
    total = 0;
    s = &c->s;
    if (mstream_read32(s, &num) != 1)
        ret = 0x309;
    else if (count != num)
        ret = 0x303;
    if (ret == 0) {
        if (kind == 11) {
            sum = count + ((unsigned)count >> 8) + ((unsigned)count >> 16) + ((unsigned)count >> 24);
            for (i = 0; i < count && ret == 0; i++) {
                if (mstream_getc(s, &b) != 1)
                    ret = 0x309;
                else {
                    type = b;
                    if (type != types[i])
                        ret = 0x303;
                    else if ((size = mask_a(type)) == 0)
                        ret = 0x303;
                    else {
                        sum += b;
                        n = 1;
                        if (mask_test(type)) {
                            i++;
                            if (mstream_getc(s, &b) != 1)
                                ret = 0x309;
                            else if (i == count || types[i] > b)
                                ret = 0x303;
                            else {
                                types[i] = b;
                                sum += b;
                                n = -b;
                            }
                        }
                        total += size * n;
                    }
                }
            }
            if (ret == 0) {
                if (mstream_getc(s, &b) != 1)
                    ret = 0x309;
                else if ((unsigned char)b != sum)
                    ret = 0x308;
            }
        } else {
            for (i = 0; i < count && ret == 0; i++) {
                if (mstream_read32(s, &v) != 1)
                    ret = 0x309;
                else {
                    type = v;
                    if (type != types[i])
                        ret = 0x303;
                    else if ((size = mask_a(type)) == 0)
                        ret = 0x303;
                    else {
                        n = 1;
                        if (mask_test(type)) {
                            i++;
                            if (mstream_read32(s, &v) != 1)
                                ret = 0x309;
                            else if (i == count)
                                ret = 0x303;
                            else if (types[i] > v)
                                ret = 0x303;
                            else {
                                types[i] = v;
                                n = -(signed char)v;
                            }
                        }
                        total += size * n;
                    }
                }
            }
        }
    }
    *out = total;
    return ret;
}
