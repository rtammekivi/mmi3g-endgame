/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc _ZdaPv=0x08045984 memmove=0x080450d8 memcpy=0x0804524c memset=0x08045954 _ZdlPv=0x08045420 */
extern "C" {
void *memmove(void *d, const void *s, unsigned n);
void *memcpy(void *d, const void *s, unsigned n);
void *memset(void *d, int c, unsigned n);
void _ZdlPv(void *p);
}
void *operator new[](unsigned int n);
void operator delete[](void *p);

#define FM_ADJ(p, o) ((p) + *(int *)(*(char **)(p) - (o)))

template <class T> inline const T &fm_min(const T &a, const T &b)
{
    if (b < a)
        return b;
    return a;
}

struct FmLock {
    int d[2];
};

struct FmRefCount {
    void *vptr;
    int x4;
    char mutex[8];
    int refs;
};

struct FmRefBuf {
    char pad[44];
    FmRefCount rc;
};

struct FmBuf {
    long long t0;
    long long t8;
    int x16;
    int x20;
    unsigned size;
    unsigned used;
    char *buf;
    char *cur;
};

void fm_lock_ctor(FmLock *l, void *m) __asm__("FUN_08165640");
void fm_lock_dtor(FmLock *l) __asm__("FUN_08165740");

int fm_refbuf_unused(FmRefBuf *p) __asm__("FUN_0817f420");
int fm_refbuf_unused(FmRefBuf *p)
{
    FmRefCount *rc = &p->rc;
    FmLock l;
    fm_lock_ctor(&l, rc->mutex);
    int r = rc->refs == 0;
    fm_lock_dtor(&l);
    return r;
}

int fm_refbuf_refs(FmRefBuf *p)
{
    FmRefCount *rc = &p->rc;
    FmLock l;
    fm_lock_ctor(&l, rc->mutex);
    int r = rc->refs;
    fm_lock_dtor(&l);
    return r;
}

void fm_buf_alloc(FmBuf *b, unsigned n)
{
    b->size = n;
    b->used = 0;
    char *p = new char[n];
    b->x16 = 0;
    b->x20 = 0;
    b->buf = p;
    b->cur = p;
    b->t8 = 0;
    b->t0 = 0;
}

void fm_buf_alloc2(FmBuf *b, unsigned n)
{
    b->size = n;
    b->used = 0;
    char *p = new char[n];
    b->x16 = 0;
    b->x20 = 0;
    b->buf = p;
    b->cur = p;
    b->t8 = 0;
    b->t0 = 0;
}

void fm_buf_free(FmBuf *b)
{
    if (b->buf)
        delete[] b->buf;
    b->buf = 0;
    b->cur = 0;
}

void fm_buf_free2(FmBuf *b)
{
    if (b->buf)
        delete[] b->buf;
    b->buf = 0;
    b->cur = 0;
}

unsigned fm_buf_used(FmBuf *b)
{
    return b->used;
}

unsigned fm_buf_size(FmBuf *b)
{
    return b->size;
}

char *fm_buf_data(FmBuf *b)
{
    return b->buf;
}

char *fm_buf_cur(FmBuf *b)
{
    return b->cur;
}

void fm_buf_reset(FmBuf *b)
{
    b->cur = b->buf;
    b->used = 0;
    b->x16 = 0;
    b->x20 = 0;
    b->t8 = 0;
    b->t0 = 0;
}

void fm_buf_consume(FmBuf *b, char *p)
{
    char *end = b->cur + b->used;
    if (p > end)
        p = end;
    b->used -= p - b->cur;
    if (p >= b->buf + b->size)
        p -= b->size;
    memmove(b->cur, p, b->used);
    b->x16 = 0;
    b->x20 = 0;
    b->t8 = 0;
    b->t0 = 0;
}

unsigned fm_buf_write(FmBuf *b, const void *src, unsigned n)
{
    unsigned avail = b->size - b->used;
    unsigned m = fm_min(avail, n);
    memcpy(b->cur + b->used, src, m);
    b->used += m;
    return m;
}

unsigned fm_buf_zero(FmBuf *b, unsigned n)
{
    unsigned avail = b->size - b->used;
    unsigned m = fm_min(avail, n);
    memset(b->cur + b->used, 0, m);
    b->used += m;
    return m;
}

void fm_buf_dtor(void **p)
{
    *p = (void *)0x082b8214;
}

void fm_th_buf_dtor(char *p)
{
    fm_buf_dtor((void **)FM_ADJ(p, 28));
}

void fm_buf_ddtor(void **p)
{
    *p = (void *)0x082b8214;
    _ZdlPv(p);
}

void fm_th_buf_ddtor(char *p)
{
    fm_buf_ddtor((void **)FM_ADJ(p, 28));
}

void fm_rb_dtor(char *p) __asm__("FUN_0817ee60");
void fm_rb_ddtor(char *p) __asm__("FUN_0817ef80");
int fm_rb_release(FmRefBuf *p) __asm__("FUN_0817f300");
int fm_refbuf_add_ref(FmRefBuf *p) __asm__("FUN_0817f2c0");

void fm_th_rb_dtor(char *p)
{
    fm_rb_dtor(FM_ADJ(p, 28));
}

void fm_th_rb_ddtor(char *p)
{
    fm_rb_ddtor(FM_ADJ(p, 28));
}

int fm_th_rb_add_ref(char *p)
{
    return fm_refbuf_add_ref((FmRefBuf *)FM_ADJ(p, 12));
}

int fm_th_rb_release(char *p)
{
    return fm_rb_release((FmRefBuf *)FM_ADJ(p, 16));
}

int fm_th_rb_unused(char *p)
{
    return fm_refbuf_unused((FmRefBuf *)FM_ADJ(p, 20));
}

int fm_th_rb_refs(char *p)
{
    return fm_refbuf_refs((FmRefBuf *)FM_ADJ(p, 24));
}

void fm_rc_dtor(void **p)
{
    *p = (void *)0x082b8214;
}

void fm_rc_ddtor(void **p)
{
    *p = (void *)0x082b8214;
    _ZdlPv(p);
}

int fm_rc_add_ref(FmRefCount *rc)
{
    FmLock l;
    fm_lock_ctor(&l, rc->mutex);
    int r = ++rc->refs;
    fm_lock_dtor(&l);
    return r;
}

int fm_th_rc_add_ref(char *p)
{
    return fm_rc_add_ref((FmRefCount *)FM_ADJ(p, 12));
}
