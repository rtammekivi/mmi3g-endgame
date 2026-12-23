typedef struct FirTable {
    int w0;
    unsigned short len;
    short *tab;
} FirTable;

int fir_back(short *x, FirTable *t, unsigned int pos) __asm__("FUN_00025734");
int fir_fwd(short *x, FirTable *t, unsigned int pos) __asm__("FUN_00025780");
int fir_back_step(short *x, FirTable *t, unsigned int frac, unsigned int step) __asm__("FUN_000257ca");
int fir_fwd_step(short *x, FirTable *t, unsigned int frac, unsigned int step) __asm__("FUN_00025820");

int fir_back(short *x, FirTable *t, unsigned int pos)
{
    int acc;
    unsigned int len;
    short *p;

    pos >>= 8;
    len = t->len;
    p = t->tab + pos;
    acc = 0;
    while (pos < len) {
        int m = *p;

        m = m * *x--;
        m >>= 8;
        acc += m;
        pos += 128;
        p = t->tab + pos;
    }
    return acc;
}

int fir_fwd(short *x, FirTable *t, unsigned int pos)
{
    int acc;
    unsigned int len;
    short *p;

    pos >>= 8;
    len = t->len;
    p = t->tab + pos;
    acc = 0;
    while (pos < len) {
        int m = *p;

        m = m * *x++;
        m >>= 8;
        acc += m;
        pos += 128;
        p = t->tab + pos;
    }
    return acc;
}

int fir_back_step(short *x, FirTable *t, unsigned int frac, unsigned int step)
{
    int acc;
    unsigned int len;
    unsigned int pos;
    unsigned int i;
    short *p;

    pos = (frac * step) >> 15;
    len = t->len;
    i = pos >> 8;
    p = t->tab + i;
    acc = 0;
    while (i < len) {
        int m = *p;

        m = m * *x--;
        m >>= 8;
        acc += m;
        pos += step;
        i = pos >> 8;
        p = t->tab + i;
    }
    return acc;
}

int fir_fwd_step(short *x, FirTable *t, unsigned int frac, unsigned int step)
{
    int acc;
    unsigned int len;
    unsigned int pos;
    unsigned int i;
    short *p;

    pos = (frac * step) >> 15;
    len = t->len;
    i = pos >> 8;
    p = t->tab + i;
    acc = 0;
    while (i < len) {
        int m = *p;

        m = m * *x++;
        m >>= 8;
        acc += m;
        pos += step;
        i = pos >> 8;
        p = t->tab + i;
    }
    return acc;
}
