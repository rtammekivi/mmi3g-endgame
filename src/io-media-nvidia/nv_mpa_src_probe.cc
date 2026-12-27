/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZnajRKSt9nothrow_t=0x08045e1c _ZSt7nothrow=0x083806d0 _ZdaPv=0x08045984 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZTIi, d_082a9f28");

namespace std {
    struct nothrow_t {
    };
    extern const nothrow_t nothrow;
}
void *operator new[](unsigned n, const std::nothrow_t &) throw();

static inline bool NV_FAILED(int r) { return r < 0; }

struct NvMpaFmt {
    int x8;
    int xc;
    unsigned x10;
    int x14;
    int x18;
    unsigned len;
    int pad20;
};

struct NvMpaHdr {
    int x0;
    unsigned w;
    NvMpaFmt f;
};

struct NvMpaIo {
    char pad0[0x10];
    unsigned long long data;
    unsigned long long start;
};

struct NvA0 {
};

struct NvRd {
    int d[4];
};

struct NvMpaSrc : virtual NvA0 {
    virtual void v0();
    char pad4[0x84];
    NvRd rd;
    char pad98[0x10];
    char ev[0x14];
    NvMpaIo io;
    char pade4[0x98];
    NvMpaHdr hdr;
    NvMpaHdr cur;
    int pad1bc;
    char vbri[0x20];
    int has_vbri;
    char xing[0x78];
    int has_xing;
};

struct NvMpaBuf {
    unsigned char *p;
    NvMpaBuf(unsigned char *q) : p(q) {}
    ~NvMpaBuf()
        {
        if (p)
            delete[] p;
        p = 0;
    }
};

int nv_ev_read_at(void *e, unsigned long long pos, unsigned char *buf, unsigned long long n, unsigned long long *got) __asm__("FUN_0819cd00");
int nv_ev_seek(void *e, unsigned long long pos) __asm__("FUN_0819bca0");
int nv_ev_tell(void *e, unsigned long long *pos) __asm__("FUN_0819be40");
int nv_mpa_sync(NvMpaSrc *s, int n, NvMpaHdr *h) __asm__("FUN_080f0d40");
int nv_mpa_hdr_same(NvMpaHdr *a, NvMpaHdr *b) __asm__("FUN_080f1560");
int nv_mpa_vbri(void *v, NvMpaHdr *h, unsigned char *buf) __asm__("FUN_080f15e0");
int nv_mpa_xing(void *x, NvMpaHdr *h, unsigned char *buf) __asm__("FUN_080f1bc0");

int fs_rd_ordered(NvRd *s, int a) throw(int) __asm__("FUN_081817c0");
void fs_bits_skip(NvRd *b, unsigned n) throw(int) __asm__("FUN_08181c40");

unsigned nv_mpa_id3_len(NvMpaSrc *s) throw(int) __asm__("FUN_080f0320");
unsigned nv_mpa_id3_len(NvMpaSrc *s) throw(int)
{
    unsigned n;
    NvRd *rd = &s->rd;
    fs_bits_skip(rd, 1);
    n = fs_rd_ordered(rd, 7) << 21;
    fs_bits_skip(rd, 1);
    n |= fs_rd_ordered(rd, 7) << 14;
    fs_bits_skip(rd, 1);
    n |= fs_rd_ordered(rd, 7) << 7;
    fs_bits_skip(rd, 1);
    n |= fs_rd_ordered(rd, 7);
    return n;
}

static inline int probe_xing(NvMpaSrc *const s, NvMpaBuf &b)
{
    if (s->has_vbri)
        return 0;
    return nv_mpa_xing(s->xing, &s->hdr, b.p);
}

int nv_mpa_src_probe(NvMpaSrc *s) __asm__("FUN_080f0460");
int nv_mpa_src_probe(NvMpaSrc *const s)
{
    NvMpaHdr h;
    int r = nv_ev_seek(s->ev, s->io.data);
    if (NV_FAILED(r))
        return r;
    unsigned long long pos = s->io.data;
    unsigned long long len = 0x8000;
    unsigned long long end = s->io.data + len;
    while (pos < end) {
        r = nv_mpa_sync(s, end - pos, &s->hdr);
        if (NV_FAILED(r))
            return r;
        r = nv_ev_tell(s->ev, &pos);
        if (NV_FAILED(r))
            return r;
        r = nv_ev_seek(s->ev, pos + s->hdr.f.len - 4);
        if (NV_FAILED(r))
            return r;
        r = nv_mpa_sync(s, 4, &h);
        if (!(r != (int)0x80000018 && nv_mpa_hdr_same(&h, &s->hdr))) {
            r = nv_ev_seek(s->ev, pos);
            if (NV_FAILED(r))
                return r;
        }
        else {
            if (NV_FAILED(r))
                return r;
            s->io.start = pos - 4;
            break;
        }
    }
    if (pos >= end)
        return 0x80000018;
    NvMpaBuf buf(new (std::nothrow) unsigned char[s->hdr.f.len]);
    if (!buf.p)
        return 0x80000010;
    unsigned long long got;
    r = nv_ev_read_at(s->ev, s->io.start, buf.p, s->hdr.f.len, &got);
    if (NV_FAILED(r))
        return r;
    s->has_vbri = nv_mpa_vbri(s->vbri, &s->hdr, buf.p);
    s->has_xing = probe_xing(s, buf);
    return 0;
}
