/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: __fpscr_values=0x0837a6b4 __divdi3_i4=0x08045630 */
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvEsCtl;

struct NvEsOwner {
    int x0[3];
    NvEsCtl *ctl;
};

struct NvEsSt {
    char pad0[0x2c];
    int x1e8;
    int x1ec;
    int has_audio;
    int has_video;
    unsigned step;
};

struct NvEs {
    void *vt;
    char pad4[0x44];
    volatile float speed;
    char pad4c[0x30];
    NvEsOwner o;
    char demux[0xf0];
    char queue[0x40];
    NvEsSt st;
    volatile long long pos;
    unsigned vtype;
    int width;
    int height;
    float f210;
    float f214;
    char b218;
    int x21c;
    int x220;
    int x224;
    int x228;
    char b22c;
    int x230;
    int x234;
    int atype;
    int a23c;
    int a240;
    int a244;
    int a248;
    long long vtime;
    long long atime;
};

struct NvEsTime {
    volatile long long pos;
    int valid;
    int x12;
};

struct NvEsVInfo {
    char pad0[0x428];
    char b428;
    int x42c;
    int x430;
    int x434;
    int x438;
    char b43c;
    int fourcc;
    int pad444;
    int x448;
    int x44c;
    float x450;
    float x454;
    int pad458[2];
    int x460;
    int x464;
};

struct NvEsAInfo {
    int type;
    int pad4;
    int x8;
    int x12;
    int x16;
    int x20;
};

int nv_queue_init(void *q, int size) __asm__("FUN_08106ec0");
int nv_queue_destroy(void *q) __asm__("FUN_08106ee0");
int nv_es_start(void *d, int x, void *p) __asm__("FUN_08120f20");
int nv_es_close(void *d) __asm__("FUN_08120fc0");
int nv_es_seek(void *d, long long t, long long *out) __asm__("FUN_08121da0");
int nv_es_mode(void *d, int mode) __asm__("FUN_08121e80");

int nv_es_src_open(NvEs *s, NvEsCtl *ctl) __asm__("FUN_080ed920");
int nv_es_src_open(NvEs *s, NvEsCtl *ctl)
{
    s->o.ctl = ctl;
    int r = nv_queue_init(s->queue, 0x1800000);
    if (NV_FAILED(r))
        return r;
    return 0;
}

int nv_es_src_close(NvEs *s) __asm__("FUN_080ed960");
int nv_es_src_close(NvEs *s)
{
    nv_queue_destroy(s->queue);
    nv_es_close(s->demux);
    return 0;
}

int nv_es_src_start(NvEs *s, int x) __asm__("FUN_080ed9a0");
int nv_es_src_start(NvEs *s, int x)
{
    s->st.x1e8 = 0x800;
    s->st.x1ec = 0x10000;
    s->st.has_audio = 0;
    s->st.has_video = 0;
    int r = nv_es_start(s->demux, x, &s->o.x0[1]);
    if (NV_FAILED(r))
        return r;
    return 0;
}

int nv_es_src_get_time(NvEs *s, NvEsTime *t) __asm__("FUN_080ed9e0");
int nv_es_src_get_time(NvEs *s, NvEsTime *t)
{
    int off = s->st.has_audio ? 0x254 : 0x24c;
    long long *p = (long long *)((char *)s + off);
    t->pos = *p * 9 / 100;
    t->valid = 1;
    t->x12 = 1;
    return 0;
}

int nv_es_src_get_vinfo(NvEs *s, NvEsVInfo *v) __asm__("FUN_080eda40");
int nv_es_src_get_vinfo(NvEs *s, NvEsVInfo *v)
{
    switch (s->vtype) {
    case 0:
        v->fourcc = 0x3447504d;
        v->x448 = s->width;
        v->x44c = s->height;
        v->x454 = s->f210;
        v->x450 = s->f214;
        v->x460 = s->x234;
        v->x464 = s->x230;
        s->st.has_video = 1;
        return 0;
    case 2:
        v->fourcc = 0x34363248;
        v->x448 = s->width;
        v->x44c = s->height;
        v->x454 = s->f210;
        v->x450 = s->f214;
        v->b428 = s->b218;
        v->x42c = s->x21c;
        v->x430 = s->x220;
        v->x434 = s->x224;
        v->x438 = s->x228;
        v->b43c = s->b22c;
        v->x460 = s->x234;
        v->x464 = s->x230;
        s->st.has_video = 1;
        return 0;
    case 1:
        v->fourcc = 0x33363248;
        v->x448 = s->width;
        v->x44c = s->height;
        v->x454 = s->f210;
        v->x450 = s->f214;
        v->x460 = s->x234;
        v->x464 = s->x230;
        s->st.has_video = 1;
        return 0;
    }
    return 1;
}

int nv_es_src_get_ainfo(NvEs *s, NvEsAInfo *a) __asm__("FUN_080edb60");
int nv_es_src_get_ainfo(NvEs *s, NvEsAInfo *a)
{
    switch (s->atype) {
    case 6:
    case 4:
        a->type = s->atype == 6 ? 1 : 32;
        a->x8 = s->a248;
        a->x20 = s->a244;
        a->x12 = s->a23c;
        a->x16 = s->a240;
        s->st.has_audio = 1;
        return 0;
    case 3:
        a->type = 39;
        a->x8 = s->a248;
        a->x20 = s->a244;
        a->x12 = s->a23c;
        a->x16 = s->a240;
        s->st.has_audio = 1;
        return 0;
    }
    return 1;
}


int nv_es_src_seek(NvEs *s, long long t, long long *out) __asm__("FUN_080edc00");
int nv_es_src_seek(NvEs *s, long long t, long long *out)
{
    long long cur;
    long long q = t * 100 / 9;
    int r = nv_es_seek(s->demux, q, &cur);
    if (NV_FAILED(r))
        return r;
    *out = cur * 9 / 100;
    return 0;
}

int nv_es_src_set_speed(NvEs *s, float speed, long long pos) __asm__("FUN_080edca0");
int nv_es_src_set_speed(NvEs *s, float speed, long long pos)
{
    s->speed = speed;
    s->pos = pos;
    float a = s->speed;
    if (a <= 1.0 && a >= 0.0)
        nv_es_mode(s->demux, 0);
    else {
        float b = s->speed;
        if (b > 1.0)
            nv_es_mode(s->demux, 1);
        else if (b < 0.0)
            nv_es_mode(s->demux, 2);
    }
    NvEsSt *st = &s->st;
    float f = s->speed;
    if (f <= 0.0)
        f = -f;
    st->step = (unsigned)(f + 0.99);
    return 0;
}
