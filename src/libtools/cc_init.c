typedef struct CCConfig {
    unsigned int w0;
    unsigned int w4;
    unsigned int w8;
    unsigned int w12;
    unsigned int w16;
    unsigned int w20;
    unsigned int w24;
    unsigned int w28;
    unsigned int w32;
    void *w36;
    void *w40;
    unsigned long long w44;
    int w52;
} CCConfig;

typedef struct CCStat {
    int w0;
    unsigned long long w4;
    int w12;
    int w16;
    int w20;
    int w24;
    int w28;
    int w32;
} CCStat;

typedef struct CCTail {
    int w0[9];
    int w36;
    int w40;
} CCTail;

typedef struct CC {
    int w0;
    int w4;
    int w8;
    unsigned int w12;
    unsigned int w16;
    unsigned int w20;
    unsigned int w24;
    unsigned int w28;
    unsigned int w32;
    unsigned int w36;
    int w40[2];
    unsigned int w48;
    int w52;
    unsigned int w56;
    void *w60;
    void *w64;
    unsigned long long w68;
    int w76;
    int w80;
    int w84;
    int w88;
    int w92;
    int w96;
    int w100[54];
    int w316[9];
    int w352;
    int w356;
} CC;

extern void *internStarRec_PAL_malloc(unsigned int n);
extern const unsigned long long cc_max_time __asm__("d_00078f08") __attribute__((visibility("hidden")));

int StarRec_CC_Init(CC **out, const CCConfig *c)
{
    CC *h;

    {
        int ok = out != 0;

        if (!ok)
            return 4;
    }
    {
        int ok = c != 0;

        if (!ok)
            return 4;
    }
    {
        int ok = c->w0 <= 1;

        if (!ok)
            return 4;
    }
    {
        int ok = c->w4 - 1 <= 4095;

        if (!ok)
            return 4;
    }
    {
        int ok = c->w8 <= 50000;

        if (!ok)
            return 4;
    }
    {
        int ok = c->w12 - 1 <= 9;

        if (!ok)
            return 4;
    }
    {
        int ok = c->w16 <= 2000;

        if (!ok)
            return 4;
    }
    {
        int ok = c->w20 - 500000 <= 7500000;

        if (!ok)
            return 4;
    }
    {
        int ok = c->w28 <= 200000;

        if (!ok)
            return 4;
    }
    {
        int ok = c->w44 - 2000 <= cc_max_time;

        if (!ok)
            return 4;
    }
    {
        int ok = c->w0 == 0 || c->w24 <= 1000000;

        if (!ok)
            return 4;
    }
    {
        int ok = c->w36 != 0;

        if (!ok)
            return 4;
    }
    {
        int ok = c->w40 != 0;

        if (!ok)
            return 4;
    }
    {
        int ok = c->w32 <= 200;

        if (!ok)
            return 4;
    }
    h = internStarRec_PAL_malloc(360);
    if (h == 0)
        return 1;
    h->w4 = 0;
    h->w8 = 2;
    h->w12 = c->w0;
    h->w16 = c->w4;
    h->w0 = 0;
    h->w20 = c->w8;
    h->w24 = c->w12;
    h->w28 = c->w16;
    h->w32 = c->w20;
    h->w36 = c->w24;
    h->w48 = c->w28;
    h->w52 = -1;
    h->w56 = c->w32;
    h->w60 = c->w36;
    h->w64 = c->w40;
    h->w68 = c->w44;
    h->w96 = 0;
    h->w92 = 0;
    h->w88 = 0;
    h->w84 = 0;
    h->w80 = 0;
    h->w76 = 0;
    h->w352 = c->w52;
    h->w356 = 0;
    *out = h;
    return 0;
}
