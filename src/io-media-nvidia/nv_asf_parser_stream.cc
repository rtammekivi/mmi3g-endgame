/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __ashldi3=0x08295020 */
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvGuid {
    unsigned char b[16];
};

struct NvAsfStreamObj {
    NvGuid guid;
    unsigned long long size;
    unsigned char *data;
    unsigned long long pos;
    NvGuid type;
    NvGuid ecc;
    unsigned long long time_offset;
    unsigned tsd_len;
    unsigned ecc_len;
    unsigned num : 7;
    unsigned reserved : 8;
    unsigned encrypted : 1;
    unsigned x88;
    unsigned char *tsd;
    unsigned char *ecc_data;
};

template <class T> static inline void NvRead(unsigned n, unsigned char *&p, T &v)
{
    v = 0;
    for (unsigned i = 0, s = 0; i < n; i++, s += 8)
        v |= (T)*p++ << s;
}

template <> inline void NvRead<unsigned long long>(unsigned n, unsigned char *&p, unsigned long long &v)
{
    v = 0;
    for (unsigned i = 0, s = 0; i < n; i++, s += 8)
        v |= (unsigned long long)*p++ << s;
    __asm__ ("" : : "r" (&v));
}

struct CNvAsfParser {
    void *io;
    int state;
    unsigned long long pos;
    char pad16[20];
    unsigned char *cur;

    int Need(unsigned n, int f) __asm__("FUN_0811fae0");
    int ReadGuid(NvGuid *g) __asm__("FUN_081202c0");
    int ReadData(unsigned n, unsigned char **p) __asm__("FUN_0811fd80");
    int ReadStream(NvAsfStreamObj *o) __asm__("FUN_08119640");

    template <class T> int Read(T *v)
    {
        int r = Need(sizeof(T), 0);
        if (NV_FAILED(r) || r == 1)
            return r;
        NvRead(sizeof(T), cur, *v);
        return 0;
    }
};

int CNvAsfParser::ReadStream(NvAsfStreamObj *const o)
{
    int r = ReadGuid(&o->type);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = ReadGuid(&o->ecc);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(&o->time_offset);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(&o->tsd_len);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(&o->ecc_len);
    if (NV_FAILED(r) || r == 1)
        return r;
    unsigned short flags;
    r = Read(&flags);
    if (NV_FAILED(r) || r == 1)
        return r;
    o->num = flags & 0x7f;
    o->reserved = (flags & 0x7f80) >> 7;
    o->encrypted = flags >> 15;
    r = Read(&o->x88);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = ReadData(o->tsd_len, &o->tsd);
    if (NV_FAILED(r) || r == 1)
        return r;
    int hr = ReadData(o->ecc_len, &o->ecc_data);
    if (NV_FAILED(hr) || hr == 1)
        return hr;
    return 0;
}
