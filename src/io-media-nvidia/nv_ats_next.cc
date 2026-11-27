/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c */
extern "C" int atexit(void (*f)(void));
extern "C" void *_Znaj(unsigned int n);

struct gp_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern gp_trace gp_trace_obj __asm__("d_083807ac");
extern char gp_trace_guard __asm__("d_0838079c");

void gp_trace_nop(gp_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");
void gp_trace_tcf(void) __asm__("FUN_08216b00");

static inline gp_trace *gp_trace_get(void)
{
    if (__builtin_expect(gp_trace_guard == 0, 0)) {
        gp_trace *t = &gp_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        gp_trace_guard = 1;
        atexit(gp_trace_tcf);
    }
    return &gp_trace_obj;
}

extern const char s_gp_sched[] __asm__("s_082bbf24");

struct gp_pgc;

struct gp_dvd {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void *stream();
};

struct gp_base {
    virtual void v0();
    virtual void v1();
    virtual gp_dvd *dvd();
};

struct gp_b0 {
    virtual void w0();
    int x4;
};

unsigned int gp_pgc_start(gp_pgc *p, int n) __asm__("FUN_0826f3a0");
unsigned int gp_pgc_play(gp_pgc *p, int n) __asm__("FUN_0826f3e0");
unsigned int gp_pgc_pause(gp_pgc *p, int n) __asm__("FUN_0826f420");
unsigned int gp_pgc_nprogs(gp_pgc *p) __asm__("FUN_0826f2a0");
int gp_pgc_ncells(gp_pgc *p) __asm__("FUN_0826f2c0");
unsigned int gp_cell_prog(gp_pgc *p, int cell) __asm__("FUN_0826f460");
int gp_stream_sched(void *s, int a, unsigned int t) __asm__("FUN_08207800");

struct gp_ats : gp_b0, gp_base {
    char pad12[108 - 12];
    int cell;
    char pad112[124 - 112];
    unsigned int prog;

    int Continue(int prog) __asm__("FUN_08212180");
    int Play(int cell) __asm__("FUN_082125c0");
    int Silent() __asm__("FUN_082166a0");
    int Next() __asm__("FUN_08216740");
};

gp_pgc *gp_cur_pgc(gp_ats *a) __asm__("FUN_08214660");

int gp_ats::Silent()
{
    if (cell == gp_pgc_ncells(gp_cur_pgc(this)))
        return Next();
    unsigned int a = gp_cell_prog(gp_cur_pgc(this), cell);
    if (gp_cell_prog(gp_cur_pgc(this), cell + 1) <= a)
        return Next();
    return Play(cell + 1);
}

int gp_ats::Next()
{
    gp_pgc *pgc = gp_cur_pgc(this);
    if (prog < gp_pgc_nprogs(pgc))
        return Continue(prog + 1);
    unsigned int t = gp_pgc_start(pgc, prog) + gp_pgc_play(pgc, prog) - gp_pgc_pause(pgc, prog);
    gp_trace_nop(gp_trace_get(), 3, s_gp_sched, t, t / 5400000, t % 5400000 / 90000);
    return gp_stream_sched(dvd()->stream(), 0, t);
}
