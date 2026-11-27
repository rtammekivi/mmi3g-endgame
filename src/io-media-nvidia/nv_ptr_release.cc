/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: _ZdaPv=0x08045984 _Znaj=0x08044fdc strcpy=0x08044fb8 */
struct nv_unknown {
    virtual void v0();
    virtual void release();
};

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

struct nv_handle {
    int h;
};

struct nv_props {
    int x0;
    int x4;
    float x8;
    float xc;
    int x10;
    int x14;
    int x18;
    struct nv_handle h;
    int x20;
};

extern "C" {
void *_Znaj(unsigned n);
void _ZdaPv(void *p);
}
void nv_handle_init(struct nv_handle *h) __asm__("FUN_0804fc5a");

void nvptr_release(nv_unknown **pp) __asm__("FUN_0804fab8");
void nv_buf_owner_dtor(char *x) __asm__("FUN_0804fae8");
void nv_buf_dtor(void **p) __asm__("FUN_0804fb08");
void nv_buf_free(void **p) __asm__("FUN_0804fb24");
void nv_props_init(struct nv_props *p) __asm__("FUN_0804fb50");
void nv_trace_ctor(struct nv_trace *t) __asm__("FUN_0804fbac");

void nvptr_release(nv_unknown **pp)
{
    nv_unknown *p = *pp;

    if (p) {
        *pp = 0;
        p->release();
    }
}

void nv_buf_owner_dtor(char *x)
{
    nv_buf_dtor((void **)(x + 28));
}

void nv_buf_dtor(void **p)
{
    nv_buf_free(p);
}

void nv_buf_free(void **p)
{
    if (*p)
        _ZdaPv(*p);
    *p = 0;
}

void nv_props_init(struct nv_props *p)
{
    p->x0 = 0;
    p->x4 = 0;
    p->x8 = 0.0f;
    p->xc = 0.0f;
    p->x10 = 3;
    p->x14 = 0;
    p->x18 = 0;
    nv_handle_init(&p->h);
    p->x20 = 0;
}

void nv_trace_ctor(struct nv_trace *t)
{
    t->x0 = 1;
    t->x4 = 0;
    t->level = 3;
    t->size = 0x2000;
    t->buf = (char *)_Znaj(t->size);
}
