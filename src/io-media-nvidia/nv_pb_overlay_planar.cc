/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct nv_pb_layer {
    unsigned char x0;
    unsigned char interlaced;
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

int nv_pb_overlay_planar(unsigned int *pb, nv_pb_layer *s) __asm__("FUN_0815f220");
int nv_pb_overlay_planar(unsigned int *pb, nv_pb_layer *s)
{
    unsigned int ctl = s->ctl;
    if (!(s->flags & 2)) {
        s->fmt = 0;
        return 0;
    }
    pb[0] = ((s->off[0] & 1) << 26) | (((s->off[1] >> 1) & 1) << 25) | 0xd0110000;
    pb[1] = (((s->y >> 1) + ((s->off[1] >> 1) >> 1)) << 13) | (s->x + (s->off[0] >> 1)) | 0xe0000000;
    pb[2] = ((s->off[0] & 1) << 26) | (((s->off[1] >> 1) & 1) << 25) | 0xd0930000;
    pb[3] = (((s->y >> 1) + ((s->off[1] >> 1) >> 1)) << 13) | (s->x + (s->off[0] >> 1)) | 0xe0000000;
    pb[4] = ((s->off[4] & 1) << 26) | (((s->off[5] >> 1) & 1) << 25) | 0xd8130000;
    pb[5] = (((s->y >> 1) + ((s->off[5] >> 1) >> 1)) << 13) | (s->x + (s->off[4] >> 1)) | 0xe0000000;
    pb[6] = ((s->off[6] & 1) << 26) | (((s->off[7] >> 1) & 1) << 25) | 0xd8910000;
    pb[7] = (((s->y >> 1) + ((s->off[7] >> 1) >> 1)) << 13) | (s->x + (s->off[6] >> 1)) | 0xe0000000;
    pb[8] = ((s->fmt >> 2) << 24) | (s->swap << 23) | ctl | 0x90080000;
    pb[9] = (s->y << 12) | s->x | 0xa0000000;
    pb[10] = (((s->off[0] / 2) & 1) << 26) | ((((s->off[1] >> 1) / 2) & 1) << 25) | 0xc0110000;
    pb[11] = (((s->y >> 2) + ((short)((s->off[1] >> 1) / 2) >> 1)) << 13) | (((s->x >> 1) + ((short)(s->off[0] / 2) >> 1)) << 1) | 0xe0000000;
    pb[12] = (((s->off[0] / 2) & 1) << 26) | ((((s->off[1] >> 1) / 2) & 1) << 25) | 0xc0930000;
    pb[13] = (((s->y >> 2) + ((short)((s->off[1] >> 1) / 2) >> 1)) << 13) | (((s->x >> 1) + ((short)(s->off[0] / 2) >> 1)) << 1) | 0xe0000000;
    pb[14] = (((s->off[4] / 2) & 1) << 26) | ((((s->off[5] >> 1) / 2) & 1) << 25) | 0xc8130000;
    pb[15] = (((s->y >> 2) + ((short)((s->off[5] >> 1) / 2) >> 1)) << 13) | (((s->x >> 1) + ((short)(s->off[4] / 2) >> 1)) << 1) | 0xe0000000;
    pb[16] = (((s->off[6] / 2) & 1) << 26) | ((((s->off[7] >> 1) / 2) & 1) << 25) | 0xc8910000;
    pb[17] = (((s->y >> 2) + ((short)((s->off[7] >> 1) / 2) >> 1)) << 13) | (((s->x >> 1) + ((short)(s->off[6] / 2) >> 1)) << 1) | 0xe0000000;
    pb[18] = ((s->fmt & 3) << 26) | ctl | 0x80080000;
    pb[19] = ((s->y >> 1) << 12) | s->x | 0xa0000000;
    return 20;
}
