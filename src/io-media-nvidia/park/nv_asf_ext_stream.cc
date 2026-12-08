/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcmp=0x08045828 __ashldi3=0x08295020 */
extern "C" int memcmp(const void *a, const void *b, unsigned int n);

static inline bool NV_FAILED(int r) { return r < 0; }

struct NvGuid {
    unsigned char b[16];
    bool operator!=(const NvGuid &o) const { return memcmp(this, &o, 16) != 0; }
};

extern const unsigned char asf_guids[] __asm__("d_082b1ea3");

template <class T> static inline void NvRead(unsigned n, const unsigned char *&p, T &v)
{
    v = 0;
    for (unsigned i = 0, s = 0; i < n; i++, s += 8)
        v |= (T)*p++ << s;
}

struct NvWStr {
    const unsigned short *p;
    unsigned n;
};

struct NvAsfObjHdr {
    NvGuid guid;
    unsigned long long size;
    unsigned char *data;
    unsigned long long pos;
};

struct NvAsfStreamName {
    unsigned short lang;
    unsigned short len;
    NvWStr name;
};

struct NvAsfPayloadExt {
    NvGuid guid;
    unsigned short size;
    unsigned info_len;
    const unsigned char *info;
};

struct NvAsfStreamFlags {
    unsigned reliable : 1;
    unsigned seekable : 1;
    unsigned no_cleanpoints : 1;
    unsigned resend : 1;
    unsigned reserved : 28;
};

struct NvAsfStreamProps {
    NvAsfObjHdr h;
    char rest[64];
};

struct NvAsfExtStream {
    NvAsfObjHdr h;
    unsigned long long start;
    unsigned long long end;
    unsigned bitrate;
    unsigned buffer;
    unsigned fullness;
    unsigned alt_bitrate;
    unsigned alt_buffer;
    unsigned alt_fullness;
    unsigned max_obj;
    NvAsfStreamFlags flags;
    unsigned short stream;
    unsigned short lang;
    unsigned long long frame_time;
    unsigned short name_count;
    unsigned short ext_count;
    NvAsfStreamName *names;
    NvAsfPayloadExt *exts;
    int has_props;
    NvAsfStreamProps props;
};

struct CNvAsfParser {
    char pad0[32];
    unsigned long obj_pos;
    const unsigned char *cur;
    void *alloc;

    int Need(unsigned n, int f) __asm__("FUN_0811fae0");
    int Alloc(unsigned n) __asm__("FUN_0811fa80");
    int ReadGuid(NvGuid *g) __asm__("FUN_081202c0");
    int ReadBytes(unsigned n, const unsigned char **p) __asm__("FUN_0811fd80");
    int ReadWStr(unsigned n, NvWStr *s) __asm__("FUN_081201e0");
    int Advance(unsigned n) __asm__("FUN_08120120");
    int ReadObject(NvAsfObjHdr *o) __asm__("FUN_08119060");
    int StreamProps(NvAsfStreamProps *o) __asm__("FUN_08119640");
    template <class T> int Read(T &v)
    {
        int r = Need(sizeof(T), 0);
        if (NV_FAILED(r) || r == 1)
            return r;
        NvRead(sizeof(T), cur, v);
        return 0;
    }
    int ExtStream(NvAsfExtStream *o) __asm__("FUN_0811be40");
};

int CNvAsfParser::ExtStream(NvAsfExtStream *o)
{
    int r = Read(o->start);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->end);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->bitrate);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->buffer);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->fullness);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->alt_bitrate);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->alt_buffer);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->alt_fullness);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->max_obj);
    if (NV_FAILED(r) || r == 1)
        return r;
    unsigned f;
    r = Read(f);
    if (NV_FAILED(r) || r == 1)
        return r;
    NvAsfStreamFlags fl = o->flags;
    fl.reliable = f & 1;
    fl.seekable = (f >> 1) & 1;
    fl.no_cleanpoints = (f >> 2) & 1;
    fl.resend = (f >> 3) & 1;
    fl.reserved = f >> 4;
    o->flags = fl;
    r = Read(o->stream);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->lang);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->frame_time);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->name_count);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->ext_count);
    if (NV_FAILED(r) || r == 1)
        return r;
    unsigned sz = o->name_count * sizeof(NvAsfStreamName);
    r = Alloc(sz + o->ext_count * sizeof(NvAsfPayloadExt));
    if (NV_FAILED(r) || r == 1)
        return r;
    o->names = (NvAsfStreamName *)alloc;
    o->exts = (NvAsfPayloadExt *)((char *)alloc + sz);
    for (unsigned i = 0; i < o->name_count; i++) {
        r = Read(o->names[i].lang);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = Read(o->names[i].len);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = ReadWStr(o->names[i].len, &o->names[i].name);
        if (NV_FAILED(r) || r == 1)
            return r;
    }
    for (unsigned i = 0; i < o->ext_count; i++) {
        r = ReadGuid(&o->exts[i].guid);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = Read(o->exts[i].size);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = Read(o->exts[i].info_len);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = ReadBytes(o->exts[i].info_len, &o->exts[i].info);
        if (NV_FAILED(r) || r == 1)
            return r;
    }
    unsigned rem = (unsigned)o->h.size - obj_pos;
    if (rem > 77) {
        r = ReadObject(&o->props.h);
        if (NV_FAILED(r) || r == 1)
            return r;
        if (o->props.h.guid != *(const NvGuid *)(asf_guids + 1 + 16 * 7) || o->props.h.size > rem)
            return 0x80000018;
        r = StreamProps(&o->props);
        if (NV_FAILED(r) || r == 1)
            return r;
        o->has_props = 1;
    }
    rem = (unsigned)o->h.size - obj_pos;
    if (rem) {
        r = Advance(rem);
        if (NV_FAILED(r) || r == 1)
            return r;
    }
    return 0;
}
