/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: strlen=0x08045d20 strcpy=0x08044fb8 */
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
    int (*destroy)(Mp4Od *d);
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

struct Mp4Matrix {
    u32 v[9];
};

struct Mp4Mvhd {
    char p0[76];
    unsigned long long ctime;
    unsigned long long mtime;
    char p92[92];
    u32 next_id;
};

struct Mp4Trak {
    char p0[68];
    Mp4Movie *movie;
    void *x72;
    void *x76;
    int (*set_mdat)(Mp4Trak *t, void *mdat);
};

int mp4_movie_track_count(Mp4Movie *m, u32 *n) __asm__("FUN_0812f700");
int mp4_list_count(void *l, u32 *n) __asm__("FUN_08133960");
int mp4_list_entry(void *l, u32 i, void **e) __asm__("FUN_081338a0");
int mp4_movie_es_desc(Mp4Movie *m, u32 id, int a, int b, void *sl, void **out) __asm__("FUN_0812f840");
int mp4_desc_handle(void *h, u32 size) __asm__("FUN_08134760");
int mp4_movie_od_iod(Mp4Movie *m, void *sl, void **h) __asm__("FUN_08130680");
int mp4_track_id(void *t, u32 *id) __asm__("FUN_0812d700");
void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void *mp4_malloc(u32 n) __asm__("FUN_0816fec0");
int mp4_create_moov(Mp4MovieAtom **a) __asm__("FUN_0821f720");
int mp4_create_mvhd(Mp4Mvhd **a) __asm__("FUN_0821e6e0");
int mp4_create_iods(Mp4Iods **a) __asm__("FUN_0821e480");
int mp4_create_iod(u32 tag, u32 size, u32 read, Mp4Desc **d) __asm__("FUN_081339a0");
int mp4_create_od(u32 tag, u32 size, u32 read, Mp4Od **d) __asm__("FUN_08223620");
int mp4_create_es_inc(u32 tag, u32 size, u32 read, Mp4EsInc **d) __asm__("FUN_08134bc0");
int mp4_create_mdat(void **a) __asm__("FUN_082219a0");
int mp4_create_mdat_dh(void *mdat, void **dh) __asm__("FUN_08222ba0");
extern "C" unsigned strlen(const char *s);
extern "C" char *strcpy(char *d, const char *s);
extern int mp4_movie_count __asm__("d_08381fc8");

int mp4_movie_profiles(Mp4Movie *m, u8 *od, u8 *scene, u8 *audio, u8 *visual, u8 *graphics) __asm__("FUN_0812fc00");
int mp4_movie_profiles(Mp4Movie *m, u8 *od, u8 *scene, u8 *audio, u8 *visual, u8 *graphics)
{
    int err;
    Mp4MovieAtom *moov;
    Mp4Iods *iods;
    Mp4Desc *d;
    err = 0;
    if (m == 0) {
        err = -2;
        goto bail;
    }
    moov = m->moov;
    iods = moov->iods;
    if (iods->x80 == 0) {
        err = -8;
        goto bail;
    }
    d = iods->desc;
    if (d == 0) {
        err = -8;
        goto bail;
    }
    if (d->tag == 17 || d->tag == 1)
        return 2;
    if (od)
        *od = d->od_pl;
    if (scene)
        *scene = d->scene_pl;
    if (audio)
        *audio = d->audio_pl;
    if (visual)
        *visual = d->visual_pl;
    if (graphics)
        *graphics = d->graphics_pl;
bail:
    return err;
}

int mp4_movie_iod(Mp4Movie *m, void *sl, void **h) __asm__("FUN_0812fcc0");
int mp4_movie_iod(Mp4Movie *m, void *sl, void **h)
{
    int err;
    Mp4MovieAtom *moov;
    Mp4Iods *iods;
    Mp4Desc *d;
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
    if (iods->x80 == 0)
        goto bail;
    if (iods->desc->tag == 17)
        return mp4_movie_od_iod(m, sl, h);
    err = mp4_movie_track_count(m, &tracks);
    if (err)
        goto bail;
    d = iods->desc;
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
    d->tag = 2;
    err = d->calc_size(d);
    if (err)
        goto bail;
    err = mp4_desc_handle(h, d->size);
    if (err)
        goto bail;
    err = d->serialize(d, *(char **)h);
    if (err)
        goto bail;
    err = d->f40(d);
    if (err)
        goto bail;
    d->incs = saved;
    d->tag = 16;
bail:
    return err;
}

