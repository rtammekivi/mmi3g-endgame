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

extern const char s_go_jumptk[] __asm__("s_082bbdd4");

struct go_track {
    char pad0[40];
    int start;
    int x44;
    int end;
    int x52;
};

struct go_tinfo {
    char pad0[24];
    go_track tracks[314];
    char pad17608[17616 - 17608];
    int idx;
    go_track &Current() { return tracks[idx]; }

    int Select(unsigned int attgrn, unsigned int utkn) __asm__("FUN_0826e100");
};

struct go_aob_name {
    char buf[28];
    go_aob_name(const char *dir, int type, int ats, int part) throw();
    const char *str() throw() __asm__("FUN_0825ad80");
};
__asm__(".set _ZN11go_aob_nameC1EPKciii, FUN_0825ad40");

int go_disc_attgrn(void *disc) __asm__("FUN_08205d80");
void go_disc_mode(void *disc, int m) __asm__("FUN_08205e20");
void go_disc_set(void *disc, int f) __asm__("FUN_08206740");
const char *go_disc_dir(void *disc) __asm__("FUN_08206a00");
go_tinfo *go_tinfo_get(void *info) __asm__("FUN_08202cc0");
int go_stream_file(void *s, const char *path, int start, int len, int flag) __asm__("FUN_082080c0");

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
    char pad12[88 - 12];
    long x88;
    char pad92[128 - 92];
    int x128;

    int JumpTk(unsigned int attgrn, unsigned int utkn) __asm__("FUN_08210b60");
    int InitTitle() __asm__("FUN_082141a0");
    int PlayTrack(unsigned int a, unsigned int b, unsigned int *c, int *d) __asm__("FUN_08215640");
    int SeekCell(int n) __asm__("FUN_08211a80");
    int SeekProgram(int n) __asm__("FUN_08211ca0");
    int Err(int r) __asm__("FUN_082117a0");
};

int go_ats::JumpTk(unsigned int attgrn, unsigned int utkn)
{
    nv_trace_nop(nv_trace_get(), 3, s_go_jumptk, attgrn, utkn);
    if (go_disc_attgrn(dvd()->disc())) {
        go_tinfo *t = go_tinfo_get(dvd()->info());
        int r = t->Select(attgrn, utkn);
        if (r != 0)
            return r;
        r = InitTitle();
        if (r != 0)
            return r;
        go_disc_mode(dvd()->disc(), 7);
        go_disc_set(dvd()->disc(), 0x10000);
        x88 = r;
        go_track &tk = t->Current();
        go_aob_name name(go_disc_dir(dvd()->disc()), 7, 1, 1);
        const char *path = name.str();
        int len = tk.end - tk.start;
        return go_stream_file(dvd()->stream(), path, 0, len, 0x10000);
    }
    unsigned int prog;
    int cell;
    int r = PlayTrack(attgrn, utkn, &prog, &cell);
    if (r != 0)
        return Err(r);
    if (cell != 0) {
        x128 = 0;
        return SeekCell(cell);
    }
    x128 = 1;
    return SeekProgram(prog);
}
