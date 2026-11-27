/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: __udivdi3_i4=0x08045bac */
typedef unsigned u32;
typedef unsigned long long u64;

struct Mp4UdtaRec {
    char pad[76];
    int (*set)(Mp4UdtaRec *r, u32 type, u64 v);
    int (*get)(Mp4UdtaRec *r, void *out);
    void *x84;
    int (*add)(Mp4UdtaRec *r, void *a, void *b, int n, u64 v);
    void *x92;
    void *x96;
    int (*map)(Mp4UdtaRec *r, u64 t, u32 movie_scale, u32 media_scale, u64 *res, u32 *x, u64 *y, u64 *z);
};

struct Mp4Udta {
    char pad[68];
    int (*add_atom)(Mp4Udta *u, Mp4UdtaRec *r);
    void *x72;
    void *x76;
    Mp4UdtaRec *rec;
};

struct Mp4Minf {
    char pad[116];
    void *mdat;
    int mdat_set;
};

struct Mp4Mdia {
    char pad[100];
    Mp4Minf *minf;
};

struct Mp4Moov {
    char pad[24];
    void *mdat;
};

struct Mp4TrefType;

struct Mp4Tref {
    char pad[72];
    int (*find)(Mp4Tref *t, u32 type, void **out);
};

struct Mp4Tkhd {
    char pad[92];
    u32 x92;
};

struct Mp4Track {
    char pad[68];
    Mp4Moov *moov;
    int (*add_atom)(Mp4Track *t, Mp4Udta *a);
    void *x76;
    void *x80;
    void *x84;
    int (*f88)(Mp4Track *t, void *a);
    int (*f92)(Mp4Track *t, void *a);
    void *x96;
    void *x100;
    void *x104;
    void *x108;
    int (*f112)(Mp4Track *t, short a);
    void *x116;
    int (*f120)(Mp4Track *t, void *a);
    void *x124;
    int (*f128)(Mp4Track *t, short a);
    void *x132;
    void *x136;
    void *x140;
    void *x144;
    Mp4Tkhd *tkhd;
    Mp4Mdia *media;
    Mp4Udta *udta;
    Mp4Tref *tref;
};

struct Mp4Rd;

int mp4_udta_create(Mp4Udta **u) __asm__("FUN_0813b4c0");
int mp4_udta_rec_create(Mp4UdtaRec **r) __asm__("FUN_0813a6e0");
int mp4_track_duration(Mp4Track *t, u64 *d) __asm__("FUN_0812cec0");
int mp4_track_movie(Mp4Track *t, void **moov) __asm__("FUN_0812d200");
int mp4_track_media(Mp4Track *t, void **media) __asm__("FUN_0812d240");
int mp4_file_timescale(void *moov, u32 *s) __asm__("FUN_0812f7e0");
int mp4_media_scale(void *media, u32 *s) __asm__("FUN_08131600");
int mp4_media_handler(void *media, u32 *type, int x) __asm__("FUN_08132760");
int mp4_rd_create(void *moov, Mp4Track *t, Mp4Rd **out) __asm__("FUN_0812ec60");
int mp4_rd_create_mode(void *moov, Mp4Track *t, Mp4Rd **out) __asm__("FUN_0812f440");

int mp4_track_udta_get(Mp4Track *t, void *out) __asm__("FUN_0812d420");
int mp4_track_udta_get(Mp4Track *t, void *out)
{
    int err = 0;
    Mp4Udta *udta;
    Mp4UdtaRec *rec;

    if (!t || !out) {
        err = -2;
        goto bail;
    }
    udta = t->udta;
    if (udta && (rec = udta->rec))
        err = rec->get(rec, out);
    else
        *(int *)out = err;
bail:
    return err;
}

int mp4_track_udta_set(Mp4Track *t, u32 type) __asm__("FUN_0812d4a0");
int mp4_track_udta_set(Mp4Track *t, u32 type)
{
    int err = -2;
    u64 d;
    Mp4Udta *udta;
    Mp4UdtaRec *rec;

    if (!t)
        goto bail;
    err = mp4_track_duration(t, &d);
    if (err)
        goto bail;
    udta = t->udta;
    if (!udta) {
        err = mp4_udta_create(&udta);
        if (err)
            goto bail;
        err = t->add_atom(t, udta);
        if (err)
            goto bail;
    }
    rec = udta->rec;
    if (!rec) {
        err = mp4_udta_rec_create(&rec);
        if (err)
            goto bail;
        err = udta->add_atom(udta, rec);
        if (err)
            goto bail;
    }
    err = rec->set(rec, type, d);
bail:
    return err;
}

int mp4_track_atom(Mp4Track *t, u32 type, void **out) __asm__("FUN_0812d560");
int mp4_track_atom(Mp4Track *t, u32 type, void **out)
{
    int err = 0;
    void *a;
    Mp4Tref *tref;

    if (!t || !out) {
        err = -2;
        goto bail;
    }
    a = 0;
    tref = t->tref;
    if (tref) {
        err = tref->find(tref, type, &a);
        if (err)
            goto bail;
    }
    *out = a;
bail:
    return err;
}
