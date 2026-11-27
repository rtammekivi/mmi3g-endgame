/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
__asm__(".set __ashldi3, FUN_08295020");
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvGuid {
    unsigned char b[16];
};

template <class T> static inline void Get(const unsigned char *&p, T *v, unsigned n)
{
    *v = 0;
    for (unsigned i = 0; i < n; i++)
        *v |= (T)*p++ << (i * 8);
}

struct NvAsfDataObj {
    unsigned char guid[16];
    unsigned long long size;
    const unsigned char *data;
    unsigned long long pos;
    NvGuid file_id;
    unsigned long long packets;
    unsigned short reserved;
    unsigned long long end;
};

struct CNvAsfParser {
    char pad0[36];
    const unsigned char *cur;

    int Need(unsigned n, int f) __asm__("FUN_0811fae0");
    int ReadGuid(NvGuid *g) __asm__("FUN_081202c0");
    template <class T> int Read(T *v)
    {
        int r = Need(sizeof(T), 0);
        if (NV_FAILED(r) || r == 1)
            return r;
        Get(cur, v, sizeof(T));
        return 0;
    }
    int DataObj(NvAsfDataObj *o) __asm__("FUN_0811e200");
};

int CNvAsfParser:: DataObj(NvAsfDataObj *o)
{
    int r = ReadGuid(&o->file_id);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(&o->packets);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(&o->reserved);
    if (NV_FAILED(r) || r == 1)
        return r;
    o->end = o->pos + 50;
    return 0;
}
