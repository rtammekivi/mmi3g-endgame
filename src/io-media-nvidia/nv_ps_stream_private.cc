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

extern const char s_ac3[] __asm__("s_082b271c");
extern const char s_private[] __asm__("s_082b2720");
extern const char s_dts[] __asm__("s_082b2774");
extern const char s_sdds[] __asm__("s_082b2778");
extern const char s_lpcm[] __asm__("s_082b2780");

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
    int (*sub)(NvPsOwner *s, int a, unsigned limit);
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

    int Peek8(unsigned off, unsigned char *v)
    {
        char *p = cur + off;
        if (p < end) {
            *v = *p;
            return 0;
        }
        need = p - end + 1;
        return 0x80000013;
    }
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
    int SetPosition(long long t) __asm__("FUN_08125480");
    int Payload(unsigned char id, char *p, unsigned n, unsigned a, unsigned b) __asm__("FUN_08125d00");
    int PayloadPkt(unsigned char id, unsigned a, unsigned b) { return Payload(id, pkt, len, a, b); }
    int Skip() __asm__("FUN_081260a0");
    int LpcmInfo(NvAudioInfo *o) __asm__("FUN_08127360");
    int Ac3Info(NvAudioInfo *o) __asm__("FUN_08127440");
    int DtsInfo(NvAudioInfo *o) __asm__("FUN_08127760");
    int Pes(int priv) __asm__("FUN_08129120");
    int Private() __asm__("FUN_08127a40");
    long long Time()
    {
        long long t = x12c * 100 / 9;
        return t >= x174 ? x17c + (t - x174) : 0;
    }
};

int NvMpegPsStreamParser:: Private()
{
    unsigned char sub;
    NvAudioInfo info;
    unsigned hsz;
    int kind;
    const char *name;
    short w;
    int rc;
    int r = Pes(0);
    if (NV_FAILED(r)) { rc = r; goto out; }
    sub = 0;
    if (hdrlen) {
        r = Peek8(hdrlen, &sub);
        if (r < 0) { rc = r; goto out; }
    }
    if ((sub & 0xe0) == 0x40) {
        x140 = sub & 0x1f;
        if (id0[2] == 0xff) {
            id0[2] = x140;
            id1[2] = code;
            id2[2] = sub;
        } else if (id1[2] == 0xff && id0[2] == (sub & 0x1f)) {
            id1[2] = code;
            id2[2] = sub;
        }
        if (!en[2] || id2[2] != sub)
            goto skip;
        if (x0f0[2]) {
            x0f0[2] = 0;
            if (NV_FAILED(owner->vt->sub(owner, x140, limit)))
                { rc = 0x8000000a; goto out; }
            { rc = 3; goto out; }
        }
        r = PayloadPkt(2, hdrlen, 0);
        if (r != 0 && r != (int)0x80000013) { rc = r; goto out; }
        { rc = 3; goto out; }
    }
    name = 0;
    if (x0f0[1])
        __builtin_memset(&info, 0, sizeof info);
    switch (sub & 0xf8) {
    case 0x80:
        name = s_ac3;
        kind = 0;
        hsz = 4;
        break;
    case 0x88:
        name = s_dts;
        kind = 3;
        hsz = 4;
        break;
    case 0x90:
        name = s_sdds;
        kind = 4;
        hsz = 4;
        break;
    case 0xa0:
        kind = 1;
        hsz = 7;
        name = s_lpcm;
        if (x0f0[1]) {
            r = LpcmInfo(&info);
            if (__builtin_expect(r < 0, 1)) { rc = r; goto out; }
        }
        break;
    default:
        goto skip;
    }
    if (cur + hdrlen + hsz > end) {
        need = cur + hdrlen + hsz - end;
        { rc = 0x80000013; goto out; }
    }
    if (x16 != 9 && x16 != kind)
        goto skip;
    x140 = sub & 7;
    if (id0[1] == 0xff) {
        id0[1] = x140;
        id1[1] = code;
        id2[1] = sub;
        x16 = kind;
    } else if ((id1[1] == 0xff || id2[1] == 0xff) && id0[1] == (sub & 7)) {
        int &fmt = x16;
        id1[1] = code;
        id2[1] = sub;
        fmt = kind;
    }
    if (!en[1] || id2[1] != sub)
        goto skip;
    r = Peek16(hdrlen + 2, &w);
    if (r < 0)
        { rc = 0x8000000a; goto out; }
    if (!x128 && x0fc[1]) { rc = Skip(); goto out; }
    x0fc[1] = 0;
    if (x128 && (!en[0] || x0fc[0] == 1)) {
        r = SetPosition(Time());
        if (__builtin_expect(r != 0, 1)) { rc = r; goto out; }
    }
    if (x0f0[1]) {
        x0f0[1] = 0;
        info.bitrate = limit;
        if (kind == 0)
            Ac3Info(&info);
        else if (kind == 3)
            DtsInfo(&info);
        r = owner->vt->audio(owner, x140, kind, &info);
        if (NV_FAILED(r))
            { rc = 0x8000000a; goto out; }
    } else {
        nv_trace_nop(nv_trace_get(), 4, s_private, name, x140, x52, len - hdrlen - hsz, x56,
                     x128 ? (int)(Time() / 1000) : 0);
        r = PayloadPkt(1, hdrlen + hsz, 0);
    }
    if (__builtin_expect(r == 0 || r == (int)0x80000013, 0))
        rc = 3;
    else
        rc = r;
    goto out;
skip:
    rc = Skip();
out:
    return rc;
}
