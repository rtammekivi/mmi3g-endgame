typedef struct {
    char pad0[14];
    unsigned short f14;
    char pad16[64];
    int f80;
    char pad84[16];
    int f100;
    char pad104[20];
    int f124;
    char pad128[0xe0 - 128];
    unsigned short fe0;
    unsigned short fe2;
} In;

typedef struct {
    int f0;
    int f4;
    int f8;
    int f12;
    short f16;
    short f18;
    short f20;
    short f22;
    short f24;
    short f26;
    short f28;
    short f30;
    short f32;
    char pad34[2];
    int f36;
    short f40;
    short f42;
    int f44;
    int f48;
    int f52;
    int f56;
    float f60;
    float f64;
} Out;

int export_modes(In *o, Out *d)
{
    int ret = 0;
    int m;

    if (o == 0 || d == 0)
        ret = 0x101;
    else {
        d->f0 = o->fe2;
        d->f4 = o->fe0;
        d->f8 = o->f124;
        m = o->f14;
        if (m != 2 || o->f80 == 2 || o->f100 == 2)
            m = 1;
        d->f12 = m;
        d->f16 = 100;
        d->f22 = 100;
        d->f18 = 15;
        d->f24 = 15;
        d->f20 = 70;
        d->f26 = 70;
        d->f28 = 180;
        d->f30 = 180;
        d->f32 = 1000;
        d->f44 = 500;
        d->f60 = 4.0f;
        d->f56 = 10;
        d->f36 = 130;
        d->f40 = 75;
        d->f64 = 0.02f;
        d->f48 = 100;
        d->f52 = 100;
        d->f42 = 9;
    }
    return ret;
}
