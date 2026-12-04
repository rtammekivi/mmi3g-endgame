/* asmtree-cflags: -gcc=2.95 -qnx -O2 -fno-function-cse */
#include <stddef.h>

struct mpega_hdr {
    int sync;
    int id;
    int layer;
    int prot;
    int bitrate;
    int rate;
    int pad;
    int priv;
    int mode;
    int modeext;
    int copyright;
    int original;
    int emphasis;
};

int mpega_frame_bytes(unsigned char *h) __asm__("FUN_0808f780");
int mpega_sync_frame_size(unsigned char *h, int len) __asm__("FUN_08090520");

int FUN_08090600(unsigned char *buf, int len, int *offset, unsigned char *ref)
{
    struct mpega_hdr hdr;
    int next = 0;
    int i, n, j, m;
    unsigned char *q;

    if (buf == NULL)
        return 22;
    len -= 4;
    for (i = 0; i <= len; i++) {
        if (buf[i] != 0xff || ((buf[i + 1] & 0xf0) != 0xf0 && ((buf[i + 1] & 0xf8) != 0xe0 || ((buf[i + 1] & 6) >> 1) != 1)))
            continue;
        hdr.id = (buf[i + 1] >> 3) & 1;
        hdr.layer = (buf[i + 1] & 6) >> 1;
        hdr.prot = buf[i + 1] & 1;
        hdr.bitrate = (buf[i + 2] & 0xf0) >> 4;
        hdr.rate = (buf[i + 2] & 0xc) >> 2;
        hdr.pad = (buf[i + 2] >> 1) & 1;
        hdr.priv = buf[i + 2] & 1;
        hdr.mode = (buf[i + 3] & 0xc0) >> 6;
        hdr.modeext = (buf[i + 3] & 0x30) >> 4;
        hdr.copyright = (buf[i + 3] & 8) >> 3;
        hdr.original = (buf[i + 3] & 4) >> 2;
        hdr.emphasis = buf[i + 3] & 3;
        if (hdr.bitrate == 15 || hdr.rate == 3 || hdr.emphasis == 2 || hdr.layer <= 0 || hdr.layer > 3)
            continue;
        n = mpega_frame_bytes(buf + i);
        if (n != 0 && i + n + 4 <= len) {
            j = i + n;
            m = len - j;
            if (m > n + 4)
                m = n + 4;
            q = buf + j;
            if (buf[i] != q[0] || (buf[i + 1] & 0xfe) != (q[1] & 0xfe) || (buf[i + 3] & 15) != (q[3] & 15))
                continue;
            if (FUN_08090600(q, m, &next, ref) != 0)
                continue;
            if (next != 0)
                continue;
        } else if (n == 0) {
            if (hdr.bitrate != 0)
                continue;
            if (mpega_sync_frame_size(buf + i, len - i) <= 1)
                continue;
        } else if (ref != NULL) {
            if (buf[i] != ref[0] || (buf[i + 1] & 0xfe) != (ref[1] & 0xfe) || (buf[i + 3] & 15) != (ref[3] & 15))
                continue;
        }
        if (offset)
            *offset = i;
        return 0;
    }
    return -1;
}
