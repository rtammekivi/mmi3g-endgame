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

struct NvAsfCodecName {
    char pad0[36];
    NvGuid guid;
    unsigned short len;
    const unsigned short *name;
};

struct NvAsfGuidData {
    char pad0[36];
    NvGuid guid;
    unsigned len;
    const unsigned char *data;
};

struct NvAsfContentDesc {
    char pad0[36];
    unsigned short title_len;
    unsigned short author_len;
    unsigned short copyright_len;
    unsigned short desc_len;
    unsigned short rating_len;
    NvWStr title;
    NvWStr author;
    NvWStr copyright;
    NvWStr desc;
    NvWStr rating;
};

struct CNvAsfParser {
    char pad0[36];
    const unsigned char *cur;
    void *alloc;

    int Need(unsigned n, int f) __asm__("FUN_0811fae0");
    int Alloc(unsigned n) __asm__("FUN_0811fa80");
    int ReadGuid(NvGuid *g) __asm__("FUN_081202c0");
    int ReadBytes(unsigned n, const unsigned char **p) __asm__("FUN_0811fd80");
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
    int CodecName(NvAsfCodecName *o) __asm__("FUN_0811aec0");
    int GuidData(NvAsfGuidData *o) __asm__("FUN_0811af80");
    int ContentDesc(NvAsfContentDesc *o) __asm__("FUN_0811b040");
};

int CNvAsfParser::ContentDesc(NvAsfContentDesc *const o)
{
    int r = Read(o->title_len);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->author_len);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->copyright_len);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->desc_len);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->rating_len);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = ReadWStr(o->title_len, &o->title);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = ReadWStr(o->author_len, &o->author);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = ReadWStr(o->copyright_len, &o->copyright);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = ReadWStr(o->desc_len, &o->desc);
    if (NV_FAILED(r) || r == 1)
        return r;
    int r2 = ReadWStr(o->rating_len, &o->rating);
    if (NV_FAILED(r2) || r2 == 1)
        return r2;
    return 0;
}
