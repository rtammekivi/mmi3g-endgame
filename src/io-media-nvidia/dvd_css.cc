/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c fprintf=0x0804557c */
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
int fprintf(void *f, const char *fmt, ...);
}

void dvd_trace_tcf(void) __asm__("FUN_080ca460");
void dvd_trace_nop(struct nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");

extern const char s_css[] __asm__("s_082a8afc");
extern const char s_no_css[] __asm__("s_082a8b14");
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

struct NvAtapi {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int Command(unsigned char *cdb, int cdblen, unsigned char *buf, int len, int dir);
};

template <class T> struct NvPtr {
    T *m_pT;
    T *operator->()
    {
        (m_pT) || (fprintf(NV_STDERR, s_assert, s_nvptr_h, 0x85, s_m_pt) && --*(volatile int *)0);
        return m_pT;
    }
};

struct DvdDrive {
    void *vt;
    char pad4[0x81c];
    NvPtr<NvAtapi> atapi;
};

int dvd_copyright(DvdDrive *d, unsigned char layer, int *cpm, int *region) __asm__("FUN_080c86c0");
int dvd_copyright(DvdDrive *d, unsigned char layer, int *cpm, int *region)
{
    unsigned char cdb[12] = { 0 };
    unsigned char buf[8] = { 0 };
    cdb[0] = 0xad;
    cdb[7] = 1;
    cdb[6] = layer;
    cdb[8] = 0;
    cdb[9] = 8;
    bool ok = d->atapi->Command(cdb, 12, buf, 8, 1) >= 0;
    if (!ok)
        return 0x8000000b;
    int c = buf[4];
    *cpm = c;
    *region = buf[5];
    if (c)
        dvd_trace_nop(nv_trace_get(), 3, s_css);
    else
        dvd_trace_nop(nv_trace_get(), 3, s_no_css);
    return 0;
}

int dvd_auth_start(DvdDrive *d) __asm__("FUN_080c88a0");
int dvd_auth_start(DvdDrive *d)
{
    unsigned char cdb[12] = { 0 };
    for (unsigned int i = 0; i < 4; i++) {
        cdb[0] = 0xa4;
        cdb[10] = (i << 6) | 0x3f;
        bool failed = d->atapi->Command(cdb, 12, 0, 0, 0) < 0;
        if (failed)
            return 0x8000000b;
    }
    return 0;
}

int dvd_report_agid(DvdDrive *d, int *agid) __asm__("FUN_080c89a0");
int dvd_report_agid(DvdDrive *d, int *agid)
{
    unsigned char cdb[12] = { 0 };
    unsigned char buf[8] = { 0 };
    for (unsigned int i = 0; i < 4; i++) {
        cdb[0] = 0xa4;
        cdb[10] = 0;
        cdb[8] = 0;
        cdb[9] = 8;
        bool ok = d->atapi->Command(cdb, 12, buf, 8, 1) >= 0;
        if (ok) {
            *agid = (buf[7] & 0xc0) >> 6;
            return 0;
        }
    }
    return 0x8000000b;
}

int dvd_send_challenge(DvdDrive *d, int agid, unsigned char *chal) __asm__("FUN_080c8ac0");
int dvd_send_challenge(DvdDrive *d, int agid, unsigned char *chal)
{
    unsigned char cdb[12] = { 0 };
    unsigned char buf[16] = { 0 };
    cdb[0] = 0xa3;
    cdb[10] = (agid << 6) | 1;
    cdb[8] = 0;
    cdb[9] = 16;
    buf[0] = 0;
    buf[1] = 14;
    buf[13] = chal[0];
    buf[12] = chal[1];
    buf[11] = chal[2];
    buf[10] = chal[3];
    buf[9] = chal[4];
    buf[8] = chal[5];
    buf[7] = chal[6];
    buf[6] = chal[7];
    buf[5] = chal[8];
    buf[4] = chal[9];
    bool ok = d->atapi->Command(cdb, 12, buf, 16, 2) >= 0;
    if (__builtin_expect(ok, 1))
        return 0;
    return 0x8000000b;
}

int dvd_report_key1(DvdDrive *d, int agid, unsigned char *key) __asm__("FUN_080c8c20");
int dvd_report_key1(DvdDrive *d, int agid, unsigned char *key)
{
    unsigned char cdb[12] = { 0 };
    unsigned char buf[12] = { 0 };
    cdb[0] = 0xa4;
    cdb[10] = (agid << 6) | 2;
    cdb[8] = 0;
    cdb[9] = 12;
    bool ok = d->atapi->Command(cdb, 12, buf, 12, 1) >= 0;
    if (!ok)
        return 0x8000000b;
    key[4] = buf[4];
    key[3] = buf[5];
    key[2] = buf[6];
    key[1] = buf[7];
    key[0] = buf[8];
    return 0;
}

int dvd_report_challenge(DvdDrive *d, int agid, unsigned char *chal) __asm__("FUN_080c8d40");
int dvd_report_challenge(DvdDrive *d, int agid, unsigned char *chal)
{
    unsigned char cdb[12] = { 0 };
    unsigned char buf[16] = { 0 };
    cdb[0] = 0xa4;
    cdb[10] = (agid << 6) | 1;
    cdb[8] = 0;
    cdb[9] = 16;
    bool ok = d->atapi->Command(cdb, 12, buf, 16, 1) >= 0;
    if (!ok)
        return 0x8000000b;
    *chal++ = buf[13];
    *chal++ = buf[12];
    *chal++ = buf[11];
    *chal++ = buf[10];
    *chal++ = buf[9];
    *chal++ = buf[8];
    *chal++ = buf[7];
    *chal++ = buf[6];
    *chal++ = buf[5];
    *chal++ = buf[4];
    return 0;
}

int dvd_send_key2(DvdDrive *d, int agid, unsigned char *key) __asm__("FUN_080c8ea0");
int dvd_send_key2(DvdDrive *d, int agid, unsigned char *key)
{
    unsigned char cdb[12] = { 0 };
    unsigned char buf[12] = { 0 };
    cdb[0] = 0xa3;
    cdb[10] = (agid << 6) | 3;
    cdb[8] = 0;
    cdb[9] = 12;
    buf[0] = 0;
    buf[1] = 10;
    buf[4] = key[4];
    buf[5] = key[3];
    buf[6] = key[2];
    buf[7] = key[1];
    buf[8] = key[0];
    bool ok = d->atapi->Command(cdb, 12, buf, 12, 2) >= 0;
    if (__builtin_expect(ok, 1))
        return 0;
    return 0x8000000b;
}
