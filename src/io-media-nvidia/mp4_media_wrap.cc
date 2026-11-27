/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
typedef unsigned u32;

struct Mp4Dinf {
    char pad[84];
    void *dref;
};

struct Mp4Minf {
    char pad[96];
    int (*f96)(Mp4Minf *m, void *a, void *b, void *c);
    Mp4Dinf *dinf;
};

struct Mp4Media {
    char pad[72];
    int (*f72)(Mp4Media *m, void *a, void *b, void *c, void *d, void *e, void *f, void *g, void *h);
    int (*f76)(Mp4Media *m, void *a, void *b, void *c, void *d, void *e, void *f, void *g);
    char pad2[8];
    u32 x88;
    char pad3[8];
    Mp4Minf *minf;
};

int mp4_media_add_samples_pad(void *m, void *a, void *b, void *c, void *d, void *e, void *f, void *g, void *h,
                              void *i) __asm__("FUN_08131760");
int mp4_media_add_refs_pad(void *m, void *a, void *b, void *c, void *d, void *e, void *f, void *g, void *h)
    __asm__("FUN_08132100");

int mp4_media_minf_f96(Mp4Media *m, void *a, void *b, void *c) __asm__("FUN_08133540");
int mp4_media_minf_f96(Mp4Media *m, void *a, void *b, void *c)
{
    int err;
    Mp4Minf *minf;
    Mp4Dinf *dinf;
    if (m == 0) {
        err = -2;
        goto bail;
    }
    err = -8;
    minf = m->minf;
    if (minf == 0)
        goto bail;
    dinf = minf->dinf;
    if (dinf == 0)
        goto bail;
    if (dinf->dref == 0)
        goto bail;
    err = minf->f96(minf, a, b, c);
bail:
    return err;
}

int mp4_check_ptr(void *p) __asm__("FUN_08133580");
int mp4_check_ptr(void *p)
{
    int err;
    err = 0;
    if (p == 0) {
        err = -2;
        goto bail;
    }
bail:
    return err;
}

int mp4_media_f72(Mp4Media *m, void *a, void *b, void *c, void *d, void *e, void *f, void *g, void *h)
    __asm__("FUN_081335c0");
int mp4_media_f72(Mp4Media *m, void *a, void *b, void *c, void *d, void *e, void *f, void *g, void *h)
{
    int err;
    if (m == 0) {
        err = -2;
        goto bail;
    }
    err = m->f72(m, a, b, c, d, e, f, g, h);
bail:
    return err;
}

int mp4_media_f76(Mp4Media *m, void *a, void *b, void *c, void *d, void *e, void *f, void *g)
    __asm__("FUN_08133600");
int mp4_media_f76(Mp4Media *m, void *a, void *b, void *c, void *d, void *e, void *f, void *g)
{
    int err;
    if (m == 0) {
        err = -2;
        goto bail;
    }
    err = m->f76(m, a, b, c, d, e, f, g);
bail:
    return err;
}

int mp4_media_x88(Mp4Media *m, u32 *out) __asm__("FUN_08133640");
int mp4_media_x88(Mp4Media *m, u32 *out)
{
    int err;
    err = 0;
    if (m == 0 || out == 0) {
        err = -2;
        goto bail;
    }
    *out = m->x88;
bail:
    return err;
}

int mp4_media_add_samples(void *m, void *a, void *b, void *c, void *d, void *e, void *f, void *g, void *h)
    __asm__("FUN_08133680");
int mp4_media_add_samples(void *m, void *a, void *b, void *c, void *d, void *e, void *f, void *g, void *h)
{
    return mp4_media_add_samples_pad(m, a, b, c, d, e, f, g, h, 0);
}

int mp4_media_add_refs(void *m, void *a, void *b, void *c, void *d, void *e) __asm__("FUN_081336c0");
int mp4_media_add_refs(void *m, void *a, void *b, void *c, void *d, void *e)
{
    return mp4_media_add_refs_pad(m, a, b, c, d, 0, 0, 0, e);
}
