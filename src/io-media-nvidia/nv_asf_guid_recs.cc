/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvGuid {
    unsigned char b[16];
};

template <class T> static inline void NvRead(unsigned n, const unsigned char *&p, T &v)
{
    v = 0;
    for (unsigned i = 0, s = 0; i < n; i++, s += 8)
        v |= *p++ << s;
}

struct NvAsfGuidSub {
    unsigned short type;
    unsigned short len;
    const unsigned char *data;
};

struct NvAsfGuidRec {
    NvGuid guid;
    unsigned x10;
    unsigned short count;
    NvAsfGuidSub *subs;
    unsigned len;
    const unsigned char *data;
};

struct NvAsfGuidRecs {
    char pad0[36];
    unsigned short count;
    NvAsfGuidRec *recs;
};

struct CNvAsfParser {
    char pad0[36];
    const unsigned char *cur;
    void *alloc;

    int Need(unsigned n, int f) __asm__("FUN_0811fae0");
    int Alloc(unsigned n) __asm__("FUN_0811fa80");
    int ReadGuid(NvGuid *g) __asm__("FUN_081202c0");
    int ReadBytes(unsigned n, const unsigned char **p) __asm__("FUN_0811fd80");
    template <class T> int Read(T &v)
    {
        int r = Need(sizeof(T), 0);
        if (NV_FAILED(r) || r == 1)
            return r;
        NvRead(sizeof(T), cur, v);
        return 0;
    }
    int GuidRecs(NvAsfGuidRecs *o) __asm__("FUN_0811dc40");
};

int CNvAsfParser::GuidRecs(NvAsfGuidRecs *o)
{
    int r = Read(o->count);
    if (NV_FAILED(r) || r == 1)
        return r;
    const unsigned char *saved = cur;
    unsigned total = 0;
    for (unsigned i = 0; i < o->count; i++) {
        NvAsfGuidRec rec;
        r = ReadGuid(&rec.guid);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = Read(rec.x10);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = Read(rec.count);
        if (NV_FAILED(r) || r == 1)
            return r;
        total += rec.count;
        for (unsigned j = 0; j < rec.count; j++) {
            NvAsfGuidSub sub;
            r = Read(sub.type);
            if (NV_FAILED(r) || r == 1)
                return r;
            r = Read(sub.len);
            if (NV_FAILED(r) || r == 1)
                return r;
            r = ReadBytes(sub.len, &sub.data);
            if (NV_FAILED(r) || r == 1)
                return r;
        }
        r = Read(rec.len);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = ReadBytes(rec.len, &rec.data);
        if (NV_FAILED(r) || r == 1)
            return r;
    }
    cur = saved;
    unsigned sz = o->count * sizeof(NvAsfGuidRec);
    r = Alloc(sz + total * sizeof(NvAsfGuidSub));
    if (NV_FAILED(r) || r == 1)
        return r;
    o->recs = (NvAsfGuidRec *)alloc;
    NvAsfGuidSub *sub = (NvAsfGuidSub *)((char *)alloc + sz);
    for (unsigned i = 0; i < o->count; i++) {
        r = ReadGuid(&o->recs[i].guid);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = Read(o->recs[i].x10);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = Read(o->recs[i].count);
        if (NV_FAILED(r) || r == 1)
            return r;
        o->recs[i].subs = sub;
        for (unsigned j = 0; j < o->recs[i].count; j++) {
            r = Read(o->recs[i].subs[j].type);
            if (NV_FAILED(r) || r == 1)
                return r;
            r = Read(o->recs[i].subs[j].len);
            if (NV_FAILED(r) || r == 1)
                return r;
            r = ReadBytes(o->recs[i].subs[j].len, &o->recs[i].subs[j].data);
            if (NV_FAILED(r) || r == 1)
                return r;
        }
        sub += o->recs[i].count;
        r = Read(o->recs[i].len);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = ReadBytes(o->recs[i].len, &o->recs[i].data);
        if (NV_FAILED(r) || r == 1)
            return r;
    }
    return 0;
}
