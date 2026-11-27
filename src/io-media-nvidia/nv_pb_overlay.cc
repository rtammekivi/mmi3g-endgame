/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct nv_pb_layer {
    unsigned char x0;
    unsigned char x1;
    unsigned char flags;
    char pad3;
    unsigned short fmt;
    unsigned short x;
    unsigned short y;
    char pada[2];
    short *off;
    char pad10[32 - 16];
    int swap;
    unsigned int ctl;
};

int nv_pb_overlay(unsigned int *pb, nv_pb_layer *s) __asm__("FUN_0815efa0");
int nv_pb_overlay(unsigned int *pb, nv_pb_layer *s)
{
    unsigned int m = 0x200000;
    unsigned int ctl = s->ctl;
    if (s->flags & 2) {
        pb[0] = ((s->off[0] & 1) << 26) | ((s->off[1] & 1) << 25) | 0xd1180000;
        pb[1] = ((s->y + (s->off[1] >> 1)) << 12) | (s->x + (s->off[0] >> 1)) | 0xe0000000;
        pb += 2;
        m |= 0x8000000;
    }
    if (s->flags & 4) {
        pb[0] = ((s->off[2] & 1) << 26) | ((s->off[3] & 1) << 25) | m | 0xd1080000;
        pb[1] = ((s->y + (s->off[3] >> 1)) << 12) | (s->x + (s->off[2] >> 1)) | 0xe0000000;
        pb += 2;
    }
    pb[0] = ((s->fmt >> 2) << 24) | (s->swap << 23) | ctl | 0x90080000;
    pb[1] = (s->y << 12) | s->x | 0xa0000000;
    pb += 2;
    if (s->flags & 2) {
        pb[0] = (((s->off[0] / 2) & 1) << 26) | (((s->off[1] / 2) & 1) << 25) | 0xc1180000;
        pb[1] = (((s->y >> 1) + ((short)(s->off[1] / 2) >> 1)) << 12) | (((s->x >> 1) + ((short)(s->off[0] / 2) >> 1)) << 1) | 0xe0000000;
        pb += 2;
    }
    if (s->flags & 4) {
        pb[0] = (((s->off[2] / 2) & 1) << 26) | (((s->off[3] / 2) & 1) << 25) | m | 0xc1080000;
        pb[1] = (((s->y >> 1) + ((short)(s->off[3] / 2) >> 1)) << 12) | (((s->x >> 1) + ((short)(s->off[2] / 2) >> 1)) << 1) | 0xe0000000;
        pb += 2;
    }
    pb[0] = ((s->fmt & 3) << 26) | ctl | 0x80080000;
    pb[1] = ((s->y >> 1) << 12) | s->x | 0xa0000000;
    return (s->flags & 6) == 6 ? 12 : 8;
}