int mp4_movie_ind_track(Mp4Movie *m, u32 i, void **out) __asm__("FUN_0812fe20");
int mp4_movie_ind_track(Mp4Movie *m, u32 i, void **out)
{
    int err;
    Mp4MovieAtom *moov;
    void *t;
    if (m == 0) {
        err = -2;
        goto bail;
    }
    moov = m->moov;
    if (i == 0 || i > moov->track_count(moov)) {
        err = -2;
        goto bail;
    }
    err = moov->ind_track(moov, i, &t);
    if (err)
        goto bail;
    if (t == 0) {
        err = -6;
        goto bail;
    }
    *out = t;
bail:
    return err;
}

int mp4_movie_track(Mp4Movie *m, u32 id, void **out) __asm__("FUN_0812fea0");
int mp4_movie_track(Mp4Movie *m, u32 id, void **out)
{
    int err;
    u32 i;
    u32 count;
    void *t;
    u32 tid;
    err = mp4_movie_track_count(m, &count);
    if (err)
        goto bail;
    if (count == 0) {
        err = -2;
        goto bail;
    }
    for (i = 1; i <= count; i++) {
        err = mp4_movie_ind_track(m, i, &t);
        if (err)
            goto bail;
        err = mp4_track_id(t, &tid);
        if (err)
            goto bail;
        if (tid == id) {
            *out = t;
            goto bail;
        }
        if (i == count)
            err = -2;
    }
bail:
    return err;
}

int mp4_movie_set_scale(Mp4Movie *m, u32 s) __asm__("FUN_0812ff80");
int mp4_movie_set_scale(Mp4Movie *m, u32 s)
{
    int err;
    Mp4MovieAtom *moov;
    err = -2;
    if (m == 0)
        goto bail;
    moov = m->moov;
    if (s == 0)
        goto bail;
    err = moov->set_scale(moov, s);
bail:
    return err;
}

int mp4_movie_set_matrix(Mp4Movie *m, Mp4Matrix *matrix) __asm__("FUN_0812ffa0");
int mp4_movie_set_matrix(Mp4Movie *m, Mp4Matrix *matrix)
{
    Mp4Matrix v;
    Mp4MovieAtom *moov;
    int err;
    err = 0;
    if (m == 0) {
        err = -2;
        goto bail;
    }
    moov = m->moov;
    if (matrix == 0) {
        v.v[0] = 0x10000;
        v.v[1] = 0;
        v.v[2] = 0;
        v.v[3] = 0;
        v.v[4] = 0x10000;
        v.v[5] = 0;
        v.v[6] = 0;
        v.v[7] = 0;
        v.v[8] = 0x40000000;
    } else
        v = *matrix;
    err = moov->set_matrix(moov, v.v);
bail:
    return err;
}

int mp4_movie_get_matrix(Mp4Movie *m, u32 *v) __asm__("FUN_08130040");
int mp4_movie_get_matrix(Mp4Movie *m, u32 *v)
{
    int err;
    Mp4MovieAtom *moov;
    err = -2;
    if (m == 0)
        goto bail;
    moov = m->moov;
    if (v == 0)
        goto bail;
    err = moov->get_matrix(moov, v);
bail:
    return err;
}

int mp4_movie_get_rate(Mp4Movie *m, u32 *r) __asm__("FUN_08130060");
int mp4_movie_get_rate(Mp4Movie *m, u32 *r)
{
    int err;
    Mp4MovieAtom *moov;
    err = -2;
    if (m == 0)
        goto bail;
    moov = m->moov;
    if (r == 0)
        goto bail;
    err = moov->get_rate(moov, r);
bail:
    return err;
}

int mp4_movie_get_volume(Mp4Movie *m, short *v) __asm__("FUN_08130080");
int mp4_movie_get_volume(Mp4Movie *m, short *v)
{
    int err;
    Mp4MovieAtom *moov;
    err = -2;
    if (m == 0)
        goto bail;
    moov = m->moov;
    if (v == 0)
        goto bail;
    err = moov->get_volume(moov, v);
bail:
    return err;
}

