/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c strcmp=0x08045a50 */
extern "C" int atexit(void (*f)(void));
extern "C" void *_Znaj(unsigned int n);
extern "C" int strcmp(const char *a, const char *b);

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

void nv_trace_nop(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");
void gm_trace_tcf(void) __asm__("FUN_0820b8a0");

static inline nv_trace *nv_trace_get(void)
{
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
        nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(gm_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char gm_s_next[] __asm__("s_082bba1c");
extern const char gm_s_prev[] __asm__("s_082bba44");
extern const char gm_s_link[] __asm__("s_082bba68");

struct gm_pgc;

struct gm_obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void *f16();
};

struct gm_dvd {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void *info();
};

struct gm_base {
    virtual void v0();
    virtual void v1();
    virtual gm_dvd *dvd();
};

gm_pgc *gm_get_pgc(void *info) __asm__("FUN_08202d00");
unsigned int gm_dl_count(gm_pgc *p, int id) __asm__("FUN_0826f600");
int gm_dl_get(gm_pgc *p, int id, int n) __asm__("FUN_0826f660");
int gm_obj_dlist(void *p, int id) __asm__("FUN_08211d80");

struct gm_entry {
    char name[32];
    int off;
};

struct gm_dl {
    int x0;
    int x4;
    int busy;
    int x12;
    int id;
    unsigned int n;
};

struct gm_nav {
    int x0;
    char base_[4];
    gm_base *bp() { return (gm_base *)base_; }
    char pad8[100 - 8];
    gm_entry tab1[8];
    gm_entry tab2[8];
    char pad3a4[0x37c - 0x2a4];
    gm_dl dl;
    char pad394[0x3ec - 0x394];
    int x3ec;

    int Lookup(const char *name, int base) __asm__("FUN_0820a840");
    int NextDlist() __asm__("FUN_0820a8e0");
    int PrevDlist() __asm__("FUN_0820aa00");
    int LinkDlist(unsigned int n) __asm__("FUN_0820ab20");
    int SetDlist(int a, int id, unsigned int n) __asm__("FUN_0820ac40");
    int ObjDlist() __asm__("FUN_0820ac60");
    int Play(int a, int asvn) __asm__("FUN_0820b280");
};

int gm_nav::Lookup(const char *name, int base)
{
    unsigned int i;
    gm_entry *e;
    for (i = 0, e = tab1; i <= 7; i++, e++)
        if (strcmp(name, e->name) == 0)
            return e->off + base;
    for (i = 0, e = tab2; i <= 7; i++, e++)
        if (strcmp(name, e->name) == 0)
            return e->off + base;
    return base;
}

int gm_nav::NextDlist()
{
    if (dl.busy != 0 || x3ec == 0)
        return 0;
    gm_pgc *pgc = gm_get_pgc(bp()->dvd()->info());
    unsigned int count = gm_dl_count(pgc, dl.id);
    unsigned int n = dl.n;
    if (n >= count)
        return 0;
    dl.n = n + 1;
    int asvn = gm_dl_get(pgc, dl.id, n + 1);
    nv_trace_nop(nv_trace_get(), 3, gm_s_next, dl.n, count, asvn);
    return Play(0, asvn);
}

int gm_nav::PrevDlist()
{
    if (dl.busy != 0 || x3ec == 0 || dl.n <= 1)
        return 0;
    dl.n--;
    gm_pgc *pgc = gm_get_pgc(bp()->dvd()->info());
    int asvn = gm_dl_get(pgc, dl.id, dl.n);
    nv_trace_nop(nv_trace_get(), 3, gm_s_prev, dl.n, asvn);
    return Play(0, asvn);
}

int gm_nav::LinkDlist(unsigned int n)
{
    if (dl.busy != 0 || x3ec == 0)
        return 0;
    gm_pgc *pgc = gm_get_pgc(bp()->dvd()->info());
    dl.n = n;
    int asvn = gm_dl_get(pgc, dl.id, n);
    nv_trace_nop(nv_trace_get(), 3, gm_s_link, dl.n, asvn);
    return Play(0, asvn);
}

int gm_nav::SetDlist(int a, int id, unsigned int n)
{
    dl.x12 = a;
    dl.busy = 1;
    dl.id = id;
    dl.n = n;
    return 0;
}

int gm_nav::ObjDlist()
{
    gm_obj *o = (gm_obj *)bp()->dvd();
    return gm_obj_dlist(o->f16(), dl.id);
}
