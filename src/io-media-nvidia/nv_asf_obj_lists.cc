/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool NV_FAILED(int r) { return r < 0; }

template <class T> static inline void NvRead(const unsigned char *&p, T &v, unsigned n = sizeof(T)) __attribute__((always_inline));
template <class T> static inline void NvRead(const unsigned char *&p, T &v, unsigned n)
{
    v = 0;
    for (unsigned i = 0, s = 0; i < n; i++, s += 8)
        v |= *p++ << s;
}

struct NvAsfPair {
    unsigned short a;
    unsigned short b;
};

struct NvAsfPairList {
    char pad0[36];
    unsigned x36;
    unsigned short count;
    NvAsfPair *pairs;
};

struct NvAsfBytePair {
    char pad0[36];
    unsigned char a;
    unsigned char b;
};

struct CNvAsfParser {
    char pad0[36];
    const unsigned char *cur;
    void *alloc;

    int Need(unsigned n, int f) __asm__("FUN_0811fae0");
    int Alloc(unsigned n) __asm__("FUN_0811fa80");
    template <class T> int Read(T &v)
    {
        int r = Need(sizeof(T), 0);
        if (NV_FAILED(r) || r == 1)
            return r;
        NvRead(cur, v);
        return 0;
    }
    int PairList(NvAsfPairList *o) __attribute__((always_inline));
    int PairListA(NvAsfPairList *o) __asm__("FUN_0811d6a0");
    int PairListB(NvAsfPairList *o) __asm__("FUN_0811d840");
    int PairListC(NvAsfPairList *o) __asm__("FUN_0811d9e0");
    int BytePair(NvAsfBytePair *o) __asm__("FUN_0811db80");
};

inline int CNvAsfParser:: PairList(NvAsfPairList *o)
{
    int r = Read(o->x36);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->count);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Alloc(o->count * 4);
    if (NV_FAILED(r) || r == 1)
        return r;
    o->pairs = (NvAsfPair *)alloc;
    for (unsigned i = 0; i < o->count; i++) {
        r = Read(o->pairs[i].a);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = Read(o->pairs[i].b);
        if (NV_FAILED(r) || r == 1)
            return r;
    }
    return 0;
}

int CNvAsfParser:: PairListA(NvAsfPairList *o)
{
    return PairList(o);
}

int CNvAsfParser:: PairListB(NvAsfPairList *o)
{
    return PairList(o);
}

int CNvAsfParser:: PairListC(NvAsfPairList *o)
{
    return PairList(o);
}

int CNvAsfParser:: BytePair(NvAsfBytePair *o)
{
    int r = Read(o->a);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->b);
    if (NV_FAILED(r) || r == 1)
        return r;
    return 0;
}
