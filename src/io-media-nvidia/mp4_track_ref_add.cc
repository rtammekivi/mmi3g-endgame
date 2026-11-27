/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct Mp4Dpnd {
    char pad[64];
    void *f64;
    int (*add_id)(Mp4Dpnd *d, void *track);
    unsigned count;
};

struct Mp4Tref {
    char pad[64];
    void *f64;
    int (*add_atom)(Mp4Tref *t, Mp4Dpnd *d);
    int (*find_atom)(Mp4Tref *t, unsigned type, Mp4Dpnd **d);
};

struct Mp4Trak {
    char pad[64];
    void *f64;
    void *f68;
    int (*add_atom)(Mp4Trak *t, Mp4Tref *r);
    char pad2[48];
    void *x7c[6];
    struct Mp4Mdia *mdia;
    void *x98[2];
    Mp4Tref *tref;
};

struct Mp4Minf {
    char pad[92];
    Mp4Trak *track;
};

struct Mp4Mdia {
    char pad[148];
    Mp4Minf *minf;
};

int mp4_create_tref(Mp4Tref **t) __asm__("FUN_08218bc0");
int mp4_create_dpnd(unsigned type, Mp4Dpnd **d) __asm__("FUN_08218800");

int mp4_add_track_ref(Mp4Trak *trak, void *depends, unsigned type, unsigned *idx) __asm__("FUN_0812cd60");
int mp4_add_track_ref(Mp4Trak *trak, void *depends, unsigned type, unsigned *idx)
{
    int err;
    Mp4Tref *tref;
    Mp4Dpnd *dpnd;
    err = 0;
    if (trak == 0 || depends == 0) {
        err = -2;
        goto bail;
    }
    tref = trak->tref;
    if (tref == 0) {
        err = mp4_create_tref(&tref);
        if (err)
            goto bail;
        err = trak->add_atom(trak, tref);
        if (err)
            goto bail;
    }
    err = tref->find_atom(tref, type, &dpnd);
    if (err)
        goto bail;
    if (dpnd == 0) {
        err = mp4_create_dpnd(type, &dpnd);
        if (err)
            goto bail;
        err = tref->add_atom(tref, dpnd);
        if (err)
            goto bail;
    }
    err = dpnd->add_id(dpnd, depends);
    if (err)
        goto bail;
    *idx = dpnd->count;
bail:
    return err;
}

static inline int mp4_media_track(Mp4Mdia *m, Mp4Trak **t)
{
    int err = 0;
    if (m == 0) {
        err = -2;
        goto bail;
    }
    *t = m->minf->track;
bail:
    return err;
}

int mp4_add_media_ref(Mp4Trak *trak, Mp4Mdia *media, unsigned type, unsigned *idx)
{
    int err;
    Mp4Trak *t;
    err = 0;
    if (trak == 0 || media == 0) {
        err = -2;
        goto bail;
    }
    err = mp4_media_track(media, &t);
    if (err)
        goto bail;
    if (t == 0) {
        err = -8;
        goto bail;
    }
    err = mp4_add_track_ref(trak, t, type, idx);
bail:
    return err;
}
