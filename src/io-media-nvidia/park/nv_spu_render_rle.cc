/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c memset=0x08045954 */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);
extern "C" void *memset(void *d, int c, unsigned int n);

extern const unsigned char gr_len[256] __asm__("d_0837a38c");
extern const unsigned char gr_fill[4] __asm__("d_082bb26c");

struct gr_slots {
    char pad0[16];
    unsigned short w;
    unsigned short h;
    unsigned short top;
    unsigned short bottom;
};

struct gr_render {
    char pad0[0xbc];
    unsigned char *buf;
    char padc0[0xc4 - 0xc0];
    unsigned char *bufs[9];
    int cur;
    char padec[0x343fc - 0xec];
    gr_slots slots;
};

int gr_render_rle(gr_render *r) __asm__("FUN_081f0260");

int gr_render_rle(gr_render *r)
{
    unsigned int bits = 0;
    unsigned short line = 0;
    unsigned short w = r->slots.w;
    unsigned char *data = r->buf;
    unsigned short h = r->slots.h;
    int row = 0;
    int o = 0;
    unsigned char *out = r->bufs[r->cur];
    unsigned int n = 32;
    unsigned short x = 0;
    unsigned char fill[4];
    memcpy(fill, gr_fill, 4);
    if (!r->bufs)
        return 0x10000;
    int pos = r->slots.top;
    while (line < h) {
        while (n > 16) {
            n -= 8;
            bits |= data[pos++] << n;
        }
        int k;
        unsigned short run;
        unsigned int c;
        if (bits >> 24) {
            k = gr_len[bits >> 24];
            c = (bits >> (32 - k)) & 3;
            run = (bits >> (34 - k)) & (unsigned char)((1 << (k >> 1)) - 1);
        } else {
            c = (bits >> 16) & 3;
            run = w;
            k = 16;
        }
        bits <<= k;
        __asm__ ("" : "+r" (bits));
        n += k;
        if (__builtin_expect(x + run > w, 0))
            run = w - x;
        while ((x & 3) && run) {
            switch (x & 3) {
            case 1:
                out[o] |= c << 4;
                break;
            case 2:
                out[o] |= c << 2;
                break;
            case 3:
                out[o++] |= c;
                break;
            }
            run--;
            x++;
        }
        if (run >> 2) {
            memset(out + o, fill[c], run >> 2);
            o += run >> 2;
            x += (run >> 2) * 4;
            run &= 3;
        }
        while (run--) {
            switch (x & 3) {
            case 0:
                out[o] = c << 6;
                break;
            case 1:
                out[o] |= c << 4;
                break;
            case 2:
                out[o] |= c << 2;
                break;
            }
            x++;
        }
        if (x >= w) {
            x = 0;
            line++;
            row += 0x168;
            if (line == (h + 1) >> 1) {
                pos = r->slots.bottom;
                bits = 0;
                row = 0xb4;
                n = 32;
            }
            o = row;
            if (n & 7) {
                bits <<= 4;
                n += 4;
            }
        }
    }
    return 0;
}
