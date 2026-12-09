typedef struct {
    char pad0[32];
    int f32;
    char pad36[0xd4 - 36];
    float fd4;
} In;

typedef struct {
    short f0;
    short f2;
    short f4;
    short f6;
    short f8;
    short f10;
    short f12;
    short f14;
    short f16;
    short f18;
    short f20;
    short f22;
    short f24;
    short f26;
    short f28;
} Out;

int export_shorts(In *o, Out *d)
{
    int ret = 0;

    if (o == 0 || d == 0)
        ret = 0x101;
    else {
        d->f0 = (int)(o->fd4 + 0.5f);
        d->f6 = 100;
        d->f8 = 100;
        d->f10 = 2000;
        d->f12 = -1000;
        d->f14 = 0;
        d->f4 = 32;
        d->f24 = 2500;
        d->f26 = 1500;
        d->f28 = 600;
        if (o->f32 == 1) {
            d->f2 = 150;
            d->f20 = -679;
            d->f22 = 1148;
            d->f18 = 22;
            d->f16 = 1200;
        } else {
            d->f2 = 600;
            d->f20 = -837;
            d->f22 = 1654;
            d->f18 = 15;
            d->f16 = 2000;
        }
    }
    return ret;
}
