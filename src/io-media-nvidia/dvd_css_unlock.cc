/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c getenv=0x08045198 strcmp=0x08045a50 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern struct nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

extern "C" {
int atexit(void (*fn)(void));
char *getenv(const char *name) throw();
int strcmp(const char *a, const char *b) throw();
}

void dvd_trace_tcf(void) __asm__("FUN_080ca460");
void dvd_trace_nop(struct nv_trace *t, int level, const char *fmt, ...) throw() __asm__("FUN_080acae0");
void dvd_trace_print(struct nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

extern const char s_fpga_env[] __asm__("s_082a89b4");
extern const char s_one[] __asm__("s_082a89c4");
extern const char s_fpga_css[] __asm__("s_082a89c8");
extern const char s_no_sector[] __asm__("s_082a89e0");
extern const char s_no_key[] __asm__("s_082a8a2c");
extern const char s_no_enc[] __asm__("s_082a8a4c");
extern const char s_no_copyright[] __asm__("s_082a8b30");
extern const char s_no_agid[] __asm__("s_082a8b58");
extern const char s_no_auth[] __asm__("s_082a8b7c");
extern const char s_no_disc_key[] __asm__("s_082a8b9c");
extern const char s_no_decrypt[] __asm__("s_082a8bbc");

struct nv_place {
};
inline void *operator new(unsigned int, void *p, nv_place) { return p; }

struct NvTraceInit {
    int x0;
    int x4;
    int level;
    const int size;
    char *buf;
    NvTraceInit() : x0(1), x4(0), level(3), size(0x2000), buf(new char[0x2000]) {}
};

static inline struct nv_trace *nv_trace_get(void)
{
    if (nv_trace_guard == 0) {
        new (&nv_trace_obj, nv_place()) NvTraceInit;
        nv_trace_guard = 1;
        atexit(dvd_trace_tcf);
    }
    return &nv_trace_obj;
}

struct fpm_lock {
    int d[2];
    fpm_lock(void *m);
    ~fpm_lock();
};
__asm__(".set _ZN8fpm_lockC1EPv, FUN_08165640");
__asm__(".set _ZN8fpm_lockD1Ev, FUN_08165740");

struct DvdDrive {
    void *vt;
    char pad4[9];
    char buf[0x800];
    char key[5];
    char pad812[6];
    int auth;
    char pad81c[12];
    char lock[8];
    int Unlock(int start, int x, int title) __asm__("FUN_080c9be0");
};

int dvd_rpc_key(DvdDrive *d, int a, int *b, int *mask) __asm__("FUN_080c86c0");
int dvd_auth_start(DvdDrive *d) __asm__("FUN_080c88a0");
void dvd_select(DvdDrive *d) __asm__("FUN_080c9320");
int dvd_find_sector(DvdDrive *d, int x, int b, int *lba) __asm__("FUN_080c97e0");
int dvd_auth_title(DvdDrive *d) __asm__("FUN_080c9920");
int dvd_auth_disc(DvdDrive *d) __asm__("FUN_080c9a60");
int dvd_read_title_key(DvdDrive *d, int a, int b) __asm__("FUN_080c9aa0");
int dvd_fpga_key(DvdDrive *d, char *key) __asm__("FUN_080c92a0");

int DvdDrive::Unlock(int start, int x, int title)
{
    int lba = start;
    fpm_lock l(lock);
    int r;
    int fpga = 0;
    const char *e = getenv(s_fpga_env);
    if (e && !strcmp(e, s_one)) {
        dvd_trace_nop(nv_trace_get(), 3, s_fpga_css);
        fpga = 1;
    }
    dvd_select(this);
    int type, mask;
    r = dvd_rpc_key(this, 0, &type, &mask);
    if ((unsigned)r >> 31) {
        dvd_trace_print(nv_trace_get(), 1, s_no_copyright);
        return r;
    }
    r = dvd_auth_start(this);
    if ((unsigned)r >> 31) {
        dvd_trace_print(nv_trace_get(), 1, s_no_agid);
        return r;
    }
    r = dvd_auth_title(this);
    if ((unsigned)r >> 31) {
        dvd_trace_print(nv_trace_get(), 1, s_no_auth);
        return r;
    }
    r = dvd_auth_disc(this);
    if ((unsigned)r >> 31) {
        dvd_trace_print(nv_trace_get(), 1, s_no_disc_key);
        return r;
    }
    r = dvd_find_sector(this, start, x, &lba);
    if ((unsigned)r >> 31) {
        dvd_trace_print(nv_trace_get(), 1, s_no_sector);
        return r;
    }
    if (r == 1) {
        dvd_trace_print(nv_trace_get(), 3, s_no_enc);
        return 0;
    }
    r = dvd_auth_title(this);
    if ((unsigned)r >> 31) {
        dvd_trace_print(nv_trace_get(), 1, s_no_auth);
        return r;
    }
    r = dvd_read_title_key(this, title, lba);
    if ((unsigned)r >> 31) {
        dvd_trace_print(nv_trace_get(), 1, s_no_key);
        return r;
    }
    if (fpga) {
        bool ok = dvd_fpga_key(this, key) >= 0;
        if (ok)
            auth = 1;
        else {
            dvd_trace_print(nv_trace_get(), 1, s_no_decrypt);
            return 0x8000000a;
        }
    }
    return 0;
}
