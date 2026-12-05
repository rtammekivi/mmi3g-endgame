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
        v |= (T)*p++ << s;
}

struct NvAsfMetaEntry {
    unsigned short lang;
    unsigned short stream;
    unsigned short name_len;
    unsigned short type;
    unsigned value_len;
    NvWStr name;
    union {
        NvWStr s;
        const unsigned char *b;
        unsigned short bl;
        unsigned u32;
        unsigned long long u64;
        unsigned short u16;
        NvGuid guid;
    } value;
};

struct NvAsfMetadata {
    char pad0[36];
    unsigned short count;
    NvAsfMetaEntry *entries;
};

struct CNvAsfParser {
    char pad0[36];
    const unsigned char *cur;
    void *alloc;

    int Need(unsigned n, int f) __asm__("FUN_0811fae0");
    int Alloc(unsigned n) __asm__("FUN_0811fa80");
    int ReadBytes(unsigned n, const unsigned char **p) __asm__("FUN_0811fd80");
    int ReadWStr(unsigned n, NvWStr *s) __asm__("FUN_081201e0");
    int ReadGuid(NvGuid *g) __asm__("FUN_081202c0");
    template <class T> int Read(T &v)
    {
        int r = Need(sizeof(T), 0);
        if (NV_FAILED(r) || r == 1)
            return r;
        NvRead(cur, v);
        return 0;
    }
    int MetadataLib(NvAsfMetadata *o) __asm__("FUN_0811d180");
};

int CNvAsfParser::MetadataLib(NvAsfMetadata *o)
{
    int r = Read(o->count);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Alloc(o->count * sizeof(NvAsfMetaEntry));
    if (NV_FAILED(r) || __builtin_expect(r == 1, 0))
        return r;
    o->entries = (NvAsfMetaEntry *)alloc;
    for (unsigned i = 0; i < o->count; i++) {
        r = Read(o->entries[i].lang);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = Read(o->entries[i].stream);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = Read(o->entries[i].name_len);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = Read(o->entries[i].type);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = Read(o->entries[i].value_len);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = ReadWStr(o->entries[i].name_len, &o->entries[i].name);
        if (NV_FAILED(r) || r == 1)
            return r;
        switch (o->entries[i].type) {
        case 0:
            r = ReadWStr(o->entries[i].value_len, &o->entries[i].value.s);
            break;
        case 1:
            r = ReadBytes(o->entries[i].value_len, &o->entries[i].value.b);
            break;
        case 2:
            r = Read(o->entries[i].value.bl);
            break;
        case 3:
            r = Read(o->entries[i].value.u32);
            break;
        case 4:
            r = Read(o->entries[i].value.u64);
            break;
        case 5:
            r = Read(o->entries[i].value.u16);
            break;
        case 6:
            r = ReadGuid(&o->entries[i].value.guid);
            break;
        default:
            return 0x80000018;
        }
        if (NV_FAILED(r) || r == 1)
            return r;
    }
    return 0;
}
