/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c strlen=0x08045d20 strncmp=0x0804572c strchr=0x08045d50 strncpy=0x0804575c atoi=0x08045ca8 strcmp=0x08045a50 _ZNSs6assignEPKcj=0x08044fe8 */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

extern "C" int atexit(void (*fn)(void));
extern "C" void *_Znaj(unsigned int n);
extern "C" unsigned strlen(const char *s);
extern "C" int strncmp(const char *a, const char *b, unsigned n);
extern "C" char *strchr(const char *s, int c);
extern "C" char *strncpy(char *d, const char *s, unsigned n);
extern "C" int atoi(const char *s);
extern "C" int strcmp(const char *a, const char *b);
extern "C" int sprintf(char *s, const char *fmt, ...);
extern "C" int pthread_getschedparam(int tid, int *policy, void *param);
extern "C" int pthread_setschedparam(int tid, int policy, const void *param);
void nv_bt_trace_tcf(void) __asm__("FUN_080f63a0");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
extern "C" void nv_bt_latm_reset(int rate);
extern "C" void nv_bt_src_clear_stop(void *dev);
extern "C" void iom_dbg_line(const char *line, int len);

struct nv_sched_param {
    int sched_priority;
    int sched_curpriority;
    int reserved[8];
};

extern const char s_bt_prefix[] __asm__("s_082afb48");
extern const char s_bt_bad_format[] __asm__("s_082afb4c");
extern const char s_bt_pcm[] __asm__("s_082afb74");
extern const char s_bt_sbc[] __asm__("s_082afb78");
extern const char s_bt_opening[] __asm__("s_082afb7c");
extern const char s_bt_invalid_format[] __asm__("s_082afbd0");
extern const char s_bt_no_format[] __asm__("s_082afc08");
extern const char s_bt_no_channels[] __asm__("s_082afc3c");
extern const char s_bt_no_bits[] __asm__("s_082afc70");
extern const char s_bt_no_sf[] __asm__("s_082afca0");
extern const char s_bt_no_prefix[] __asm__("s_082afcd0");
extern const char s_bt_bad_name[] __asm__("s_082afcf0");

static inline nv_trace *nv_trace_get()
{
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
        nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(nv_bt_trace_tcf);
    }
    return &nv_trace_obj;
}

struct NvStr {
    char *p;
    NvStr &assign(const char *s, unsigned n) __asm__("_ZNSs6assignEPKcj");
    NvStr &assign(const char *s) { return assign(s, strlen(s)); }
};

struct NvBtFmt {
    char pad0[12];
    void *fp;
    int x8c;
    NvStr name;
    int mode;
    int fmt;
    int channels;
    int bits;
    int rate;
};

struct NvBtSrc {
    void *vt;
    char pad4[0x0c];
    int thread;
    char pad14[0x68];
    NvBtFmt f;
};

int nv_bt_src_parse(NvBtSrc *s, const char *name) __asm__("FUN_080f5400");
int nv_bt_src_parse(NvBtSrc *const s, const char *p)
{
    char buf[80];
    unsigned off = 0;
    unsigned plen = 3;
    const char *name = p;
    unsigned min = plen + 3;
    unsigned len = strlen(p);
    if (__builtin_expect(len < min, 0)) {
        nv_trace_print(nv_trace_get(), 1, s_bt_bad_name, p);
        return 0x8000000a;
    }
    if (__builtin_expect(strncmp(p, s_bt_prefix, plen) != 0, 0)) {
        nv_trace_print(nv_trace_get(), 1, s_bt_no_prefix, p);
        return 0x8000000a;
    }
    off += plen;
    if (min >= len)
        nv_trace_print(nv_trace_get(), 1, s_bt_bad_format, p);
    p += off;
    const char *q;
    int n;
    q = strchr(p, '.');
    if (__builtin_expect(!q, 0)) {
        nv_trace_print(nv_trace_get(), 1, s_bt_no_sf, name);
        return 0x8000000a;
    }
    n = q - p;
    if (__builtin_expect(n == 0, 0)) {
        nv_trace_print(nv_trace_get(), 1, s_bt_no_sf, name);
        return 0x8000000a;
    }
    strncpy(buf, p, n);
    buf[n] = 0;
    off += n + 1;
    NvBtFmt *f = &s->f;
    f->rate = atoi(buf);
    p = name + off;
    q = strchr(p, '.');
    if (__builtin_expect(!q, 0)) {
        nv_trace_print(nv_trace_get(), 1, s_bt_no_bits, name);
        return 0x8000000a;
    }
    n = q - p;
    if (__builtin_expect(n == 0, 0)) {
        nv_trace_print(nv_trace_get(), 1, s_bt_no_bits, name);
        return 0x8000000a;
    }
    strncpy(buf, p, n);
    buf[n] = 0;
    off += n + 1;
    f->bits = atoi(buf);
    p = name + off;
    q = strchr(p, '.');
    if (__builtin_expect(!q, 0)) {
        nv_trace_print(nv_trace_get(), 1, s_bt_no_channels, name);
        return 0x8000000a;
    }
    n = q - p;
    if (__builtin_expect(n == 0, 0)) {
        nv_trace_print(nv_trace_get(), 1, s_bt_no_channels, name);
        return 0x8000000a;
    }
    strncpy(buf, p, n);
    buf[n] = 0;
    off += n + 1;
    f->channels = atoi(buf);
    p = name + off;
    q = strchr(p, ':');
    if (__builtin_expect(!q, 0)) {
        nv_trace_print(nv_trace_get(), 1, s_bt_bad_format, name);
        return 0x8000000a;
    }
    n = q - p;
    if (__builtin_expect(n == 0, 0)) {
        nv_trace_print(nv_trace_get(), 1, s_bt_no_format, name);
        return 0x8000000a;
    }
    strncpy(buf, p, n);
    buf[n] = 0;
    int fmt;
    int c = strcmp(buf, s_bt_pcm);
    fmt = 31;
    if (c != 0) {
        if (strcmp(buf, "AAC") == 0) {
            fmt = 32;
            nv_bt_latm_reset(f->rate);
        } else if (__builtin_expect(strcmp(buf, s_bt_sbc) != 0, 0)) {
            nv_trace_print(nv_trace_get(), 1, s_bt_invalid_format, name);
            return 0x8000000a;
        } else
            fmt = 36;
    }
    f->fmt = fmt;
    off += n + 1;
    p = name + off;
    ((NvStr *)((char *)s + 0x90))->assign(p);
    nv_bt_src_clear_stop(s);
    if (s->thread) {
        int policy;
        nv_sched_param sp;
        if (pthread_getschedparam(s->thread, &policy, &sp) == 0 && sp.sched_priority != 16) {
            int was = sp.sched_priority;
            sp.sched_priority = 16;
            if (pthread_setschedparam(s->thread, policy, &sp) == 0) {
                char line[64];
                iom_dbg_line(line, sprintf(line, "bt src tid %d prio %d->16\n", s->thread, was));
            }
        }
    }
    nv_trace_print(nv_trace_get(), 3, s_bt_opening, p, f->rate, f->bits, f->channels);
    return 0;
}
