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

extern const char s_video[] __asm__("s_082b2788");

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
    void *v3;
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
    int x0f0[3];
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
    int Video() __asm__("FUN_08128140");
    long long Time()
    {
        long long t = x12c * 100 / 9;
        return t >= x174 ? x17c + (t - x174) : 0;
    }
};

int NvMpegPsStreamParser:: Video()
{
    NvVideoSeqInfo info;
    int rc = Pes(0);
    if (NV_FAILED(rc))
        return rc;
    if (id0[0] == 0xff) {
        id0[0] = code & 7;
        id1[0] = code;
        id2[0] = 0;
        x12 = x148 == 1 ? 10 : 11;
    } else if (id1[0] == 0xff && id0[0] == (code & 7)) {
        id1[0] = code;
        id2[0] = 0;
        x12 = x148 == 1 ? 10 : 11;
    }
    if (id1[0] == (code & 0xff) && en[0]) {
        if (x0f0[0]) {
            NvChk(rc, SeqHeader(hdrlen, len, &info));
            int r = rc;
            if (NV_FAILED(r))
                return r;
            if (r == 1)
                return Skip();
            x0f0[0] = 0;
            if (NV_FAILED(owner->vt->video(owner, x140, limit, x148 == 2, &info)))
                return 0x8000000a;
            return 3;
        }
        if (x128 || !x0fc[0]) {
            x0fc[0] = 0;
            if (x128) {
                rc = SetPosition(Time());
                if (rc)
                    return rc;
            }
        } else
            return Skip();
        nv_trace_nop(nv_trace_get(), 4, s_video, code, x52, len - hdrlen, x56, x128 ? (int)(Time() / 1000) : 0);
        rc = PayloadPkt(0, hdrlen, 0);
        if (!rc)
            return 3;
        return rc;
    }
    if (!en[0] && (!en[1] || x0fc[1] || x0f0[1]) && x128) {
        rc = SetPosition(Time());
        if (rc)
            return rc;
    }
    return Skip();
}
