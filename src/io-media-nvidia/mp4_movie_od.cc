/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
typedef unsigned u32;
typedef unsigned char u8;

struct Mp4Desc {
    u32 tag;
    u32 size;
    char p8[16];
    int (*serialize)(Mp4Desc *d, char *buf);
    int (*calc_size)(Mp4Desc *d);
    int (*f32)(Mp4Desc *d);
    int (*add_desc)(Mp4Desc *d, void *x);
    int (*f40)(Mp4Desc *d);
    u32 od_id;
    void *x48;
    u32 url_len;
    char *url;
    u32 od_pl;
    u32 scene_pl;
    u32 audio_pl;
    u32 visual_pl;
    u32 graphics_pl;
    void *incs;
};

struct Mp4Od {
    u32 tag;
    u32 size;
    char p8[16];
    int (*serialize)(Mp4Od *d, char *buf);
    int (*calc_size)(Mp4Od *d);
    void (*destroy)(Mp4Od *d);
    int (*add_desc)(Mp4Od *d, void *x);
    u32 od_id;
    u32 url_len;
    char *url;
    void *incs;
    void *esds;
    void *x60;
};

struct Mp4EsInc {
    char p0[36];
    u32 track_id;
};

struct Mp4Iods {
    char p0[76];
    int (*set_desc)(Mp4Iods *a, void *d);
    u32 x80;
    Mp4Desc *desc;
};

struct Mp4MovieAtom {
    char p0[72];
    u32 (*track_count)(Mp4MovieAtom *m);
    int (*ind_track)(Mp4MovieAtom *m, u32 i, void **t);
    int (*add_atom)(Mp4MovieAtom *m, void *a);
    void *x84;
    void *x88;
    int (*new_track)(Mp4MovieAtom *m, u32 flags, void **t);
    int (*new_track_id)(Mp4MovieAtom *m, u32 flags, u32 id, void **t);
    int (*f100)(Mp4MovieAtom *m, u32 x);
    int (*set_scale)(Mp4MovieAtom *m, u32 s);
    int (*get_scale)(Mp4MovieAtom *m, u32 *s);
    int (*set_matrix)(Mp4MovieAtom *m, u32 *v);
    int (*get_matrix)(Mp4MovieAtom *m, u32 *v);
    int (*set_rate)(Mp4MovieAtom *m, u32 r);
    int (*get_rate)(Mp4MovieAtom *m, u32 *r);
    int (*set_volume)(Mp4MovieAtom *m, short v);
    int (*get_volume)(Mp4MovieAtom *m, short *v);
    void *x136;
    void *x140;
    Mp4Iods *iods;
};

struct Mp4Movie {
    u32 refs;
    void *x4;
    void *x8;
    Mp4MovieAtom *moov;
    void *mdat;
    u32 type;
    void *dh;
};

struct Mp4Stream {
    u32 x0;
    u32 debug;
    char p8[12];
    void (*destroy)(Mp4Stream *s);
};

int mp4_movie_track_count(Mp4Movie *m, u32 *n) __asm__("FUN_0812f700");
int mp4_list_count(void *l, u32 *n) __asm__("FUN_08133960");
int mp4_list_entry(void *l, u32 i, void **e) __asm__("FUN_081338a0");
int mp4_movie_es_desc(Mp4Movie *m, u32 id, int a, int b, void *sl, void **out) __asm__("FUN_0812f840");
int mp4_desc_handle(void *h, u32 size) __asm__("FUN_08134760");
int mp4_movie_od_iod(Mp4Movie *m, void *sl, void **h) __asm__("FUN_08130680");
int mp4_list_destroy(void *l) __asm__("FUN_08133840");
int mp4_list_create(void **l) __asm__("FUN_08133900");
int mp4_handle_size(void *h, u32 *n) __asm__("FUN_081348a0");
int mp4_mem_stream(char *p, u32 n, Mp4Stream **s) __asm__("FUN_08131020");
int mp4_parse_desc(Mp4Stream *s, Mp4Od **d) __asm__("FUN_08135d20");

int mp4_movie_od_iod(Mp4Movie *m, void *sl, void **h)
{
    int err;
    Mp4MovieAtom *moov;
    Mp4Iods *iods;
    Mp4Od *d;
    u32 tracks;
    u32 count;
    u32 i;
    void *saved;
    err = 0;
    if (m == 0) {
        err = -2;
        goto bail;
    }
    moov = m->moov;
    iods = moov->iods;
    if (iods->x80) {
        err = mp4_movie_track_count(m, &tracks);
        if (err)
            goto bail;
        d = (Mp4Od *)iods->desc;
        err = mp4_list_count(d->esds, &count);
        if (err)
            goto bail;
        if (count) {
            err = -6;
            goto bail;
        }
        err = mp4_list_count(d->incs, &count);
        if (err)
            goto bail;
        for (i = 0; i < count; i++) {
            Mp4EsInc *inc;
            void *es;
            err = mp4_list_entry(d->incs, i, (void **)&inc);
            if (err)
                goto bail;
            err = mp4_movie_es_desc(m, inc->track_id, 0, 0, sl, &es);
            if (err)
                goto bail;
            err = d->add_desc(d, es);
            if (err)
                goto bail;
        }
        saved = d->incs;
        d->incs = 0;
        d->tag = 1;
        err = d->calc_size(d);
        if (err)
            goto bail;
        err = mp4_desc_handle(h, d->size);
        if (err)
            goto bail;
        err = d->serialize(d, *(char **)h);
        if (err)
            goto bail;
        if (d->x60) {
            u32 n;
            u32 j;
            if (mp4_list_count(d->x60, &n))
                goto bail;
            for (j = 0; j < n; j++) {
                Mp4Od *e;
                if (mp4_list_entry(d->x60, j, (void **)&e))
                    goto bail;
                if (e)
                    e->destroy(e);
            }
            if (mp4_list_destroy(d->x60))
                goto bail;
        }
        err = mp4_list_create(&d->x60);
        d->incs = saved;
        d->tag = 17;
    }
bail:
    return err;
}

int mp4_movie_add_desc(Mp4Movie *m, void **h) __asm__("FUN_08130880");
int mp4_movie_add_desc(Mp4Movie *m, void **h)
{
    int err;
    Mp4MovieAtom *moov;
    Mp4Iods *iods;
    Mp4Desc *iod;
    u32 size;
    Mp4Stream *is;
    Mp4Od *desc;
    err = -2;
    if (m == 0)
        goto bail;
    moov = m->moov;
    iods = moov->iods;
    err = mp4_handle_size(h, &size);
    if (err)
        goto bail;
    err = mp4_mem_stream(*(char **)h, size, &is);
    if (err)
        goto bail;
    is->debug = 0;
    err = mp4_parse_desc(is, &desc);
    if (err)
        goto bail;
    is->destroy(is);
    switch (desc->tag) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 11:
    case 12:
    case 14:
    case 15:
    case 16:
    case 17:
        err = -2;
        goto bail;
    }
    iod = iods->desc;
    if (iod->tag != 16) {
        if (iod->tag != 17) {
            err = -8;
            goto bail;
        }
    }
    err = iod->add_desc(iod, desc);
bail:
    return err;
}
