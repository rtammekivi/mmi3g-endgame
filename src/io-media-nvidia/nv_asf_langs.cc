/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool NV_FAILED(int r) { return r < 0; }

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
    int ReadWStr(unsigned n, NvWStr *s) __asm__("FUN_081201e0");
    template <class T> int Read(T &v)
    {
        int r = Need(sizeof(T), 0);
        if (NV_FAILED(r) || r == 1)
            return r;
        NvRead(cur, v);
        return 0;
    }
    int Langs(NvAsfLangs *o) __asm__("FUN_0811cb80");
};

int CNvAsfParser:: Langs(NvAsfLangs *o)
{
    int r = Read(o->count);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Alloc(o->count * 12);
    if (NV_FAILED(r) || r == 1)
        return r;
    o->langs = (NvAsfLang *)alloc;
    for (unsigned i = 0; i < o->count; i++) {
        r = Read(o->langs[i].len);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = ReadWStr(o->langs[i].len, &o->langs[i].id);
        if (NV_FAILED(r) || r == 1)
            return r;
    }
    return 0;
}
