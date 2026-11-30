/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvGuid {
    unsigned char b[16];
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

struct CNvAsfParser {
    char pad0[36];
    const unsigned char *cur;

    int Need(unsigned n, int f) __asm__("FUN_0811fae0");
    int ReadGuid(NvGuid *g) __asm__("FUN_081202c0");
    int ReadWChars(unsigned n, const unsigned short **p) __asm__("FUN_0811fe60");
    template <class T> int Read(T &v)
    {
        int r = Need(sizeof(T), 0);
        if (NV_FAILED(r) || r == 1)
            return r;
        NvRead(cur, v);
        return 0;
    }
    int GuidName(NvAsfGuidName *o) __asm__("FUN_0811c6a0");
};

int CNvAsfParser::GuidName(NvAsfGuidName *const o)
{
    int r = ReadGuid(&o->guid);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->len);
    if (NV_FAILED(r) || r == 1)
        return r;
    int r2 = ReadWChars(o->len, &o->name);
    if (NV_FAILED(r2) || r2 == 1)
        return r2;
    return 0;
}
