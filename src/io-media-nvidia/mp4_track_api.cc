/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
typedef unsigned u32;

struct Mp4Atom;

struct Mp4TrefType {
    char pad[72];
    u32 count;
    u32 *ids;
};

struct Mp4Tref {
    char pad[72];
    int (*find)(Mp4Tref *t, u32 type, Mp4TrefType **out);
};

struct Mp4Track {
    char pad[68];
    void *moov;
    int (*add_atom)(Mp4Track *t, Mp4Atom *a);
    void *x76;
    void *x80;
    int (*f84)(Mp4Track *t, void *a, void *b, void *c, void *d);
    void *x88;
    void *x92;
    void *x96;
    void *x100;
    void *x104;
    int (*f108)(Mp4Track *t, void *a);
    void *x112;
    int (*f116)(Mp4Track *t, void *a);
    void *x120;
    int (*f124)(Mp4Track *t, void *a, void *b);
    void *x128;
    int (*f132)(Mp4Track *t, void *a);
    void *x136;
    void *x140;
    void *x144;
    void *x148;
    void *media;
    void *udta;
    Mp4Tref *tref;
};

int mp4_get_movie_track(void *moov, u32 id, Mp4Track **out) __asm__("FUN_0812fea0");

int mp4_track_f108(Mp4Track *t, void *a) __asm__("FUN_0812d000");
int mp4_track_f108(Mp4Track *t, void *a)
{
    if (!t)
        return -2;
    if (!a)
        return -2;
    return t->f108(t, a);
}

int mp4_track_f116(Mp4Track *t, void *a) __asm__("FUN_0812d020");
int mp4_track_f116(Mp4Track *t, void *a)
{
    if (!t)
        return -2;
    if (!a)
        return -2;
    return t->f116(t, a);
}

int mp4_track_f124(Mp4Track *t, void *a, void *b) __asm__("FUN_0812d040");
int mp4_track_f124(Mp4Track *t, void *a, void *b)
{
    if (!t)
        return -2;
    if (!a || !b)
        return -2;
    return t->f124(t, a, b);
}

int mp4_track_f132(Mp4Track *t, void *a) __asm__("FUN_0812d080");
int mp4_track_f132(Mp4Track *t, void *a)
{
    if (!t)
        return -2;
    if (!a)
        return -2;
    return t->f132(t, a);
}

int mp4_track_movie(Mp4Track *t, void **moov) __asm__("FUN_0812d200");

int mp4_track_ref(Mp4Track *t, u32 type, u32 idx, Mp4Track **out) __asm__("FUN_0812d0a0");
int mp4_track_ref(Mp4Track *t, u32 type, u32 idx, Mp4Track **out)
{
    void *moov;
    Mp4TrefType *dpnd;
    int err;

    if (!t || !type || !idx || !out)
        return -2;
    err = mp4_track_movie(t, &moov);
    if (err)
        return err;
    Mp4Tref *tref = t->tref;
    if (!tref)
        return -2;
    err = tref->find(tref, type, &dpnd);
    if (err)
        return err;
    if (!dpnd || dpnd->count < idx)
        return -2;
    u32 id = dpnd->ids[idx - 1];
    if (!id)
        return -8;
    return mp4_get_movie_track(moov, id, out);
}

int mp4_track_ref_count(Mp4Track *t, u32 type, u32 *out) __asm__("FUN_0812d160");
int mp4_track_ref_count(Mp4Track *t, u32 type, u32 *out)
{
    Mp4TrefType *dpnd;
    int err = 0;

    if (!t || !type) {
        err = -2;
        goto bail;
    }
    if (!out) {
        err = -2;
        goto bail;
    }
    {
        Mp4Tref *tref = t->tref;
        *out = 0;
        if (tref) {
            err = tref->find(tref, type, &dpnd);
            if (!err && dpnd)
                *out = dpnd->count;
            else
                err = 0;
        }
    }
bail:
    return err;
}

int mp4_track_movie(Mp4Track *t, void **moov)
{
    int err = 0;

    if (!t) {
        err = -2;
        goto bail;
    }
    *moov = t->moov;
bail:
    return err;
}

int mp4_track_media(Mp4Track *t, void **media) __asm__("FUN_0812d240");
int mp4_track_media(Mp4Track *t, void **media)
{
    int err = 0;
    void *m;

    if (!t) {
        err = -2;
        goto bail;
    }
    m = t->media;
    if (!m) {
        err = -8;
        goto bail;
    }
    *media = m;
bail:
    return err;
}

int mp4_track_f84(Mp4Track *t, void *a, void *b, void *c, void *d) __asm__("FUN_0812d2a0");
int mp4_track_f84(Mp4Track *t, void *a, void *b, void *c, void *d)
{
    if (!t)
        return -2;
    return t->f84(t, a, b, c, d);
}
