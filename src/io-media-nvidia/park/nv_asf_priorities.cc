/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvGuid {
    unsigned char b[16];
};

struct NvWStr {
    const unsigned short *p;
    unsigned n;
};

template <class T> static inline void NvRead(const unsigned char *&p, T &v, unsigned n = sizeof(T))
{
    v = 0;
    for (unsigned i = 0, s = 0; i < n; i++, s += 8)
        v |= *p++ << s;
}

struct NvAsfGuidName {
    char pad0[36];
    NvGuid guid;
    unsigned short len;
    const unsigned short *name;
};

struct NvAsfName {
    unsigned short len;
    const unsigned short *name;
};

struct NvAsfGuidNames {
    char pad0[36];
    NvGuid guid;
    unsigned short count;
    NvAsfName *names;
};

struct NvAsfPriority {
    unsigned short stream;
    unsigned : 0;
    unsigned mandatory : 1;
    unsigned reserved : 15;
};

struct NvAsfPriorities {
    char pad0[36];
    unsigned short count;
    NvAsfPriority *recs;
};

struct NvAsfGuidName2 {
    char pad0[36];
    NvGuid guid;
    unsigned x52;
    unsigned x56;
    unsigned short len;
    const unsigned short *name;
};

struct NvAsfLang {
    unsigned char len;
    NvWStr id;
};

struct NvAsfLangs {
    char pad0[36];
    unsigned short count;
    NvAsfLang *langs;
};

struct CNvAsfParser {
    char pad0[36];
    const unsigned char *cur;
    void *alloc;

    int Need(unsigned n, int f) __asm__("FUN_0811fae0");
    int Alloc(unsigned n) __asm__("FUN_0811fa80");
    int ReadGuid(NvGuid *g) __asm__("FUN_081202c0");
    int ReadWChars(unsigned n, const unsigned short **p) __asm__("FUN_0811fe60");
    int ReadWStr(unsigned n, NvWStr *s) __asm__("FUN_081201e0");
    template <class T> int Read(T &v)
    {
        int r = Need(sizeof(T), 0);
        if (NV_FAILED(r) || r == 1)
            return r;
        NvRead(cur, v);
        return 0;
    }

    int GuidNames(NvAsfGuidNames *o) __asm__("FUN_0811c760");
    int Priorities(NvAsfPriorities *o) __asm__("FUN_0811c8a0");
    int GuidName2(NvAsfGuidName2 *o) __asm__("FUN_0811ca20");
    int Langs(NvAsfLangs *o) __asm__("FUN_0811cb80");
};

int CNvAsfParser:: Priorities(NvAsfPriorities *o)
{
    int r = Read(o->count);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Alloc(o->count * 8);
    if (NV_FAILED(r) || r == 1)
        return r;
    o->recs = (NvAsfPriority *)alloc;
    for (unsigned i = 0; i < o->count; i++) {
        r = Read(o->recs[i].stream);
        if (NV_FAILED(r) || r == 1)
            return r;
        unsigned short f;
        r = Read(f);
        if (NV_FAILED(r) || r == 1)
            return r;
        o->recs[i].mandatory = f & 1;
        o->recs[i].reserved = f >> 1;
    }
    return 0;
}
