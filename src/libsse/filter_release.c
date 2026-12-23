typedef struct {
    int count;
    void **rows;
    void *f8;
    char padc[16];
    void *f1c;
} Work;

typedef struct {
    int f0;
    int f4;
    int f8;
    char padc[8];
    void **f14;
    void *f18;
    void *f1c;
    void *f20;
    char pad24[20];
    void **f38;
    void **f3c;
    char pad40[4];
    void **f44;
    char pad48[12];
    void *f54;
    void *f58;
    void *f5c;
    char pad60[0xb4 - 0x60];
    void *fb4;
    void *fb8;
    void *fbc;
    void *fc0;
    void *fc4;
    void *fc8;
    char padcc[24];
    void *fe4;
    char pade8[20];
    void *ffc;
    void **f100;
} Filter;

extern void pool_free(void *m, void *p);
extern void free_all(void *m, int n, void **p);
extern void call_27180(void *m, void *p);

int filter_release(void *m, Filter **po, Work **pw)
{
    Filter *o;

    if (pw != 0 && *pw != 0) {
        Work *w = *pw;

        free_all(m, w->count, w->rows);
        pool_free(m, w->f8);
        pool_free(m, w->f1c);
        pool_free(m, w);
        *pw = 0;
    }
    if (po == 0 || *po == 0)
        return 0;
    o = *po;
    if (o->f100 != 0) {
        int i;

        for (i = 0; i < 32; i++)
            pool_free(m, o->f100[i]);
        pool_free(m, o->f100);
    }
    free_all(m, o->f8, o->f14);
    pool_free(m, o->f18);
    pool_free(m, o->f1c);
    pool_free(m, o->f20);
    free_all(m, o->f8, o->f38);
    free_all(m, o->f8, o->f3c);
    free_all(m, o->f8, o->f44);
    pool_free(m, o->f54);
    pool_free(m, o->f58);
    pool_free(m, o->f5c);
    pool_free(m, o->fb4);
    pool_free(m, o->fb8);
    pool_free(m, o->fbc);
    pool_free(m, o->fc0);
    pool_free(m, o->fc4);
    pool_free(m, o->fc8);
    pool_free(m, o->fe4);
    call_27180(m, o->ffc);
    pool_free(m, o);
    *po = 0;
    return 0;
}
