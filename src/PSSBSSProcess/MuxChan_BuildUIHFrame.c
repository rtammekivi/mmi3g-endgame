/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "muxchan.h"

int MuxChan_BuildUIHFrame(struct MuxChan *c, unsigned char *out, int *outlen) __asm__("FUN_0815d3cc");

int MuxChan_BuildUIHFrame(struct MuxChan *c, unsigned char *out, int *outlen)
{
    int ret = 0;
    unsigned char *p;
    unsigned int n;
    int hdr;
    struct MuxRing *r = &c->tx;
    unsigned char *f;

    if (r->empty == 0) {
        f = out;
        out[0] = 0xf9;
        out[1] = (unsigned char)c->dlci << 2 | 3;
        out[2] = 0xef;
        n = r->count;
        if (n > c->maxlen)
            n = c->maxlen;
        if (n < 128) {
            out[3] = (unsigned char)n * 2 | 1;
            hdr = 3;
            p = out + 4;
        } else {
            out[3] = (unsigned char)n * 2;
            out[4] = 1;
            hdr = 4;
            p = out + 5;
        }
        n = MuxRing_Read(&c->tx, p, n);
        p += n;
        *p++ = Mux_CalcFCS(f + 1, hdr);
        *p++ = 0xf9;
        ret = 1;
        *outlen = p - out;
    }
    if (ret == 0)
        *outlen = 0;
    return ret;
}
