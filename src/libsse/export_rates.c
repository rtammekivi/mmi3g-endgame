extern const float g_rate_table[] __asm__("d_0003d048") __attribute__((visibility("hidden")));

typedef struct {
    char pad0[20];
    short f14;
    short f16;
    char pad18[12];
    long f24;
    long f28;
    long f2c;
    long f30;
    char pad34[0xd4 - 0x34];
    float fd4;
    char padd8[6];
    short fde;
    char pade0[2];
    short fe2;
} RateSource;

typedef struct {
    short f0;
    short f2;
    short f4;
    short f6;
    float f8;
    int fc;
    int f10;
    int f14;
    int f18;
    int f1c;
    const float *f20;
    int f24;
    int f28;
    int f2c;
    int f30;
    int f34;
    int f38;
    short f3c;
    short f3e;
    short f40;
    short f42;
    short f44;
    short f46;
    short f48;
    short f4a;
    short f4c;
    short f4e;
    short f50;
    short f52;
    int f54;
    int f58;
    int f5c;
} RateExport;

int export_rates(const RateSource *in, RateExport *out)
{
    int ret = 0;

    if (in == 0 || out == 0)
        ret = 0x101;
    else {
        out->f0 = in->f16;
        out->f24 = 0;
        out->f6 = in->f14;
        out->f2 = in->fe2;
        out->f4 = in->fde;
        out->f8 = in->fd4;
        out->fc = in->f24 != 1;
        out->f10 = in->f28 != 1;
        out->f14 = in->f2c != 1;
        out->f1c = 100;
        out->f18 = in->f30 != 1;
        out->f30 = 100;
        out->f20 = g_rate_table;
        out->f28 = 1;
        out->f2c = 1;
        out->f3e = 1;
        out->f3c = 0x7fff;
        out->f42 = 10;
        out->f40 = 2;
        out->f34 = 200;
        out->f38 = 15000;
        out->f44 = 0;
        out->f50 = 8;
        out->f46 = 8;
        out->f48 = 602;
        out->f4a = -310;
        out->f4c = 2352;
        out->f4e = 1204;
        out->f54 = 0;
        out->f58 = 0;
        out->f5c = 0;
    }
    return ret;
}
