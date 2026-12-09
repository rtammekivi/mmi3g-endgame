typedef struct {
    char pad0[14];
    unsigned short f14;
    char pad16[68];
    int f84;
    int f88;
    int f92;
    char pad96[8];
    int f104;
    int f108;
    int f112;
    char pad116[0xd4 - 116];
    float fd4;
    char padd8[0xe0 - 0xd8];
    unsigned short fe0;
    unsigned short fe2;
} In;

typedef struct {
    int f0;
    float f4;
    int f8;
    int f12;
    int f16;
    int f20;
    int f24;
    int f28;
    int f32;
    int f36;
    float f40;
    float f44;
    float f48;
    float f52;
    int f56;
    float f60;
    float f64;
    float f68;
} Out;

int export_thresholds(In *o, Out *d, int flag)
{
    int ret = 0;

    if (o == 0 || d == 0)
        ret = 0x101;
    else {
        d->f0 = flag;
        d->f4 = o->fd4;
        d->f8 = o->fe2;
        d->f12 = o->fe0;
        d->f16 = o->f14;
        if (flag == 0) {
            d->f36 = 0x80;
            d->f40 = 0.01f;
            d->f32 = 0;
            d->f44 = 1e8f;
            d->f48 = 4.0f;
            d->f52 = 0.05f;
            d->f56 = 2;
            d->f60 = 0.05f;
            d->f64 = 5.0f;
            d->f68 = 1.0f;
            d->f20 = o->f84;
            d->f24 = o->f88;
            d->f28 = o->f92;
        } else {
            d->f36 = 0x80;
            d->f40 = 0.01f;
            d->f32 = 0;
            d->f44 = 1e8f;
            d->f48 = 4.0f;
            d->f52 = 0.05f;
            d->f56 = 2;
            d->f60 = 0.05f;
            d->f64 = 5.0f;
            d->f68 = 1.0f;
            d->f20 = o->f104;
            d->f24 = o->f108;
            d->f28 = o->f112;
        }
    }
    return ret;
}
