/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-regmove */
static inline bool NV_FAILED(int r) { return r < 0; }

template <class T> static inline void NvRead(const unsigned char *&p, T &v, unsigned n = sizeof(T))
{
    v = 0;
    for (unsigned i = 0, s = 0; i < n; i++, s += 8)
        v |= *p++ << s;
}

struct NvAsfLenData {
    char pad0[36];
    unsigned len;
    const unsigned char *data;
};

struct NvAsfIdLenData {
    char pad0[36];
    unsigned id;
    unsigned len;
    const unsigned char *data;
};

struct NvAsfRawObj {
    char pad0[16];
    unsigned size;
    char pad20[16];
    const unsigned char *data;
};

struct CNvAsfParser {
    char pad0[36];
    const unsigned char *cur;

    int Need(unsigned n, int f) __asm__("FUN_0811fae0");
    int ReadBytes(unsigned n, const unsigned char **p) __asm__("FUN_0811fd80");
    template <class T> int Read(T &v)
    {
        int r = Need(sizeof(T), 0);
        if (NV_FAILED(r) || r == 1)
            return r;
        NvRead(cur, v);
        return 0;
    }
    int LenData(NvAsfLenData *o) __asm__("FUN_0811bc20");
    int IdLenData(NvAsfIdLenData *o) __asm__("FUN_0811bce0");
    int RawData(NvAsfRawObj *o) __asm__("FUN_0811bde0");
};

int CNvAsfParser:: LenData(NvAsfLenData *o)
{
    int r = Read(o->len);
    if (NV_FAILED(r) || r == 1)
        return r;
    int r2 = ReadBytes(o->len, &o->data);
    if (NV_FAILED(r2) || r2 == 1)
        return r2;
    return 0;
}

int CNvAsfParser:: IdLenData(NvAsfIdLenData *o)
{
    int r = Read(o->id);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->len);
    if (NV_FAILED(r) || r == 1)
        return r;
    int r2 = ReadBytes(o->len, &o->data);
    if (NV_FAILED(r2) || r2 == 1)
        return r2;
    return 0;
}

int CNvAsfParser:: RawData(NvAsfRawObj *o)
{
    int r = ReadBytes(o->size - 24, &o->data);
    if (NV_FAILED(r) || r == 1)
        return r;
    return 0;
}
