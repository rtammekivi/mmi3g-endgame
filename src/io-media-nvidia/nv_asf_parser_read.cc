/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
__asm__(".set __ashldi3, FUN_08295020");
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvAsfObj {
    unsigned char guid[16];
    unsigned long long size;
    unsigned char *data;
    unsigned long long pos;
    unsigned count;
    unsigned char r1;
    unsigned char r2;
};

struct NvAsfFileObj {
    unsigned char guid[16];
    unsigned long long size;
    unsigned char *data;
    unsigned long long pos;
    unsigned char file_id[16];
    unsigned long long file_size;
    unsigned long long created;
    unsigned long long packets;
    unsigned long long play_dur;
    unsigned long long send_dur;
    unsigned long long preroll;
    unsigned broadcast : 1;
    unsigned seekable : 1;
    unsigned reserved : 30;
    unsigned min_packet;
    unsigned max_packet;
    unsigned max_bitrate;
};

template <class T> static inline void Get(unsigned char *&p, T *v, unsigned n)
{
    *v = 0;
    for (unsigned i = 0; i < n; i++)
        *v |= (T)*p++ << (i * 8);
}

struct CNvAsfParser {
    void *io;
    int state;
    unsigned long long pos;
    char pad16[20];
    unsigned char *cur;

    int Need(unsigned n, int f) __asm__("FUN_0811fae0");
    int ReadGuid(void *g) __asm__("FUN_081202c0");
    int ReadObject(NvAsfObj *o) __asm__("FUN_08119060");
    int ReadHeader(NvAsfObj *o) __asm__("FUN_08119120");
    int ReadFile(NvAsfFileObj *o) __asm__("FUN_08119200");

    template <class T> int Read(T *v)
    {
        int r = Need(sizeof(T), 0);
        if (NV_FAILED(r) || r == 1)
            return r;
        Get(cur, v, sizeof(T));
        return 0;
    }
};

int CNvAsfParser:: ReadObject(NvAsfObj *o)
{
    o->pos = pos;
    int r = ReadGuid(o);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(&o->size);
    if (NV_FAILED(r) || r == 1)
        return r;
    o->data = cur;
    return 0;
}

int CNvAsfParser:: ReadHeader(NvAsfObj *o)
{
    int r = Read(&o->count);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(&o->r1);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(&o->r2);
    if (NV_FAILED(r) || r == 1)
        return r;
    if (__builtin_expect(o->r2 != 2, 0))
        return 0x80000018;
    return 0;
}

int CNvAsfParser:: ReadFile(NvAsfFileObj *o)
{
    int r = ReadGuid(o->file_id);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(&o->file_size);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(&o->created);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(&o->packets);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(&o->play_dur);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(&o->send_dur);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(&o->preroll);
    if (NV_FAILED(r) || r == 1)
        return r;
    unsigned flags;
    r = Read(&flags);
    if (NV_FAILED(r) || r == 1)
        return r;
    o->broadcast = flags & 1;
    o->seekable = (flags & 2) >> 1;
    o->reserved = flags >> 2;
    r = Read(&o->min_packet);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(&o->max_packet);
    if (NV_FAILED(r) || r == 1)
        return r;
    int hr = Read(&o->max_bitrate);
    if (NV_FAILED(hr) || hr == 1)
        return hr;
    return 0;
}
