/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c */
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
}

__asm__(".set __divdi3, FUN_08045630");

void nv_ps_trace_tcf(void) __asm__("FUN_08128520");
void nv_trace_nop(struct nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");

extern const char s_mp3[] __asm__("s_082b2688");
extern const char s_mpeg[] __asm__("s_082b268c");
extern const char s_audio[] __asm__("s_082b2694");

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
        atexit(nv_ps_trace_tcf);
    }
    return &nv_trace_obj;
}

static inline bool NV_FAILED(int r) { return r < 0; }

static inline int NvChk(int &r, int st)
{
    r = NV_FAILED(r) ? r : st;
    return r;
}

struct NvAudioInfo {
    int channels;
    int bits;
    int bytes;
    int rate;
    int bitrate;
};

struct NvVideoSeqInfo {
    unsigned width;
    unsigned height;
    float aspect;
    float fps;
    unsigned bitrate;
};

struct NvPsOwner;
struct NvPsOwnerVt {
    int (*begin)(NvPsOwner *s, int id, unsigned n, int *ok);
    void *v1;
    int (*data)(NvPsOwner *s, int id, int a, char *p, unsigned n, int has_ts, long long ts, long long t2, int cont,
                int x);
    int (*audio)(NvPsOwner *s, int a, int fmt, NvAudioInfo *info);
    int (*video)(NvPsOwner *s, int a, unsigned limit, bool mpeg2, NvVideoSeqInfo *info);
};
struct NvPsOwner {
    NvPsOwnerVt *vt;
};

struct NvMpegPsStreamParser {
    long long x0;
    unsigned limit;
    int x12;
    int x16;
    int x20;
    unsigned char id0[3];
    unsigned char id1[3];
    unsigned char id2[3];
    NvPsOwner *owner;
    unsigned need;
    char *buf;
    unsigned size;
    int x52;
    int x56;
    int x60;
    int x64;
    int state;
    unsigned remain;
    unsigned x76;
    int mode;
    int x84;
    char *start;
    char *end;
    char *cur;
    char local[128];
    unsigned cnt;
    int x0e8;
    int x0ec;
    long x0f0[3];
    int x0fc[3];
    int en[3];
    unsigned misses;
    int x118;
    char *pkt;
    int code;
    unsigned short len;
    unsigned char hdrlen;
    int x128;
    long long x12c;
    int x134;
    long long x138;
    int x140;
    int x144;
    int x148;
    long long x14c;
    long long x154;
    int x15c;
    long long x160;
    int x168;
    long long pos;
    long long x174;
    long long x17c;
    long long x184;

    int SetPosition(long long t) __asm__("FUN_08125480");
    int Payload(unsigned char id, char *p, unsigned n, unsigned a, unsigned b) __asm__("FUN_08125d00");
    int Skip() __asm__("FUN_081260a0");
    int PayloadPkt(unsigned char id, unsigned a, unsigned b) { return Payload(id, pkt, len, a, b); }
    int SeqHeader(unsigned off, unsigned limit, NvVideoSeqInfo *o) __asm__("FUN_08128ce0");
    int Pes(int priv) __asm__("FUN_08129120");
    int Audio() __asm__("FUN_08126f40");
    int Peek16(unsigned off, short *v)
    {
        unsigned char *p = (unsigned char *)cur + off;
        if (p + 2 <= (unsigned char *)end) {
            *v = p[0] << 8 | p[1];
            return 0;
        }
        need = (char *)p - end + 2;
        return 0x80000013;
    }
    long long Time()
    {
        long long t = x12c * 100 / 9;
        return t >= x174 ? x17c + (t - x174) : 0;
    }
};


int NvMpegPsStreamParser:: Audio()
{

    int rc = Pes(0);
    if (__builtin_expect(NV_FAILED(rc), 0))
        return rc;
    int &fmt = x16;
    if (__builtin_expect(fmt == 9 || fmt == 2 || fmt == 5, 0)) {
    bool mp3 = fmt == 5;
    if (id0[1] == 0xff || (id1[1] == 0xff && id0[1] == (code & 7))) {
        short w = 0;
        NvChk(rc, Peek16(hdrlen, &w));
        if (__builtin_expect(NV_FAILED(rc), 1))
            return rc;
        int m = 0xffe6; m &= w; mp3 = m == 0xffe2;
    }
    if (id0[1] == 0xff) {
        id0[1] = code & 7;
        id1[1] = code;
        id2[1] = 0;
        fmt = mp3 ? 5 : 2;
    } else if (id1[1] == 0xff && id0[1] == (code & 7)) {
        id1[1] = code;
        id2[1] = 0;
        fmt = mp3 ? 5 : 2;
    }
    if (!en[1] || id1[1] != (code & 0xff))
        return Skip();
    int k = 0xf4;
    register int v __asm__("r7") = *(long *)((char *)this + k);
    if (v) {
        if (!x128)
            return Skip();
        *(long *)((char *)this + k) = 0;
        NvAudioInfo info;
        __builtin_memset(&info, 0, sizeof info);
        unsigned l = limit;
        int ff = fmt;
        info.bitrate = l;
        int f = 2;
        if (ff == 5)
            f = 5;
        if (NV_FAILED(owner->vt->audio(owner, x140, f, &info)))
            return 0x8000000a;
        return 3;
    }
    if (x128 || !x0fc[1]) {
        x0fc[1] = v;
        if (x128 && (!en[0] || x0fc[0] == 1)) {
            rc = SetPosition(Time());
            if (rc)
                return rc;
        }
    } else
        return Skip();
    nv_trace_nop(nv_trace_get(), 4, s_audio, fmt == 5 ? s_mp3 : s_mpeg, code, x52, len - hdrlen, x56,
                 x128 ? (int)(Time() / 1000) : 0);
    int r = PayloadPkt(1, hdrlen, 0);
    rc = r;
    if (r != 0 && r != 0x80000013)
        return r;
    return 3;
    }
    return Skip();
}
