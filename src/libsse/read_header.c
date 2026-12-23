#include "sse.h"
#include <string.h>

typedef struct {
    int f0;
    int f4[9];
    int f40;
    int f44;
    MStream s;
    short cnt;
    void *f80[40];
    int ff0;
    int ff4;
} Rd;

static int check_params(Rd *c, int a, int b);
int mstream_read32(MStream *s, void *dst);
int mstream_skip4(MStream *s, int n);
int mstream_read32n(MStream *s, char *dst, int n);
int mstream_read8(MStream *s, void *dst, int n);
int mstream_getc(MStream *s, char *c);

int read_header(Rd *c, int *hdr, char *buf, int size)
{
    char ch;
    int magic, length, check;
    int ret, i, sum, n;
    MStream *s;
    unsigned char *b;

    ret = check_params(c, 1, 0);
    if (ret == 0) {
        s = &c->s;
        if (hdr == 0)
            ret = 0x101;
        else if (mstream_read32(s, &magic) != 1)
            ret = 0x30b;
        else if ((magic & ~0xff) == 0x0a0d0a00 && magic == (magic & ~0xff)) {
            hdr[1] = ret;
            if (mstream_read32(s, hdr) != 1)
                ret = 0x309;
            else if (mstream_skip4(s, 1) != 1)
                ret = 0x309;
            else if (mstream_read32n(s, (char *)(hdr + 2), 7) != 7)
                ret = 0x309;
            else if (mstream_read32(s, &length) != 1)
                ret = 0x309;
            else if (mstream_read32(s, &check) != 1)
                ret = 0x309;
            else {
                n = hdr[0];
                sum = magic + length;
                b = (unsigned char *)hdr;
                for (i = 0; i < 36; i++)
                    sum += b[i];
                if (buf == 0) {
                    for (i = 0; i < n; i++) {
                        if (mstream_getc(s, &ch) != 1) {
                            ret = 0x309;
                            i = n;
                        } else
                            sum += (unsigned char)ch;
                    }
                } else if (n >= size)
                    ret = 0x304;
                else if (mstream_read8(s, buf, n) != n)
                    ret = 0x309;
                else {
                    buf[n] = 0;
                    b = (unsigned char *)buf;
                    for (i = 0; i < n; i++)
                        sum += b[i];
                }
                if (ret == 0) {
                    if (sum != check)
                        ret = 0x308;
                    else {
                        hdr[1] = (int)buf;
                        c->f0 = magic;
                        c->f40 = length;
                        c->f44 = sum;
                        memcpy(c->f4, hdr, 36);
                        c->ff4 = 0;
                    }
                }
            }
        } else
            ret = 0x30c;
    }
    return ret;
}
