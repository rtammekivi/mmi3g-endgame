/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcmp=0x08045828 */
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

template <class T> static inline void NvRead(const unsigned char *&p, T &v, unsigned n = sizeof(T))
{
    v = 0;
    for (unsigned i = 0, s = 0; i < n; i++, s += 8)
        v |= *p++ << s;
}

void NvReadGuid(const unsigned char *&p, NvGuid &g) __asm__("FUN_081203a0");

extern const NvGuid asf_guid41 __asm__("nv_asf_guid41");
extern const NvGuid asf_guid42 __asm__("nv_asf_guid42");

struct NvAsfWaveFmt {
    unsigned short tag;
    char pad2[18];
    const unsigned char *extra;
};

struct NvWmaProExtra {
    unsigned short bits;
    unsigned channel_mask;
    unsigned x8;
    unsigned x12;
    unsigned short flags;
    unsigned short x18;
};

bool NvParseWmaProExtra(const NvAsfWaveFmt *wf, NvWmaProExtra *e) __asm__("FUN_08119b40");
bool NvParseWmaProExtra(const NvAsfWaveFmt *wf, NvWmaProExtra *e)
{
    if ((unsigned short)(wf->tag - 0x162) > 1)
        return false;
    const unsigned char *p = wf->extra;
    NvRead(p, e->bits);
    NvRead(p, e->channel_mask);
    NvRead(p, e->x8);
    NvRead(p, e->x12);
    NvRead(p, e->flags);
    NvRead(p, e->x18);
    return true;
}

bool NvParseAmrExtra(const NvAsfWaveFmt *wf, unsigned *mode) __asm__("FUN_08119c60");
bool NvParseAmrExtra(const NvAsfWaveFmt *wf, unsigned *mode)
{
    if ((unsigned short)(wf->tag - 0x7a21) > 1)
        return false;
    const unsigned char *p = wf->extra;
    NvRead(p, *mode);
    return true;
}

struct NvAsfObjHdr {
    char pad0[36];
    NvGuid type;
    char pad52[12];
};

struct NvAsfTypeData {
    char pad0[28];
    const unsigned char *data;
    const unsigned char *data2;
};

struct NvAsfType36 {
    unsigned char a;
    unsigned short b;
    unsigned short c;
    unsigned short d;
    const unsigned char *rest;
};

struct NvAsfType37;
struct NvAsfType39;
struct NvAsfType40;
struct NvAsfType41;

struct NvAsfTypeObj : NvAsfObjHdr, NvAsfTypeData {
    bool Parse36(NvAsfType36 *t) const __asm__("FUN_08119cc0");
    bool Parse37(NvAsfType37 *t) const __asm__("FUN_08119d40");
    bool Parse39(NvAsfType39 *t) const __asm__("FUN_08119fe0");
    bool Parse40(NvAsfType40 *t) const __asm__("FUN_0811a0a0");
    bool Parse41(NvAsfType41 *t) const __asm__("FUN_0811a1e0");
};

bool NvAsfTypeObj::Parse36(NvAsfType36 *t) const
{
    if (type != AsfGuid(36))
        return false;
    const unsigned char *p = data2;
    NvRead(p, t->a);
    NvRead(p, t->b, 1);
    NvRead(p, t->c, 1);
    NvRead(p, t->d, 1);
    t->rest = p;
    return true;
}

struct NvAsfType37 {
    unsigned x0;
    unsigned x4;
    unsigned char x8;
    unsigned short x10;
    const unsigned char *x12;
    unsigned x16;
    unsigned x20;
    unsigned x24;
    unsigned short x28;
    unsigned short x30;
    unsigned x32;
    unsigned x36;
    unsigned x40;
    unsigned x44;
    unsigned x48;
    unsigned x52;
    const unsigned char *rest;
};

bool NvAsfTypeObj::Parse37(NvAsfType37 *t) const
{
    if (type != AsfGuid(37))
        return false;
    const unsigned char *p = data;
    NvRead(p, t->x0);
    NvRead(p, t->x4);
    NvRead(p, t->x8);
    NvRead(p, t->x10);
    t->x12 = p;
    NvRead(p, t->x16);
    NvRead(p, t->x20);
    NvRead(p, t->x24);
    NvRead(p, t->x28);
    NvRead(p, t->x30);
    NvRead(p, t->x32);
    NvRead(p, t->x36);
    NvRead(p, t->x40);
    NvRead(p, t->x44);
    NvRead(p, t->x48);
    NvRead(p, t->x52);
    t->rest = p;
    return true;
}

