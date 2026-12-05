/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZnajRKSt9nothrow_t=0x08045e1c _ZSt7nothrow=0x083806d0 _ZdaPv=0x08045984 __udivdi3_i4=0x08045bac memcpy=0x0804524c */
namespace std {
struct nothrow_t {
};
extern const nothrow_t nothrow;
}
void *operator new[](unsigned int n, const std::nothrow_t &) throw();
void operator delete[](void *p) throw();
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

struct NvAsfIdxEnt {
    unsigned packet;
    int x4;
};

struct NvAsfIdxHdr {
    char pad0[36];
    unsigned ms;
    unsigned short nstreams;
    char pad42[2];
    int has_index;
    void *streams;
    unsigned long long interval;
    char pad60[4];
    unsigned count;
    NvAsfIdxEnt *e;
};

struct NvAsfStrm {
    unsigned short id;
    short x2;
};

struct NvAsfSeg {
    unsigned n;
    unsigned char *base;
    unsigned char **offs;
};

struct NvAsfIdxData {
    char pad0[36];
    unsigned ms;
    unsigned short nstreams;
    char pad42[2];
    unsigned nsegs;
    NvAsfStrm *streams;
    NvAsfSeg *segs;
};

struct NvAsfIndex {
    unsigned long long interval;
    unsigned count;
    unsigned *entries;
    int set(const NvAsfIdxHdr *h) __asm__("FUN_081016c0");
    int build(const NvAsfIdxData *d, unsigned id, unsigned size) __asm__("FUN_08101780");
    int lookup(int x, unsigned long long t, unsigned *out) __asm__("FUN_08101960");
};

struct NvAsfSrc;
struct NvAsfSrcVt {
    void *v[17];
    int (*f17)(NvAsfSrc *s, int a, int b, int c);
};

struct NvAsfSrc {
    NvAsfSrcVt *vt;
    char pad4[0x33c];
    unsigned vid;
    unsigned aid;
    int vwait;
    int await;
    unsigned size;
    char pad354[0x224];
    NvAsfIndex index;
    int indexed;
};


int nv_asf_src_build_index(NvAsfSrc *s, const NvAsfIdxData *d) __asm__("FUN_08101640");
int nv_asf_src_build_index(NvAsfSrc *s, const NvAsfIdxData *d)
{
    if (!d->nsegs)
        return 0;
    if (s->indexed)
        return 0;
    unsigned id;
    if (s->vid)
        id = s->vid;
    else if (s->aid)
        id = s->aid;
    else
        return 0;
    int r = s->index.build(d, id, s->size);
    if (r < 0)
        return r;
    if (r)
        return 0;
    s->indexed = 1;
    return 0;
}
