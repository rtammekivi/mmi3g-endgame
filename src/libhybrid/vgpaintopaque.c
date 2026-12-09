typedef struct VGIStopArray {
    int unk00[4];
    float alpha;
} VGIStop;

typedef struct VGIFormatHolder {
    int unk00[3];
    unsigned flags;
} VGIFormatHolder;

typedef struct VGIImageHolder {
    int unk00;
    VGIFormatHolder *format;
} VGIImageHolder;

typedef struct VGIPaintOpaque {
    int unk00[3];
    unsigned short color[4];
    char unk14[0x34 - 0x14];
    unsigned type;
    char unk38[64 - 0x38];
    struct {
        int unk00[3];
        char *stops;
        int unk10;
        int f14;
        int f18;
        int unk1c[3];
        VGIImageHolder *image;
    } s;
} VGIPaintOpaque;

int vgiPaintIsOpaque(VGIPaintOpaque *p)
{
    unsigned t = p->type;
    unsigned k = 0x1b00;
    int i;

    if (t == k)
        goto color;
    if (t < k)
        goto image;
    if (t > 0x1b02)
        goto image;
    if (p->s.stops == 0 || p->s.f14 == 0 || p->s.f18 == 0)
        return 1;
    for (i = 0; i < p->s.f18; i++) {
        if (1.0f > *(float *)(p->s.stops + i * 20 + 16))
            return 0;
    }
    return 1;
image:
    if (p->s.image == 0)
        goto color;
    return ((p->s.image->format->flags >> 12) & 15) == 0;
color:
    return p->color[3] == 0x4000;
}
