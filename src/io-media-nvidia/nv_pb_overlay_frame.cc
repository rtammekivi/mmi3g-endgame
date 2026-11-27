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

int nv_pb_overlay_frame(unsigned int *pb, nv_pb_layer *s) __asm__("FUN_0815fe00");
int nv_pb_overlay_frame(unsigned int *pb, nv_pb_layer *s)
{
    unsigned int nb = (s->bob == 0) << 20;
    unsigned int ctl = s->ctl | (s->parity << 17);
    if (!(s->flags & 2)) {
        s->fmt = 0;
        return 0;
    }
    pb[0] = ((s->off[0] & 1) << 26) | ((s->off[1] & 1) << 25) | (s->parity << 17) | 0xd1100000;
    pb[1] = ((s->y + (s->off[1] >> 1)) << 13) | (s->x + (s->off[0] >> 1)) | 0xe0000000;
    unsigned int w2 = ((s->off[2] & 1) << 26) | ((s->off[3] & 1) << 25) | nb | 0xd9000000;
    if (!s->parity)
        w2 |= 0x20000;
    pb[2] = w2;
    pb[3] = ((s->y + (s->off[3] >> 1)) << 13) | (s->x + (s->off[2] >> 1)) | 0xe0000000;
    pb[4] = ((s->fmt >> 2) << 24) | ctl | 0x90000000;
    pb[5] = (s->y << 13) | s->x | 0xa0000000;
    pb[6] = (((s->off[0] / 2) & 1) << 26) | (((s->off[1] / 2) & 1) << 25) | (s->parity << 17) | 0xc1100000;
    pb[7] = (((s->y >> 1) + ((short)(s->off[1] / 2) >> 1)) << 13) | (((s->x >> 1) + ((short)(s->off[0] / 2) >> 1)) << 1) | 0xe0000000;
    unsigned int w = (((s->off[2] / 2) & 1) << 26) | (((s->off[3] / 2) & 1) << 25) | nb | 0xc9000000;
    if (!s->parity)
        w |= 0x20000;
    pb[8] = w;
    pb[9] = (((s->y >> 1) + ((short)(s->off[3] / 2) >> 1)) << 13) | (((s->x >> 1) + ((short)(s->off[2] / 2) >> 1)) << 1) | 0xe0000000;
    pb[10] = ((s->fmt & 3) << 26) | ctl | 0x80000000;
    pb[11] = ((s->y >> 1) << 13) | s->x | 0xa0000000;
    return 12;
}

int nv_pb_overlay_off(unsigned int *pb, nv_pb_layer *s) __asm__("FUN_081600a0");
int nv_pb_overlay_off(unsigned int *pb, nv_pb_layer *s)
{
    s->fmt = 0;
    return 0;
}
