/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-gcse */
/* asmtree-syms: _ZdlPv=0x08045420 memset=0x08045954 */
extern "C" void _ZdlPv(void *p);
extern "C" void *memset(void *, int, unsigned int) throw();

extern char gc_idpb_vt[] __asm__("d_082bb0f4");

struct gc_idpb {
    void *vt;
};

struct gc_rel {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void Release(int type, void *p);
};

struct gc_src {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void Prepare(void *a, void *b);
    virtual void Commit(void *a, void *b);
    virtual int Index();
};

struct gc_ref {
    int ref;
    int mv;
};

struct gc_mbi {
    char x0[6];
    signed char x6;
    char pad7[44 - 7];
    short a;
    short b;
    char pad48[0x184 - 48];
    gc_ref r[2][4];
};

struct gc_blk {
    char b[0xf64];
};

struct gc_ctx {
    gc_src *src;
    gc_rel *rel;
    char a8[0x110 - 8];
    char a110[0x218 - 0x110];
    int w;
    int h;
    int x220;
    int x224;
    int x228;
    int x22c;
    int x230;
    int x234;
    int x238;
    int x23c;
    int cur;
    char *x244;
    char *x248;
    gc_mbi *mbs;
    gc_mbi *mb;
    gc_blk *blks;
    gc_blk *blk;
    void *y[32];
    void *c[32];
};

struct gc_bufs {
    void *y;
    gc_mbi *mbs;
    gc_blk *blks;
};

void gc_ctx_free(gc_ctx *c) __asm__("FUN_081e5b40");

void gc_idpb_dtor(gc_idpb *d) __asm__("FUN_081e0560");
void gc_idpb_dtor0(gc_idpb *d) __asm__("FUN_081e0580");
void gc_ctx_ctor2(gc_ctx *c) __asm__("FUN_081e05a0");
void gc_ctx_ctor1(gc_ctx *c) __asm__("FUN_081e0600");
void gc_ctx_dtor2(gc_ctx *c) __asm__("FUN_081e0660");
void gc_ctx_dtor1(gc_ctx *c) __asm__("thunk_FUN_081e5b40");
void gc_ctx_set_src(gc_ctx *c, gc_src *s, gc_rel *r) __asm__("FUN_081e06a0");
void gc_ctx_close(gc_ctx *c) __asm__("FUN_081e06c0");
int gc_ctx_init(gc_ctx *c, int w, int h, int a, int b) __asm__("FUN_081e0700");
void gc_ctx_set_pic(gc_ctx *c, int a, int b, int x, gc_bufs bf) __asm__("FUN_081e0780");
void gc_ctx_prepare(gc_ctx *c, int a, int b) __asm__("FUN_081e08e0");
int gc_ctx_mb_x6(gc_ctx *c, int i) __asm__("FUN_081e0940");
void gc_ctx_set_mb(gc_ctx *c, int i) __asm__("FUN_081e09a0");

void gc_ctx_set_pic(gc_ctx *c, int a, int b, int x, gc_bufs bf)
{
    int j;

    c->x228 = a;
    c->x22c = b;
    c->x230 = x;
    int t = 0;
    if (c->x224 != 0) {
        if (b == 0)
            t = 1;
    }
    int k = 2 * c->src->Index();
    { register __typeof__(c) c_h __asm__("r8") = c;
    c_h->x234 = t;
    }
    for (j = 0; j < 2; j++) {
        if (j == 0 && c->x22c && c->x230)
            continue;
        if (j == 1 && c->x22c && !c->x230)
            break;
        if (c->y[k + j]) {
            c->rel->Release(0, c->y[k + j]);
            c->y[k + j] = 0;
        }
        if (__builtin_expect(!!(c->c[k + j]), 1)) {
            c->rel->Release(1, c->c[k + j]);
            c->c[k + j] = 0;
        }
    }
    if (c->blks) {
        c->rel->Release(2, c->blks);
        c->blks = 0;
    }
    int s;
    if (c->x22c && c->x230)
        s = 1;
    else
        s = 0;
    c->y[k + s] = bf.y;
    c->x244 = (char *)bf.y;
    c->c[k + s] = bf.mbs;
    c->mbs = bf.mbs;
    c->blks = bf.blks;
}
