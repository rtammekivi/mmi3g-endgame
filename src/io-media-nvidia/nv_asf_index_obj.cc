/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN12CNvAsfParser5IndexILi0EEEiP13NvAsfIndexObj=FUN_0811ebe0,_ZN12CNvAsfParser5IndexILi1EEEiP13NvAsfIndexObj=FUN_0811f0a0,_ZN12CNvAsfParser5IndexILi2EEEiP13NvAsfIndexObj=FUN_0811f560 */
/* asmtree-syms: __ashldi3=0x08295020 */
static inline bool NV_FAILED(int r) { return r < 0; }

struct NvGuid {
    unsigned char b[16];
};

template <class T> static inline void NvRead(unsigned n, const unsigned char *&p, T &v)
{
    v = 0;
    for (unsigned i = 0, s = 0; i < n; i++, s += 8)
        v |= (T)*p++ << s;
}

struct NvAsfIndexEntry {
    unsigned packet;
    unsigned short count;
};

struct NvAsfSimpleIndex {
    char pad0[36];
    NvGuid file_id;
    unsigned long long interval;
    unsigned max_count;
    unsigned count;
    NvAsfIndexEntry *entries;
};

struct NvAsfIndexSpec {
    unsigned short stream;
    unsigned short type;
};

struct NvAsfIndexBlock {
    unsigned count;
    unsigned long long *pos;
    unsigned **entries;
};

struct NvAsfIndexObj {
    char pad0[36];
    unsigned interval;
    unsigned short spec_count;
    unsigned block_count;
    NvAsfIndexSpec *specs;
    NvAsfIndexBlock *blocks;
};

struct CNvAsfParser {
    char pad0[36];
    const unsigned char *cur;
    void *alloc;

    int Need(unsigned n, int f) __asm__("FUN_0811fae0");
    int Alloc(unsigned n) __asm__("FUN_0811fa80");
    int ReadGuid(NvGuid *g) __asm__("FUN_081202c0");
    int ReadDWords(unsigned n, unsigned **p) __asm__("FUN_0811ff40");
    int ReadQWords(unsigned n, unsigned long long **p) __asm__("FUN_08120020");
    template <class T> int Read(T &v)
    {
        int r = Need(sizeof(T), 0);
        if (NV_FAILED(r) || r == 1)
            return r;
        NvRead(sizeof(T), cur, v);
        return 0;
    }
    template <int N> int Index(NvAsfIndexObj *o);
    int SimpleIndex(NvAsfSimpleIndex *o) __asm__("FUN_0811e9c0");
};

int CNvAsfParser::SimpleIndex(NvAsfSimpleIndex *o)
{
    int r = ReadGuid(&o->file_id);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->interval);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->max_count);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->count);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Alloc(o->count * sizeof(NvAsfIndexEntry));
    if (NV_FAILED(r) || r == 1)
        return r;
    o->entries = (NvAsfIndexEntry *)alloc;
    for (unsigned i = 0; i < o->count; i++) {
        r = Read(o->entries[i].packet);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = Read(o->entries[i].count);
        if (NV_FAILED(r) || r == 1)
            return r;
    }
    return 0;
}

template <int N> int CNvAsfParser::Index(NvAsfIndexObj *o)
{
    int r = Read(o->interval);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->spec_count);
    if (NV_FAILED(r) || r == 1)
        return r;
    r = Read(o->block_count);
    if (NV_FAILED(r) || r == 1)
        return r;
    const unsigned char *saved = cur;
    for (unsigned i = 0; i < o->spec_count; i++) {
        NvAsfIndexSpec sp;
        r = Read(sp.stream);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = Read(sp.type);
        if (NV_FAILED(r) || r == 1)
            return r;
    }
    unsigned total = 0;
    for (unsigned j = 0; j < o->block_count; j++) {
        NvAsfIndexBlock b;
        r = Read(b.count);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = ReadQWords(o->spec_count, &b.pos);
        if (NV_FAILED(r) || r == 1)
            return r;
        total += b.count;
        for (unsigned k = 0; k < b.count; k++) {
            unsigned *e;
            r = ReadDWords(o->spec_count, &e);
            if (NV_FAILED(r) || r == 1)
                return r;
        }
    }
    cur = saved;
    unsigned spec_sz = o->spec_count * sizeof(NvAsfIndexSpec);
    unsigned blk_sz = o->block_count * sizeof(NvAsfIndexBlock);
    r = Alloc(spec_sz + blk_sz + total * sizeof(unsigned *));
    if (NV_FAILED(r) || r == 1)
        return r;
    o->specs = (NvAsfIndexSpec *)alloc;
    o->blocks = (NvAsfIndexBlock *)((char *)alloc + spec_sz);
    unsigned **ent = (unsigned **)((char *)o->blocks + blk_sz);
    for (unsigned i = 0; i < o->spec_count; i++) {
        r = Read(o->specs[i].stream);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = Read(o->specs[i].type);
        if (NV_FAILED(r) || r == 1)
            return r;
    }
    for (unsigned j = 0; j < o->block_count; j++) {
        r = Read(o->blocks[j].count);
        if (NV_FAILED(r) || r == 1)
            return r;
        r = ReadQWords(o->spec_count, &o->blocks[j].pos);
        if (NV_FAILED(r) || r == 1)
            return r;
        o->blocks[j].entries = ent;
        for (unsigned k = 0; k < o->blocks[j].count; k++) {
            r = ReadDWords(o->spec_count, &o->blocks[j].entries[k]);
            if (NV_FAILED(r) || r == 1)
                return r;
        }
        ent += o->blocks[j].count;
    }
    return 0;
}

template int CNvAsfParser::Index<0>(NvAsfIndexObj *o);
template int CNvAsfParser::Index<1>(NvAsfIndexObj *o);
template int CNvAsfParser::Index<2>(NvAsfIndexObj *o);
