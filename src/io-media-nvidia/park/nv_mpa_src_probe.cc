/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZnajRKSt9nothrow_t=0x08045e1c _ZSt7nothrow=0x083806d0 _ZdaPv=0x08045984 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
namespace std {
struct nothrow_t {
};
extern const nothrow_t nothrow;
}
void *operator new[](unsigned n, const std::nothrow_t &);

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

struct NvMpaSrc : virtual NvA0 {
    virtual void v0();
    char pada4[0xa4];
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
int nv_mpa_vbri(void *v, NvMpaHdr *h, unsigned char *buf)  throw() __asm__("FUN_080f15e0");
int nv_mpa_xing(void *x, NvMpaHdr *h, unsigned char *buf) __asm__("FUN_080f1bc0");

int nv_mpa_src_probe(NvMpaSrc *s) __asm__("FUN_080f0460");
int nv_mpa_src_probe(NvMpaSrc *s)
{
    int r;
    NvMpaIo *io;
    unsigned long long pos;
    unsigned long long len;
    unsigned long long end;
    NvMpaHdr h;
    io = &s->io;
    r = nv_ev_seek(s->ev, io->data);
    if (NV_FAILED(r))
        return r;
    pos = io->data;
    len = 0x8000;
    end = io->data + len;
    while (pos < end) {
        r = nv_mpa_sync(s, end - pos, &s->hdr);
        __asm__ ("" : "+r" (r));
        if (NV_FAILED(r))
            return r;
        r = nv_ev_tell(s->ev, &pos);
        if (NV_FAILED(r))
            return r;
        r = nv_ev_seek(s->ev, pos + s->hdr.f.len - 4);
        if (NV_FAILED(r))
            return r;
        r = nv_mpa_sync(s, 4, &h);
        if (r != (int)0x80000018 && nv_mpa_hdr_same(&h, &s->hdr)) {
            if (NV_FAILED(r))
                return r;
            io->start = pos - 4;
            break;
        }
        r = nv_ev_seek(s->ev, pos);
        if (NV_FAILED(r))
            return r;
    }
    if (pos >= end)
        return 0x80000018;
    NvMpaBuf buf(new (std::nothrow) unsigned char[s->hdr.f.len]);
    if (!buf.p)
        return 0x80000010;
    unsigned long long got;
    r = nv_ev_read_at(s->ev, io->start, buf.p, s->hdr.f.len, &got);
    if (NV_FAILED(r))
        return r;
    s->has_vbri = nv_mpa_vbri(s->vbri, &s->hdr, buf.p);
    if (__builtin_expect(s->has_vbri, 0))
        s->has_xing = 0;
    else
        s->has_xing = nv_mpa_xing(s->xing, &s->hdr, buf.p);
    return 0;
}
