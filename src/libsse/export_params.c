typedef struct {
    char pad0[26];
    short f26;
    char pad28[0xd0 - 28];
    float fd0;
    float fd4;
    char padd8[0xe2 - 0xd8];
    short fe2;
} In;

typedef struct {
    float f0;
    int f4;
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
    short f30;
    short f32;
    short f34;
    short f36;
    short f38;
    short f40;
} Out;

int export_params(In *o, Out *d)
{
    int ret = 0;

    if (o == 0 || d == 0)
        ret = 0x101;
    else {
        d->f8 = o->fe2;
        d->f4 = (int)(o->fd0 * 1000.0f);
        d->f0 = o->fd4;
        d->f10 = o->f26;
        d->f16 = 2500;
        d->f12 = 120;
        d->f14 = 2000;
        d->f40 = 280;
        d->f18 = -42;
        d->f20 = 31;
        d->f26 = 6400;
        d->f22 = 200;
        d->f24 = 150;
        d->f38 = 2000;
        d->f28 = 256;
        d->f30 = 256;
        d->f32 = 64;
        d->f34 = 500;
        d->f36 = 150;
    }
    return ret;
}