struct NvAsfType39 {
    unsigned x0;
    unsigned x4;
    unsigned x8;
};

bool NvAsfTypeObj::Parse39(NvAsfType39 *t) const
{
    if (type != AsfGuid(39))
        return false;
    const unsigned char *p = data;
    NvRead(p, t->x0);
    NvRead(p, t->x4);
    NvRead(p, t->x8);
    return true;
}

struct NvAsfType40 {
    unsigned x0;
    unsigned x4;
    unsigned short x8;
    unsigned short x10;
    unsigned short x12;
    unsigned short x14;
    const unsigned char *rest;
};

bool NvAsfTypeObj::Parse40(NvAsfType40 *t) const
{
    if (type != AsfGuid(40))
        return false;
    const unsigned char *p = data;
    NvRead(p, t->x0);
    NvRead(p, t->x4);
    NvRead(p, t->x8);
    NvRead(p, t->x10);
    NvRead(p, t->x12);
    NvRead(p, t->x14);
    t->rest = p;
    return true;
}

struct NvAsfType41 {
    NvGuid g0;
    NvGuid g16;
    unsigned x32;
    unsigned x36;
    unsigned x40;
    NvGuid g44;
    unsigned x60;
    const unsigned char *rest;
};

bool NvAsfTypeObj::Parse41(NvAsfType41 *t) const
{
    if (type != asf_guid41 && type != asf_guid42)
        return false;
    const unsigned char *p = data;
    NvReadGuid(p, t->g0);
    NvReadGuid(p, t->g16);
    NvRead(p, t->x32);
    NvRead(p, t->x36);
    NvRead(p, t->x40);
    NvReadGuid(p, t->g44);
    NvRead(p, t->x60);
    t->rest = p;
    return true;
}

struct NvAsfObjHdr2 {
    char pad0[44];
    NvGuid type;
    char pad60[4];
};

struct NvAsfTypeData2 {
    const unsigned char *data;
};

struct NvAsfType44 {
    unsigned short x0;
    unsigned short x2;
    unsigned short x4;
    unsigned short x6;
};

struct NvAsfTypeObj2 : NvAsfObjHdr2, NvAsfTypeData2 {
    bool Parse44(NvAsfType44 *t) const __asm__("FUN_0811a320");
};

bool NvAsfTypeObj2::Parse44(NvAsfType44 *t) const
{
    if (type != AsfGuid(44))
        return false;
    const unsigned char *p = data;
    NvRead(p, t->x0);
    NvRead(p, t->x2);
    NvRead(p, t->x4);
    NvRead(p, t->x6);
    return true;
}

struct NvAsfObj47 {
    char pad0[36];
    NvGuid guid;
    unsigned short x52;
    unsigned x56;
    const unsigned char *rest;
};

struct CNvAsfParser {
    char pad0[36];
    const unsigned char *cur;

    int Need(unsigned n, int f) __asm__("FUN_0811fae0");
    int ReadGuid(NvGuid *g) __asm__("FUN_081202c0");
    template <class T> int Read(T &v)
    {
        int r = Need(sizeof(T), 0);
        if (NV_FAILED(r) || r == 1)
            return r;
        NvRead(cur, v);
        return 0;
    }
    int Object47(NvAsfObj47 *o) __asm__("FUN_0811a400");
};

int CNvAsfParser::Object47(NvAsfObj47 *o)
{
    int r = ReadGuid(&o->guid);
    if (NV_FAILED(r) || r == 1)
        return r;
    if (o->guid != AsfGuid(47)) {
        r = 0x80000018;
        goto out;
    }
    r = Read(o->x52);
    if (NV_FAILED(r) || r == 1)
        goto out;
    r = Read(o->x56);
    if (NV_FAILED(r) || r == 1)
        goto out;
    o->rest = cur;
    r = 0;
out:
    return r;
}

__asm__(".set nv_asf_guid41, d_082b1ea3 + 0x291\n.set nv_asf_guid42, d_082b1ea3 + 0x2a1\n");
