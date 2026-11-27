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

struct NvAStr {
    const char *p;
    unsigned n;
};

struct NvAsfBitrateRec {
    unsigned stream : 7;
    unsigned reserved : 9;
    unsigned bitrate;
};

struct NvAsfBitrateProps {
    char pad0[36];
    unsigned short count;
    NvAsfBitrateRec *recs;
};

struct NvAsfObjB860 {
    char pad0[36];
    unsigned x36;
    unsigned data_len;
    const unsigned char *data;
    unsigned s1_len;
    NvAStr s1;
    unsigned s2_len;
    NvAStr s2;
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
    int ReadAStr(unsigned n, NvAStr *s) __asm__("FUN_08120160");
    int BitrateProps(NvAsfBitrateProps *o) __asm__("FUN_0811b6c0");
    int ObjB860(NvAsfObjB860 *o) __asm__("FUN_0811b860");
};

int CNvAsfParser::BitrateProps(NvAsfBitrateProps *o)
{
    int r = Read(o->count);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Alloc(o->count * sizeof(NvAsfBitrateRec));
    if (NV_FAILED(r) || r == 1)
        return r;
    o->recs = (NvAsfBitrateRec *)alloc;
    for (unsigned i = 0; i < o->count; i++) {
        unsigned short f;
        r = Read(f);
        if (NV_FAILED(r) || r == 1)
            return r;
        o->recs[i].stream = f & 0x7f;
        o->recs[i].reserved = f >> 7;
        r = Read(o->recs[i].bitrate);
        if (NV_FAILED(r) || r == 1)
            return r;
    }
    return 0;
}

int CNvAsfParser::ObjB860(NvAsfObjB860 *o)
{
    int r = Read(o->x36);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->data_len);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = ReadBytes(o->data_len, &o->data);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->s1_len);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = ReadAStr(o->s1_len, &o->s1);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->s2_len);
    if (NV_FAILED(r) || r == 1)
        return r;
    NvAStr *d = &o->s2;
    unsigned n = o->s2_len;
    int r2 = ReadAStr(n, d);
    if (NV_FAILED(r2) || r2 == 1)
        return r2;
    return 0;
}
