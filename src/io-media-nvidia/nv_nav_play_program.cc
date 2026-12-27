/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c */
extern "C" int atexit(void (*f)(void));
extern "C" void *_Znaj(unsigned int n);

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
void go_trace_tcf(void) __asm__("FUN_08216b00");

static inline nv_trace *nv_trace_get(void)
{
    if (nv_trace_guard == 0) {
        nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(go_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_go_program[] __asm__("s_082bbe00");
extern const char s_go_start[] __asm__("s_082bbe18");
extern const char s_go_play[] __asm__("s_082bbe3c");
extern const char s_go_pause[] __asm__("s_082bbe64");
extern const char s_go_asvun[] __asm__("s_082bbe88");

struct go_pgc;

unsigned int go_pgc_start(go_pgc *p, int n) __asm__("FUN_0826f3a0");
unsigned int go_pgc_play(go_pgc *p, int n) __asm__("FUN_0826f3e0");
unsigned int go_pgc_pause(go_pgc *p, int n) __asm__("FUN_0826f420");
int go_pgc_next(go_pgc *p, int n) __asm__("FUN_0826f360");
int go_still_asvun(go_pgc *p, int n) __asm__("FUN_0826f4e0");
unsigned int go_still_hi(go_pgc *p, int n) __asm__("FUN_0826f520");
unsigned int go_still_lo(go_pgc *p, int n) __asm__("FUN_0826f560");
go_pgc *go_get_pgc(void *info) __asm__("FUN_08202d00");
void *go_info_vts(void *info) __asm__("FUN_08202c80");
int go_asvs_load(void *vts, int n) __asm__("FUN_081fe3e0");
int go_stream_dlist(void *s, int asvun, int prog, unsigned int n) __asm__("FUN_0820ac40");

struct go_dvd {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void *info();
    virtual void v7();
    virtual void *stream();
    virtual void v9();
    virtual void *disc();
};

struct go_base {
    virtual void v0();
    virtual void v1();
    virtual go_dvd *dvd();
};

struct go_b0 {
    virtual void w0();
    int x4;
};

struct go_ats : go_b0, go_base {
    char pad12[124 - 12];
    int prog;
    char pad128[220 - 128];
    unsigned int still_hi;
    unsigned int still_lo;

    int PlayProgram(int prog) __asm__("FUN_08211dc0");
    int InitAudio() __asm__("FUN_082143e0");
    int PlayA(int cell) __asm__("FUN_08212460");
};

int go_ats::PlayProgram(int prog)
{
    go_pgc *pgc = go_get_pgc(dvd()->info());
    this->prog = prog;
    nv_trace_nop(nv_trace_get(), 3, s_go_program, prog);
    nv_trace_nop(nv_trace_get(), 3, s_go_start, go_pgc_start(pgc, prog), go_pgc_start(pgc, prog) / 90000);
    nv_trace_nop(nv_trace_get(), 3, s_go_play, go_pgc_play(pgc, prog), go_pgc_play(pgc, prog) / 90000);
    nv_trace_nop(nv_trace_get(), 3, s_go_pause, go_pgc_pause(pgc, prog), go_pgc_pause(pgc, prog) / 90000);
    int asvun = go_still_asvun(pgc, prog);
    nv_trace_nop(nv_trace_get(), 3, s_go_asvun, asvun);
    int r = go_asvs_load(go_info_vts(dvd()->info()), asvun);
    if (r != 0)
        return r;
    r = InitAudio();
    if (r != 0)
        return r;
    still_hi = go_still_hi(pgc, prog);
    still_lo = go_still_lo(pgc, prog);
    go_stream_dlist(dvd()->stream(), asvun, prog, 1);
    return PlayA(go_pgc_next(pgc, prog));
}
