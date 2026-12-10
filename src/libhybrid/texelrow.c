#include "vgi.h"

typedef struct VGITexelSpan {
    VGIColor16 *out;
    int count;
    int pos;
    int step;
    int src;
    int packed;
    int shift;
} VGITexelSpan;

typedef struct VGITexelFormat {
    int unk[2];
    int type;
} VGITexelFormat;

extern VGIColor16 vgiTexelMip(int src, int x, int y, int shift, unsigned short t, int type, int flag) __asm__("FUN_00043c2c");

__attribute__((visibility("hidden"))) void vgiTexelRow(void *unused, VGITexelFormat *f, VGITexelSpan *s)
{
    VGIColor16 *out = s->out;
    int level = s->packed >> 14;
    int unit = 1 << (8 - level);
    unsigned short t = *(unsigned short *)&s->packed & 0x3fff;
    int pos = s->pos;
    int wrap = f->type == 0x1c00;
    int i;

    for (i = 0; i < s->count; i++) {
        int v = pos;

        if (wrap) {
            v = pos << s->shift;
            if ((v >> s->shift) != pos) {
                v = ~(pos >> 31);
                v ^= 0xc0000000;
            }
        }
        out[i] = vgiTexelMip(s->src, v, unit, level, t, f->type, 1);
        pos += s->step;
    }
}
