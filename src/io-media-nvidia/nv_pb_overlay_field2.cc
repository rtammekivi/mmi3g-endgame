/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct nv_pb_layer {
    unsigned char x0;
    unsigned char interlaced;
    unsigned char flags;
    char pad3;
    unsigned short fmt;
    unsigned short x;
    unsigned short y;
    unsigned char field;
    char padb;
    short *off;
    char pad10[20 - 16];
    unsigned char parity;
    char pad15[24 - 21];
    int bob;
    char pad1c[36 - 28];
    unsigned int ctl;
};

int nv_pb_overlay_field2(unsigned int *pb, nv_pb_layer *s) __asm__("FUN_0815f900");
int nv_pb_overlay_field2(unsigned int *pb, nv_pb_layer *s)
{
    unsigned int m = 0;
    unsigned int m3 = 0;
    unsigned int m2 = 0;
    unsigned int m4 = 0;
    unsigned int ctl = s->ctl | (s->parity << 17);
    if (s->flags & 2) {
        unsigned int f = s->field & 1;
        if (s->bob && s->interlaced && f != s->parity)
            m = f << 17;
        else
            m = (f << 17) | 0x100000;
        unsigned int g = (s->field >> 2) & 1;
        if (s->bob && s->interlaced && g != s->parity)
            m3 = g << 17;
        else
            m3 = (g << 17) | 0x100000;
        pb[0] = ((s->off[0] & 1) << 26) | ((s->off[1] & 1) << 25) | m | 0xd1010000;
        pb[1] = ((s->y + (s->off[1] >> 1)) << 13) | (s->x + (s->off[0] >> 1)) | 0xe0000000;
        pb[2] = ((s->off[4] & 1) << 26) | ((s->off[5] & 1) << 25) | m3 | 0xd1810000;
        pb[3] = ((s->y + (s->off[5] >> 1) + 8) << 13) | (s->x + (s->off[4] >> 1)) | 0xe0000000;
        pb += 4;
        m2 = 0x8000000;
        m4 = 0x8000000;
    }
    if (s->flags & 4) {
        unsigned int f = s->field;
        m2 = m2 | (((f >> 1) & 1) << 17) | 0x200000;
        m4 = m4 | (((f >> 3) & 1) << 17) | 0x200000;
        pb[0] = ((s->off[2] & 1) << 26) | ((s->off[3] & 1) << 25) | m2 | 0xd1010000;
        pb[1] = ((s->y + (s->off[3] >> 1)) << 13) | (s->x + (s->off[2] >> 1)) | 0xe0000000;
        pb[2] = ((s->off[6] & 1) << 26) | ((s->off[7] & 1) << 25) | m4 | 0xd1810000;
        pb[3] = ((s->y + (s->off[7] >> 1) + 8) << 13) | (s->x + (s->off[6] >> 1)) | 0xe0000000;
        pb += 4;
    }
    pb[0] = ((s->fmt >> 2) << 24) | ctl | 0x90000000;
    pb[1] = (s->y << 13) | s->x | 0xa0000000;
    pb += 2;
    if (s->flags & 2) {
        pb[0] = (((s->off[0] / 2) & 1) << 26) | (((s->off[1] / 2) & 1) << 25) | m | 0xc1010000;
        pb[1] = (((s->y >> 1) + ((short)(s->off[1] / 2) >> 1)) << 13) | (((s->x >> 1) + ((short)(s->off[0] / 2) >> 1)) << 1) | 0xe0000000;
        pb[2] = (((s->off[4] / 2) & 1) << 26) | (((s->off[5] / 2) & 1) << 25) | m3 | 0xc1810000;
        pb[3] = ((((s->y + 8) >> 1) + ((short)(s->off[5] / 2) >> 1)) << 13) | (((s->x >> 1) + ((short)(s->off[4] / 2) >> 1)) << 1) | 0xe0000000;
        pb += 4;
    }
    if (s->flags & 4) {
        pb[0] = (((s->off[2] / 2) & 1) << 26) | (((s->off[3] / 2) & 1) << 25) | m2 | 0xc1010000;
        pb[1] = (((s->y >> 1) + ((short)(s->off[3] / 2) >> 1)) << 13) | (((s->x >> 1) + ((short)(s->off[2] / 2) >> 1)) << 1) | 0xe0000000;
        pb[2] = (((s->off[6] / 2) & 1) << 26) | (((s->off[7] / 2) & 1) << 25) | m4 | 0xc1810000;
        pb[3] = ((((s->y + 8) >> 1) + ((short)(s->off[7] / 2) >> 1)) << 13) | (((s->x >> 1) + ((short)(s->off[6] / 2) >> 1)) << 1) | 0xe0000000;
        pb += 4;
    }
    pb[0] = ((s->fmt & 3) << 26) | ctl | 0x80000000;
    pb[1] = ((s->y >> 1) << 13) | s->x | 0xa0000000;
    return (s->flags & 6) == 6 ? 20 : 12;
}