int mp4_movie_new_track(Mp4Movie *m, u32 flags, Mp4Trak **out) __asm__("FUN_081300a0");
int mp4_movie_new_track(Mp4Movie *m, u32 flags, Mp4Trak **out)
{
    int err;
    Mp4MovieAtom *moov;
    Mp4Trak *t;
    if (m == 0) {
        err = -2;
        goto bail;
    }
    moov = m->moov;
    err = moov->new_track(moov, flags, (void **)&t);
    if (err)
        goto bail;
    err = t->set_mdat(t, m->mdat);
    if (err)
        goto bail;
    t->movie = m;
    *out = t;
bail:
    return err;
}

int mp4_movie_new_track_id(Mp4Movie *m, u32 flags, u32 id, Mp4Trak **out) __asm__("FUN_08130100");
int mp4_movie_new_track_id(Mp4Movie *m, u32 flags, u32 id, Mp4Trak **out)
{
    int err;
    Mp4MovieAtom *moov;
    Mp4Trak *t;
    if (m == 0) {
        err = -2;
        goto bail;
    }
    moov = m->moov;
    err = moov->new_track_id(moov, flags, id, (void **)&t);
    if (err)
        goto bail;
    err = t->set_mdat(t, m->mdat);
    if (err)
        goto bail;
    t->movie = m;
    *out = t;
bail:
    return err;
}

int mp4_get_time(unsigned long long *t) __asm__("FUN_081303e0");

int mp4_new_movie(Mp4Movie **out, u32 od_id, u8 od, u8 scene, u8 audio, u8 visual, u8 graphics) __asm__("FUN_08130160");
int mp4_new_movie(Mp4Movie **out, u32 od_id, u8 od, u8 scene, u8 audio, u8 visual, u8 graphics)
{
    unsigned long long now;
    int err;
    Mp4Movie *movie;
    Mp4MovieAtom *moov;
    Mp4Mvhd *mvhd;
    Mp4Iods *iods;
    Mp4Desc *iod;
    void *mdat;
    movie = (Mp4Movie *)mp4_calloc(sizeof(Mp4Movie));
    if (movie == 0) {
        err = -3;
        goto bail;
    }
    movie->refs = 1;
    mp4_movie_count++;
    err = mp4_get_time(&now);
    if (err)
        goto bail;
    err = mp4_create_moov(&movie->moov);
    if (err)
        goto bail;
    moov = movie->moov;
    err = mp4_create_mvhd(&mvhd);
    if (err)
        goto bail;
    mvhd->next_id = 1;
    mvhd->ctime = now;
    mvhd->mtime = now;
    err = moov->add_atom(moov, mvhd);
    if (err)
        goto bail;
    moov->set_scale(moov, 600);
    err = mp4_create_iods(&iods);
    if (err)
        goto bail;
    err = mp4_create_iod(16, 0, 0, &iod);
    if (err)
        goto bail;
    iod->od_id = od_id;
    iod->od_pl = od;
    iod->scene_pl = scene;
    iod->audio_pl = audio;
    iod->visual_pl = visual;
    iod->graphics_pl = graphics;
    err = iods->set_desc(iods, iod);
    if (err)
        goto bail;
    err = moov->add_atom(moov, iods);
    if (err)
        goto bail;
    err = mp4_create_mdat(&mdat);
    movie->mdat = mdat;
    {
        void *dh;
        err = mp4_create_mdat_dh(mdat, &dh);
        if (err)
            goto bail;
        movie->dh = dh;
        movie->type = 1;
    }
    *out = movie;
bail:
    return err;
}

int mp4_movie_f100(Mp4Movie *m, u32 x) __asm__("FUN_08130300");
int mp4_movie_f100(Mp4Movie *m, u32 x)
{
    int err;
    Mp4MovieAtom *moov;
    Mp4Iods *iods;
    Mp4Desc *d;
    if (m == 0)
        return -2;
    moov = m->moov;
    if (m->type != 1)
        return 0;
    iods = moov->iods;
    if (iods == 0)
        return -8;
    d = iods->desc;
    if (d == 0)
        return -8;
    if (d->tag != 16 && d->tag != 17)
        return -8;
    return moov->f100(moov, x);
}

