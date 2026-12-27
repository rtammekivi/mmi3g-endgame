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

struct gm_sched {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual int At(int a, unsigned int ptm, int what, int b);
};

struct gm_clock {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual gm_sched *sched();
};

struct gm_owner {
    virtual void v0();
    virtual void v1();
    virtual gm_clock *clock();
};

struct gm_stream0 {
    virtual void v0();
};

struct gm_stream : gm_stream0, gm_owner {
    int At(int a, unsigned int ptm, int what, int b) { return clock()->sched()->At(a, ptm, what, b); }
};

struct gm_dvd {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void *info();
    virtual void v7();
    virtual gm_stream *stream();
    virtual void v9();
    virtual void *disc();
};

struct gm_base {
    virtual void v0();
    virtual void v1();
    virtual gm_dvd *dvd();
};

gm_pgc *gm_get_pgc(void *info) __asm__("FUN_08202d00");
unsigned int gm_dl_count(gm_pgc *p, int id) __asm__("FUN_0826f600");
int gm_dl_get(gm_pgc *p, int id, int n) __asm__("FUN_0826f660");

unsigned int gm_dl_time(gm_pgc *p, int id, int n) __asm__("FUN_0826f7e0");
unsigned int gm_pgc_start(gm_pgc *p, unsigned int id) __asm__("FUN_0826f3a0");
unsigned int gm_pgc_play(gm_pgc *p, unsigned int id) __asm__("FUN_0826f3e0");
unsigned int gm_pgc_pause(gm_pgc *p, unsigned int id) __asm__("FUN_0826f420");
int gm_pgc_asvun(gm_pgc *p, unsigned int id) __asm__("FUN_0826f4e0");
unsigned int gm_still_hi(gm_pgc *p, unsigned int id) __asm__("FUN_0826f520");
unsigned int gm_still_lo(gm_pgc *p, unsigned int id) __asm__("FUN_0826f560");
unsigned int gm_pgc_count(gm_pgc *p) __asm__("FUN_0826f2a0");
void *gm_disc_regs(void *disc) __asm__("FUN_08205ae0");
void gm_regs_asv(void *regs, unsigned short n) __asm__("FUN_08261160");

extern const char gm_s_deliver[] __asm__("s_082bba8c");
extern const char gm_s_ptm[] __asm__("s_082bbabc");
extern const char gm_s_asvu[] __asm__("s_082bbaf0");
extern const char gm_s_pgn[] __asm__("s_082bbb2c");
extern const char gm_s_dlist[] __asm__("s_082bbb64");

struct gm_u2 { unsigned int a, b; };
struct gm_entry {
    char name[32];
    int off;
};

struct gm_dl {
    int x0;
    int x4;
    int busy;
    int x12;
    unsigned int id;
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
    unsigned int x3ec;
    unsigned int x3f0;

    int Deliver() __asm__("FUN_0820aca0");
    int Play(unsigned int a, int asvn) __asm__("FUN_0820b280");
};

int gm_nav::Deliver()
{
    gm_pgc *pgc = gm_get_pgc(bp()->dvd()->info());
    unsigned int count = gm_dl_count(pgc, dl.id);
    int asvn = gm_dl_get(pgc, dl.id, dl.n);
    nv_trace_nop(nv_trace_get(), 3, gm_s_deliver, dl.id, asvn, dl.n, count);
    unsigned int off = gm_dl_time(pgc, dl.id, dl.n);
    unsigned int ptm = gm_pgc_start(pgc, dl.id);
    ptm += off;
    nv_trace_nop(nv_trace_get(), 3, gm_s_ptm, ptm, off / 90000, off % 90000 / 9000);
    int r = Play(ptm, asvn);
    if (r != 0)
        return r;
    x3ec = gm_still_hi(pgc, dl.id);
    x3f0 = gm_still_lo(pgc, dl.id);
    gm_regs_asv(gm_disc_regs(bp()->dvd()->disc()), asvn);
    int flag = 0;
    if (x3ec == 0 && __builtin_expect(dl.n < count, 0)) {
        off = gm_dl_time(pgc, dl.id, dl.n + 1);
        ptm = gm_pgc_start(pgc, dl.id);
        ptm += off;
        if (ptm > 36000)
            ptm -= 36000;
        nv_trace_nop(nv_trace_get(), 3, gm_s_dlist, ptm, off / 90000, off % 90000 / 9000);
        bp()->dvd()->stream()->At(0, ptm, 3, flag);
    } else {
        if (dl.id < gm_pgc_count(pgc)) {
            if (gm_pgc_asvun(pgc, dl.id + 1) == dl.x12) {
                ptm = gm_pgc_start(pgc, dl.id + 1);
                if (ptm > 36000)
                    ptm -= 36000;
                nv_trace_nop(nv_trace_get(), 3, gm_s_pgn, ptm, ptm / 5400000, ptm % 5400000 / 90000);
                bp()->dvd()->stream()->At(0, ptm, 4, flag);
            } else {
                ptm = gm_pgc_start(pgc, dl.id) + gm_pgc_play(pgc, dl.id) - gm_pgc_pause(pgc, dl.id);
                nv_trace_nop(nv_trace_get(), 3, gm_s_asvu, ptm, ptm / 5400000, ptm % 5400000 / 90000);
                bp()->dvd()->stream()->At(0, ptm, 5, flag);
            }
        }
    }
    dl.busy = 0;
    return 0;
}
