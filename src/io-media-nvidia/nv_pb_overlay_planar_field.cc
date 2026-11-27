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
    char pad10[32 - 16];
    int swap;
    unsigned int ctl;
};

int nv_pb_overlay_planar_field(unsigned int *pb, nv_pb_layer *s) __asm__("FUN_0815eae0");
int nv_pb_overlay_planar_field(unsigned int *pb, nv_pb_layer *s)
{
    unsigned int ctl = s->ctl;
    unsigned int m = 0x200000;
    if (s->flags & 2) {
        pb[0] = ((s->off[0] & 1) << 26) | (((s->off[1] >> 1) & 1) << 25) | ((s->field & 1) << 17) | 0xd0110000;
        pb[1] = (((s->y >> 1) + ((s->off[1] >> 1) >> 1)) << 13) | (s->x + (s->off[0] >> 1)) | 0xe0000000;
        pb[2] = ((s->off[4] & 1) << 26) | (((s->off[5] >> 1) & 1) << 25) | (((s->field >> 2) & 1) << 17) | 0xd0910000;
        pb[3] = (((s->y >> 1) + ((s->off[5] >> 1) >> 1)) << 13) | (s->x + (s->off[4] >> 1)) | 0xe0000000;
        pb += 4;
        m |= 0x8000000;
    }
    if (s->flags & 4) {
        pb[0] = ((s->off[2] & 1) << 26) | (((s->off[3] >> 1) & 1) << 25) | m | (((s->field >> 1) & 1) << 17) | 0xd0010000;
        pb[1] = (((s->y >> 1) + ((s->off[3] >> 1) >> 1)) << 13) | (s->x + (s->off[2] >> 1)) | 0xe0000000;
        pb[2] = ((s->off[6] & 1) << 26) | (((s->off[7] >> 1) & 1) << 25) | m | (((s->field >> 3) & 1) << 17) | 0xd0810000;
        pb[3] = (((s->y >> 1) + ((s->off[7] >> 1) >> 1)) << 13) | (s->x + (s->off[6] >> 1)) | 0xe0000000;
        pb += 4;
    }
    pb[0] = ((s->fmt >> 2) << 24) | (s->swap << 23) | ctl | 0x90080000;
    pb[1] = (s->y << 12) | s->x | 0xa0000000;
    pb += 2;
    if (s->flags & 2) {
        pb[0] = (((s->off[0] / 2) & 1) << 26) | ((((s->off[1] >> 1) / 2) & 1) << 25) | ((s->field & 1) << 17) | 0xc0110000;
        pb[1] = (((s->y >> 2) + ((short)((s->off[1] >> 1) / 2) >> 1)) << 13) | (((s->x >> 1) + ((short)(s->off[0] / 2) >> 1)) << 1) | 0xe0000000;
        pb[2] = (((s->off[4] / 2) & 1) << 26) | ((((s->off[5] >> 1) / 2) & 1) << 25) | (((s->field >> 2) & 1) << 17) | 0xc0910000;
        pb[3] = (((s->y >> 2) + ((short)((s->off[5] >> 1) / 2) >> 1)) << 13) | (((s->x >> 1) + ((short)(s->off[4] / 2) >> 1)) << 1) | 0xe0000000;
        pb += 4;
    }
    if (s->flags & 4) {
        pb[0] = (((s->off[2] / 2) & 1) << 26) | ((((s->off[3] >> 1) / 2) & 1) << 25) | m | (((s->field >> 1) & 1) << 17) | 0xc0010000;
        pb[1] = (((s->y >> 2) + ((short)((s->off[3] >> 1) / 2) >> 1)) << 13) | (((s->x >> 1) + ((short)(s->off[2] / 2) >> 1)) << 1) | 0xe0000000;
        pb[2] = (((s->off[6] / 2) & 1) << 26) | ((((s->off[7] >> 1) / 2) & 1) << 25) | m | (((s->field >> 3) & 1) << 17) | 0xc0810000;
        pb[3] = (((s->y >> 2) + ((short)((s->off[7] >> 1) / 2) >> 1)) << 13) | (((s->x >> 1) + ((short)(s->off[6] / 2) >> 1)) << 1) | 0xe0000000;
        pb += 4;
    }
    pb[0] = ((s->fmt & 3) << 26) | ctl | 0x80080000;
    pb[1] = ((s->y >> 1) << 12) | s->x | 0xa0000000;
    return (s->flags & 6) == 6 ? 20 : 12;
}
