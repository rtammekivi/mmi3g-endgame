/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c memcpy=0x0804524c getenv=0x08045198 strcmp=0x08045a50 fprintf=0x0804557c */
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
void *_Znaj(unsigned int n);
void *memcpy(void *d, const void *s, unsigned int n);
char *getenv(const char *name);
int strcmp(const char *a, const char *b);
int fprintf(void *f, const char *fmt, ...);
}

void dvd_trace_tcf(void) __asm__("FUN_080ca460");
void dvd_trace_nop(struct nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");
void dvd_trace_print(struct nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

extern const char s_rpc_failed[] __asm__("s_082a8984");
extern const char s_fpga_env[] __asm__("s_082a89b4");
extern const char s_one[] __asm__("s_082a89c4");
extern const char s_fpga_css[] __asm__("s_082a89c8");
extern const char s_no_sector[] __asm__("s_082a89e0");
extern const char s_no_auth[] __asm__("s_082a8a08");
extern const char s_no_key[] __asm__("s_082a8a2c");
extern const char s_no_enc[] __asm__("s_082a8a4c");
extern const char s_descramble[] __asm__("s_082a8a68");
extern const char s_open_failed[] __asm__("s_082a8a94");
extern const char s_m_pt[] __asm__("s_082a8abc");
extern const char s_assert[] __asm__("s_082a8ac4");
extern const char s_nvptr_h[] __asm__("s_082a8ae4");

#define NV_STDERR ((void *)0x08380678)

static inline struct nv_trace *nv_trace_get(void)
{
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
        struct nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(dvd_trace_tcf);
    }
    return &nv_trace_obj;
}

static inline bool NV_FAILED(int r) { return r < 0; }
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

struct NvAtapi;
struct NvAtapiVt {
    void *v[4];
    int (*open)(NvAtapi *a, int dev);
    void *v5;
    int (*command)(NvAtapi *a, unsigned char *cdb, int cdblen, unsigned char *buf, int len, int dir);
};
struct NvAtapi {
    NvAtapiVt *vt;
    int Open(int dev) { return vt->open(this, dev); }
    int Command(unsigned char *cdb, int cdblen, unsigned char *buf, int len, int dir)
    {
        return vt->command(this, cdb, cdblen, buf, len, dir);
    }
};

template <class T> struct NvPtr {
    T *m_pT;
    T *operator->()
    {
        (m_pT) || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x85, s_m_pt) && --*(volatile int *)0);
        return m_pT;
    }
};

struct DvdSink;
struct DvdSinkVt {
    void *v[13];
    void (*key)(DvdSink *s, char *key, int fpga);
};
struct DvdSink {
    DvdSinkVt *vt;
};

struct DvdDrive;
struct DvdDriveVt {
    void *v[4];
    int (*present)(DvdDrive *d);
    void *v5[2];
    int (*read)(DvdDrive *d, int lba, int count, unsigned int n);
};

struct DvdDrive {
    DvdDriveVt *vt;
    char pad4[9];
    char buf[0x800];
    char key[5];
    char pad812[6];
    int auth;
    int x81c;
    NvPtr<NvAtapi> atapi;
    char css[1];
};

struct DvdReq {
    char pad[20];
    unsigned char flags;
};

int dvd_reset(DvdDrive *d) __asm__("FUN_080c8440");
int dvd_rpc_state(DvdDrive *d, int *type, int *mask) __asm__("FUN_080c8480");
int dvd_rpc_set(DvdDrive *d, int region) __asm__("FUN_080c8580");
int dvd_rpc_key(DvdDrive *d, int a, int *b, int *mask) __asm__("FUN_080c86c0");
int dvd_auth_start(DvdDrive *d) __asm__("FUN_080c88a0");
void dvd_select(DvdDrive *d) __asm__("FUN_080c9320");
int dvd_find_sector(DvdDrive *d, int x, int b, int *lba) __asm__("FUN_080c97e0");
int dvd_auth_title(DvdDrive *d) __asm__("FUN_080c9920");
int dvd_auth_disc(DvdDrive *d) __asm__("FUN_080c9a60");
int dvd_read_title_key(DvdDrive *d, int a, int b) __asm__("FUN_080c9aa0");
int dvd_fpga_key(DvdDrive *d, char *key) __asm__("FUN_080c92a0");
int dvd_read_pos(DvdDrive *d, int a, int *lba, int *len) __asm__("FUN_080c94c0");
int dvd_encrypted(DvdDrive *d) __asm__("FUN_080c9880");
int dvd_descramble(void *css, DvdReq *r, char *key) __asm__("FUN_080ca6e0");
int dvd_close_dev(DvdDrive *d) __asm__("FUN_080c93a0");
DvdSink *dvd_sink(void) __asm__("FUN_0816cae0");
void nvptr_create(NvPtr<NvAtapi> *p) __asm__("FUN_0817c0e0");

int dvd_region(DvdDrive *d, unsigned char want, unsigned char *out) __asm__("FUN_080c7b40");
int dvd_region(DvdDrive *d, unsigned char want, unsigned char *out)
{
    int st[4];
    *out = 0;
    if (NV_FAILED(dvd_rpc_state(d, &st[0], &st[1]))) {
        dvd_trace_nop(nv_trace_get(), 3, s_rpc_failed);
        return 0;
    }
    if (st[0] == 0) {
        if (NV_FAILED(dvd_rpc_set(d, 0))) {
            int found = 0;
            if (want != 0) {
                *out = want;
            set:
                dvd_rpc_set(d, *out);
            } else {
                if (NV_SUCCEEDED(dvd_rpc_key(d, 0, &st[2], &st[3]))) {
                    for (unsigned int i = 0; i < 8; i++) {
                        int m = 1 << i;
                        if ((st[3] & m) == 0) {
                            found = 1;
                            *out = i + 1;
                            break;
                        }
                    }
                }
                if (found)
                    goto set;
            }
        }
    } else if (st[1] != 0) {
        for (unsigned int i = 0; i < 8; i++) {
            int m = 1 << i;
            if ((st[1] & m) == 0) {
                *out = i + 1;
                break;
            }
        }
    } else {
        *out = want;
    }
    int o;
    if (__builtin_expect(want == 0 || (o = *out) == 0 || want == o, 1))
        return 0;
    return 0x8000003e;
}