int mp4_movie_add_track_iod(Mp4Movie *m, void *t) __asm__("FUN_08130360");
int mp4_movie_add_track_iod(Mp4Movie *m, void *t)
{
    int err;
    Mp4MovieAtom *moov;
    Mp4Iods *iods;
    Mp4Desc *d;
    Mp4EsInc *inc;
    err = -2;
    if (m == 0)
        goto bail;
    moov = m->moov;
    if (t == 0)
        goto bail;
    iods = moov->iods;
    if (iods == 0) {
        err = -8;
        goto bail;
    }
    d = iods->desc;
    if (d == 0 || d->incs == 0) {
        err = -8;
        goto bail;
    }
    err = mp4_create_es_inc(14, 0, 0, &inc);
    if (err)
        goto bail;
    err = mp4_track_id(t, &inc->track_id);
    if (err)
        goto bail;
    err = d->add_desc(d, inc);
bail:
    return err;
}

int mp4_get_time(unsigned long long *t)
{
    int err;
    err = 0;
    if (t == 0) {
        err = -2;
        goto bail;
    }
    *t = 0x7c245f00;
bail:
    return err;
}

int mp4_new_movie_ext(Mp4Movie **out, u32 od_id, u8 od, u8 scene, u8 audio, u8 visual, u8 graphics, char *url, u8 inline_pl) __asm__("FUN_08130420");
int mp4_new_movie_ext(Mp4Movie **out, u32 od_id, u8 od, u8 scene, u8 audio, u8 visual, u8 graphics, char *url, u8 inline_pl)
{
    unsigned long long now;
    int err;
    Mp4Movie *movie;
    Mp4MovieAtom *moov;
    Mp4Mvhd *mvhd;
    Mp4Iods *iods;
    void *mdat;
    movie = (Mp4Movie *)mp4_calloc(sizeof(Mp4Movie));
    if (movie == 0) {
        err = -3;
        goto bail;
    }
    movie->refs = 1;
    mp4_movie_count++;
    err = mp4_get_time(&now);
    if (err)
        goto bail;
    err = mp4_create_moov(&movie->moov);
    if (err)
        goto bail;
    moov = movie->moov;
    err = mp4_create_mvhd(&mvhd);
    if (err)
        goto bail;
    mvhd->next_id = 1;
    mvhd->ctime = now;
    mvhd->mtime = now;
    err = moov->add_atom(moov, mvhd);
    if (err)
        goto bail;
    moov->set_scale(moov, 600);
    err = mp4_create_iods(&iods);
    if (err)
        goto bail;
    if (inline_pl) {
        Mp4Od *odd;
        err = mp4_create_od(17, 0, 0, &odd);
        if (err)
            goto bail;
        odd->od_id = od_id;
        if (*url) {
            odd->url_len = strlen(url);
            odd->url = (char *)mp4_malloc(odd->url_len);
            strcpy(odd->url, url);
        } else
            odd->url_len = 0;
        err = iods->set_desc(iods, odd);
    } else {
        Mp4Desc *iod;
        err = mp4_create_iod(16, 0, 0, &iod);
        if (err)
            goto bail;
        iod->od_id = od_id;
        iod->od_pl = od;
        iod->scene_pl = scene;
        iod->audio_pl = audio;
        iod->visual_pl = visual;
        iod->graphics_pl = graphics;
        if (*url) {
            iod->url_len = strlen(url);
            iod->url = (char *)mp4_malloc(iod->url_len);
            strcpy(iod->url, url);
        } else
            iod->url_len = 0;
        err = iods->set_desc(iods, iod);
    }
    if (err)
        goto bail;
    err = moov->add_atom(moov, iods);
    if (err)
        goto bail;
    err = mp4_create_mdat(&mdat);
    movie->mdat = mdat;
    {
        void *dh;
        err = mp4_create_mdat_dh(mdat, &dh);
        if (err)
            goto bail;
        movie->dh = dh;
        movie->type = 1;
    }
    *out = movie;
bail:
    return err;
}
