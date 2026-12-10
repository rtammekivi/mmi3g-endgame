typedef struct {
    char pad0[0xd0];
    float fd0;
    float fd4;
    char padd8[0xe2 - 0xd8];
    unsigned short fe2;
} In;

typedef struct {
    int f0;
    int f4;
    int f8;
    int f12;
    int f16;
    int f20;
    int f24;
    int f28;
    int f32;
    int f36;
    int f40;
    int f44;
    int f48;
    int f52;
    int f56;
    int f60;
    int f64;
    int f68;
    int f72;
    int f76;
    int f80;
    int f84;
    int f88;
    int f92;
} Out;

int export_levels(In *o, Out *d)
{
    int ret = 0;

    if (o == 0 || d == 0)
        ret = 0x101;
    else {
        int a = 18;
        int b = 5000;

        d->f0 = o->fe2;
        d->f4 = (int)(o->fd4 * 1000.0f + 0.5f);
        d->f48 = a;
        d->f60 = a;
        d->f44 = b;
        d->f56 = b;
        d->f20 = 0x800;
        d->f24 = 0x1c2;
        d->f8 = (int)(o->fd0 * 1000.0f + 0.5f);
        d->f12 = 0x313;
        d->f16 = 87;
        d->f28 = 150;
        d->f32 = -140;
        d->f36 = 65;
        d->f40 = 200000;
        d->f52 = 74000;
        d->f64 = 0x31d;
        d->f68 = 0x2ca;
        d->f72 = 0x80;
        d->f76 = 50;
        d->f80 = 0xfa;
        d->f84 = 0xb4;
        d->f88 = 112;
        d->f92 = 3000;
    }
    return ret;
}
