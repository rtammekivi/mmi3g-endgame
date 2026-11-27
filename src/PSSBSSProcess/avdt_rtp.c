/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "byteorder.h"

struct rtp_hdr {
    unsigned char v;
    unsigned char p;
    unsigned char m;
    unsigned char pt;
    unsigned short seq;
    unsigned int ts;
    unsigned int ssrc;
    unsigned char cc;
    unsigned int csrc[15];
};

unsigned short rtp_pack(struct rtp_hdr *h, unsigned char *b) __asm__("FUN_0821cab8");
unsigned short rtp_unpack(struct rtp_hdr *h, unsigned char *b) __asm__("FUN_0821cb88");

unsigned short rtp_pack(struct rtp_hdr *h, unsigned char *b)
{
    unsigned i = h->cc;
    int t;

    if (b != 0) {
        t = (h->v << 6 & 0xc0) | (h->p << 5 & 0x20) | (i & 15);
        if (i != 0)
            t |= 16;
        b[0] = t;
        b[1] = h->m << 7 | (h->pt & 127);
        be16_put(b + 2, h->seq);
        be32_put(b + 4, h->ts);
        be32_put(b + 8, h->ssrc);
        for (i = 0; i < h->cc; i++)
            be32_put(b + 12 + 4 * i, h->csrc[i]);
    }
    return i * 4 + 12;
}

unsigned short rtp_unpack(struct rtp_hdr *h, unsigned char *b)
{
    unsigned i = 0;

    h->v = b[0] >> 6;
    h->p = (b[0] & 32) >> 5;
    h->cc = b[0] & 15;
    h->m = b[1] >> 7;
    h->pt = b[1] & 127;
    h->seq = be16_get(b + 2);
    h->ts = be32_get(b + 4);
    h->ssrc = be32_get(b + 8);
    if (b[0] & 16)
        for (; i < h->cc; i++)
            h->csrc[i] = be32_get(b + 12 + i);
    return i * 4 + 12;
}
