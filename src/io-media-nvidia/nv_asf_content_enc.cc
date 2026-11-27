/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-regmove */
static inline bool NV_FAILED(int r) { return r < 0; }

template <class T> static inline void NvRead(const unsigned char *&p, T &v, unsigned n = sizeof(T))
{
    v = 0;
    for (unsigned i = 0, s = 0; i < n; i++, s += 8)
        v |= *p++ << s;
}

struct NvAsfStr {
    const char *p;
    unsigned n;
};

struct NvAsfLStr {
    unsigned len;
    NvAsfStr s;
};

struct NvAsfContentEnc {
    char pad0[36];
    unsigned secret_len;
    const unsigned char *secret;
    NvAsfLStr type;
    NvAsfLStr key;
    NvAsfLStr url;
};

struct CNvAsfParser {
    char pad0[36];
    const unsigned char *cur;

    int Need(unsigned n, int f) __asm__("FUN_0811fae0");
    int ReadBytes(unsigned n, const unsigned char **p) __asm__("FUN_0811fd80");
    int ReadStr(unsigned n, NvAsfStr *s) __asm__("FUN_08120160");
    template <class T> int Read(T &v)
    {
        int r = Need(sizeof(T), 0);
        if (NV_FAILED(r) || r == 1)
            return r;
        NvRead(cur, v);
        return 0;
    }
    int ContentEnc(NvAsfContentEnc *o) __asm__("FUN_0811ba40");
};

int CNvAsfParser:: ContentEnc(NvAsfContentEnc *o)
{
    int r = Read(o->secret_len);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = ReadBytes(o->secret_len, &o->secret);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->type.len);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = ReadStr(o->type.len, &o->type.s);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->key.len);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = ReadStr(o->key.len, &o->key.s);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->url.len);
    if (NV_FAILED(r) || r == 1)
        return r;
    int r2 = ReadStr(o->url.len, &o->url.s);
    if (NV_FAILED(r2) || r2 == 1)
        return r2;
    return 0;
}
