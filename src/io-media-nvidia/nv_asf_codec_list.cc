/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcmp=0x08045828 */
__asm__(".set __ashldi3, FUN_08295020");
extern "C" int memcmp(const void *a, const void *b, unsigned int n);

static inline bool NV_FAILED(int r) { return r < 0; }

struct NvGuid {
    unsigned char b[16];
    bool operator!=(const NvGuid &o) const { return memcmp(this, &o, 16) != 0; }
};

extern const unsigned char asf_guids[] __asm__("d_082b1ea3");

static inline const NvGuid &AsfGuid(int i)
{
    return ((const NvGuid *)(asf_guids + 1))[i];
}

struct NvWStr {
    const unsigned short *p;
    unsigned n;
};

template <class T> static inline void NvRead(const unsigned char *&p, T &v, unsigned n = sizeof(T))
{
    v = 0;
    for (unsigned i = 0, s = 0; i < n; i++, s += 8)
        v |= (T)*p++ << s;
}

struct NvAsfCodecEntry {
    unsigned short type;
    unsigned short name_len;
    NvWStr name;
    unsigned short desc_len;
    NvWStr desc;
    unsigned short info_len;
    const unsigned char *info;
};

struct NvAsfCodecList {
    char pad0[36];
    NvGuid guid;
    unsigned count;
    NvAsfCodecEntry *codecs;
};

struct NvAsfLangEntry {
    unsigned short len;
    NvWStr name;
};

struct NvAsfStreamName {
    unsigned x0;
    unsigned short x4;
    unsigned short len;
    NvWStr name;
};

struct NvAsfObjA7c0 {
    char pad0[36];
    NvGuid guid;
    unsigned short count1;
    unsigned short count2;
    NvAsfLangEntry *langs;
    NvAsfStreamName *names;
};

struct NvAsfMarker {
    unsigned long long offset;
    unsigned long long time;
    unsigned short entry_len;
    unsigned send_time;
    unsigned flags;
    unsigned desc_len;
    NvWStr desc;
};

struct NvAsfMarkers {
    char pad0[36];
    NvGuid guid;
    unsigned count;
    unsigned short x56;
    unsigned short name_len;
    NvWStr name;
    NvAsfMarker *markers;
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
    int CodecList(NvAsfCodecList *o) __asm__("FUN_0811a500");
    int ObjA7c0(NvAsfObjA7c0 *o) __asm__("FUN_0811a7c0");
    int Markers(NvAsfMarkers *o) __asm__("FUN_0811aaa0");
};

int CNvAsfParser::CodecList(NvAsfCodecList *o)
{
    int r = ReadGuid(&o->guid);
    if (NV_FAILED(r) || r == 1)
        return r;
    if (__builtin_expect(o->guid != AsfGuid(49), 0))
        return 0x80000018;
    r = Read(o->count);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Alloc(o->count * sizeof(NvAsfCodecEntry));
    if (NV_FAILED(r) || r == 1)
        return r;
    o->codecs = (NvAsfCodecEntry *)alloc;
    for (unsigned i = 0; i < o->count; i++) {
        r = Read(o->codecs[i].type);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = Read(o->codecs[i].name_len);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = ReadWStr(o->codecs[i].name_len * 2, &o->codecs[i].name);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = Read(o->codecs[i].desc_len);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = ReadWStr(o->codecs[i].desc_len * 2, &o->codecs[i].desc);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = Read(o->codecs[i].info_len);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = ReadBytes(o->codecs[i].info_len, &o->codecs[i].info);
        if (NV_FAILED(r) || r == 1)
            return r;
    }
    return 0;
}

int CNvAsfParser::ObjA7c0(NvAsfObjA7c0 *o)
{
    int r = ReadGuid(&o->guid);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->count1);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->count2);
    if (NV_FAILED(r) || r == 1)
        return r;
    unsigned n = o->count2 * sizeof(NvAsfLangEntry);
    r = Alloc(n + o->count1 * sizeof(NvAsfStreamName));
    if (NV_FAILED(r) || r == 1)
        return r;
    o->langs = (NvAsfLangEntry *)alloc;
    o->names = (NvAsfStreamName *)((char *)alloc + n);
    for (unsigned i = 0; i < o->count2; i++) {
        r = Read(o->langs[i].len);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = ReadWStr(o->langs[i].len * 2, &o->langs[i].name);
        if (NV_FAILED(r) || r == 1)
            return r;
    }
    for (unsigned i = 0; i < o->count1; i++) {
        r = Read(o->names[i].x0);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = Read(o->names[i].x4);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = Read(o->names[i].len);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = ReadWStr(o->names[i].len * 2, &o->names[i].name);
        if (NV_FAILED(r) || r == 1)
            return r;
    }
    return 0;
}

int CNvAsfParser::Markers(NvAsfMarkers *o)
{
    int r = ReadGuid(&o->guid);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->count);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->x56);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->name_len);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = ReadWStr(o->name_len, &o->name);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Alloc(o->count * sizeof(NvAsfMarker));
    if (NV_FAILED(r) || r == 1)
        return r;
    o->markers = (NvAsfMarker *)alloc;
    for (unsigned i = 0; i < o->count; i++) {
        r = Read(o->markers[i].offset);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = Read(o->markers[i].time);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = Read(o->markers[i].entry_len);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = Read(o->markers[i].send_time);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = Read(o->markers[i].flags);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = Read(o->markers[i].desc_len);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = ReadWStr(o->markers[i].desc_len * 2, &o->markers[i].desc);
        if (NV_FAILED(r) || r == 1)
            return r;
    }
    return 0;
}
