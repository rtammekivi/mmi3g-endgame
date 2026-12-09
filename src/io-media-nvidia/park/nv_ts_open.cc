/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __udivdi3_i4=0x08045bac */
static inline bool NV_FAILED(int r) { return r < 0; }
struct NvTsPos {
    long long pos;
    int valid;
    int x12;
};

struct NvTsObj {
    virtual void v0();
    virtual int release();
};

struct NvTsCtl {
    virtual void v0();
    virtual void v1();
    virtual int put_a(NvTsObj *o);
    virtual int put_b(NvTsObj *o);
    virtual void v4();
    virtual int done();
    virtual int fail(int err);
};

struct NvTsDemux {
    virtual int open();
    virtual void v1();
    virtual int reset();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual int parse(unsigned char *p, int len);
};

struct NvTsInfo {
    char pad0[8];
    NvTsObj *oa;
    NvTsObj *ob;
    unsigned long long size;
    int x1d4;
    char pad1d8[8];
    int type;
    int eof;
    int err;
    unsigned long long first;
    unsigned long long last;
};

struct NvTsTime {
    unsigned long long start;
    long long cur;
    long long base;
};

struct NvTsSrc {
    virtual void v0();
    char pad4[0x88];
    NvTsCtl *ctl;
    NvTsDemux *demux;
    char file[0x18];
    unsigned char pkt[0xbc];
    unsigned char *rp;
    int rlen;
    char pad170[0x4c];
    NvTsInfo i;
    NvTsTime t;
};

int nv_file_seek(void *f, unsigned long long pos) __asm__("FUN_0819bca0");
int nv_file_open(void *f, void *arg, unsigned long long *size) __asm__("FUN_0819be60");
int nv_file_read(void *f, unsigned long long n, unsigned char *buf, unsigned long long *got) __asm__("FUN_0819cb20");
int nv_ts_find_pcr(NvTsSrc *s, unsigned long long pos, long long *pcr) __asm__("FUN_080e9c60");
int nv_ts_find_sync(NvTsSrc *s, unsigned char *buf, unsigned len, unsigned long long *off) __asm__("FUN_080e9a80");
int nv_ts_restart(NvTsSrc *s, void *arg, int x) __asm__("FUN_080ea5e0");

int nv_ts_open(NvTsSrc *s, void *arg) __asm__("FUN_080e9260");
int nv_ts_open(NvTsSrc *s, void *arg)
{
    register int pin_d0 __asm__ ("r0");
    register int pin_d1 __asm__ ("r14");
    register int pin_d2 __asm__ ("r3");
    int r = s->demux->open();
    if (NV_FAILED(r))
        return r;
    r = nv_file_open(s->file, arg, &s->i.size);
    if (NV_FAILED(r))
        return r;
    r = nv_ts_restart(s, arg, 1);
    if (NV_FAILED(r))
        return r;
    unsigned char buf[0x238];
    unsigned long long n;
    s->i.type = 0xff;
    r = nv_file_read(s->file, 0x238, buf, &n);
    if (NV_FAILED(r))
        return r;
    if (!nv_ts_find_sync(s, buf, n, &s->i.first))
        return 0x80000018;
    s->i.last = s->i.first + (s->i.size - s->i.first) / 188 * 188 - 188;
    int found = 0;
    unsigned long long end = s->i.first + 0x1cafc0;
    if (end > s->i.last)
        end = s->i.last;
    for (unsigned long long pos = s->i.first; pos <= end; pos += 188) {
        if (nv_ts_find_pcr(s, pos, &s->t.base)) {
            found = 1;
            break;
        }
    }
    long long pcr = 0;
    if (found) {
        r = nv_ts_restart(s, arg, 0);
        if (NV_FAILED(r))
            return r;
        found = 0;
        __asm__ ("" : "+r" (found));
        __asm__ volatile ("" : "=r" (pin_d0));
        unsigned long long lim = s->i.first;
        if (s->i.last - s->i.first > 0x1cafc0)
            lim = s->i.last - 0x1cafc0;
            __asm__ ("" : : "r" (pin_d0));
        for (unsigned long long pos = s->i.last; pos >= lim && pos <= s->i.last; pos -= 188) {
            if (nv_ts_find_pcr(s, pos, &pcr)) {
                found = 1;
                break;
            }
        }
        if (found) {
            __asm__ volatile ("" : "=r" (pin_d2));
            if (pcr < s->t.base)
                pcr += 0x200000000LL;
            __asm__ volatile ("");
            s->t.start = pcr - s->t.base;
            goto next;
        }
        __asm__ ("" : : "r" (pin_d2));
    }
    __asm__ volatile ("" : "=r" (pin_d1));
    s->t.start = 0;
next:
    r = nv_ts_restart(s, arg, 1);
    __asm__ ("" : : "r" (pin_d1));
    if (NV_FAILED(r))
        return r;
    r = nv_file_seek(s->file, s->i.first);
    if (NV_FAILED(r))
        return r;
    s->t.cur = 0;
    return 0;
}
