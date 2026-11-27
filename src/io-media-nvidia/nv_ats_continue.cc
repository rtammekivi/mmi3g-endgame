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
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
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

extern const char s_go_continue[] __asm__("s_082bbe98");
extern const char s_go_start[] __asm__("s_082bbe18");
extern const char s_go_play[] __asm__("s_082bbe3c");
extern const char s_go_pause[] __asm__("s_082bbe64");

struct go_pgc;

unsigned int go_pgc_start(go_pgc *p, int n) __asm__("FUN_0826f3a0");
unsigned int go_pgc_play(go_pgc *p, int n) __asm__("FUN_0826f3e0");
unsigned int go_pgc_pause(go_pgc *p, int n) __asm__("FUN_0826f420");
int go_pgc_next(go_pgc *p, int n) __asm__("FUN_0826f360");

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
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual int stop(int a, int mode);
};

void *go_title_info(void *info) __asm__("FUN_08202de0");
int go_disc_pos(void *disc) __asm__("FUN_08205e00");
int go_disc_type(void *disc) __asm__("FUN_08205d20");
void go_stream_set(void *s, int pos, void *title) __asm__("FUN_08208880");
int go_stream_play(void *s, unsigned int first, unsigned int last, int flag) __asm__("FUN_08207b00");
int go_stream_play_b(void *s, unsigned int first, unsigned int last, int flag) __asm__("FUN_08208160");

struct go_base {
    virtual void v0();
    virtual void v1();
    virtual go_dvd *dvd();
};

go_pgc *go_get_pgc(void *info) __asm__("FUN_08202d00");

struct go_b0 {
    virtual void w0();
    int x4;
};

struct go_ats : go_b0, go_base {
    char pad12[88 - 12];
    int x88;
    int x92;
    int x96;
    char pad100[104 - 100];
    int x104;
    int x108;
    char pad112[120 - 112];
    int x120;
    int prog;
    int x128;
    int count;

    void Continue(int prog) __asm__("FUN_08212180");
    void SetA(int n) __asm__("FUN_08212420");
    void PlayA(int cell) __asm__("FUN_08212460");
    void Play(int cell) __asm__("FUN_082125c0");
    void SetB(int n) __asm__("FUN_08212720");
    int Seek(int lbn) __asm__("FUN_08212760");
    int RangeA(unsigned int first, unsigned int last) __asm__("FUN_08212920");
    int RangeB(unsigned int first, unsigned int last) __asm__("FUN_08212a00");
    void Silent() __asm__("FUN_082166a0");
    int Started(int r) __asm__("FUN_08211880");
    int Flag() __asm__("FUN_08215f00");
};

go_pgc *go_pgc_get(go_ats *a) __asm__("FUN_082145e0");
go_pgc *go_cur_pgc(go_ats *a) __asm__("FUN_08214660");
int go_lbn_a(go_pgc *p, int n) __asm__("FUN_0826acc0");
int go_lbn_b(go_pgc *p, int n) __asm__("FUN_0826ad00");
int go_cell_has_data(go_pgc *p, int cell) __asm__("FUN_0826f460");
unsigned int go_cell_first(go_pgc *p, int cell) __asm__("FUN_0826f4a0");
unsigned int go_cell_last(go_pgc *p, int cell) __asm__("FUN_0826f4c0");

extern const char s_go_silent[] __asm__("s_082bbeb4");
extern const char s_go_rlbn[] __asm__("s_082bbed0");

void go_ats::Continue(int prog)
{
    go_pgc *pgc = go_get_pgc(dvd()->info());
    count++;
    this->prog = prog;
    nv_trace_nop(nv_trace_get(), 3, s_go_continue, prog);
    nv_trace_nop(nv_trace_get(), 3, s_go_start, go_pgc_start(pgc, prog), go_pgc_start(pgc, prog) / 90000);
    nv_trace_nop(nv_trace_get(), 3, s_go_play, go_pgc_play(pgc, prog), go_pgc_play(pgc, prog) / 90000);
    nv_trace_nop(nv_trace_get(), 3, s_go_pause, go_pgc_pause(pgc, prog), go_pgc_pause(pgc, prog) / 90000);
    Play(go_pgc_next(pgc, prog));
}

void go_ats::SetA(int n)
{
    x104 = n;
    x108 = n;
    Seek(go_lbn_a(go_pgc_get(this), n));
}

void go_ats::PlayA(int cell)
{
    x108 = cell;
    go_pgc *pgc = go_cur_pgc(this);
    if (go_cell_has_data(pgc, cell) == 0) {
        nv_trace_nop(nv_trace_get(), 3, s_go_silent, cell);
        Silent();
        return;
    }
    unsigned int first = go_cell_first(pgc, cell);
    unsigned int last = go_cell_last(pgc, cell);
    nv_trace_nop(nv_trace_get(), 3, s_go_rlbn, cell, first, last);
    RangeA(first, last);
}

void go_ats::Play(int cell)
{
    x108 = cell;
    go_pgc *pgc = go_cur_pgc(this);
    if (go_cell_has_data(pgc, cell) == 0) {
        nv_trace_nop(nv_trace_get(), 3, s_go_silent, cell);
        Silent();
        return;
    }
    unsigned int first = go_cell_first(pgc, cell);
    unsigned int last = go_cell_last(pgc, cell);
    nv_trace_nop(nv_trace_get(), 3, s_go_rlbn, cell, first, last);
    RangeB(first, last);
}

void go_ats::SetB(int n)
{
    x104 = n;
    x108 = n;
    Seek(go_lbn_b(go_pgc_get(this), n));
}
