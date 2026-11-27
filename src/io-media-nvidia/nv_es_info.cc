/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc _ZdaPv=0x08045984 memcpy=0x0804524c memset=0x08045954 __movstr_i4_even=0x0804506c */
extern "C" void *memcpy(void *d, const void *s, unsigned n);
extern "C" void *memset(void *d, int c, unsigned n);

struct NvEsInfo {
    char pad0[44];
    unsigned size;
    char *buf;
    char pad34[36];
    NvEsInfo() { memset(this, 0, sizeof(*this)); }
    ~NvEsInfo();
    NvEsInfo &operator=(const NvEsInfo &o);
};

NvEsInfo &NvEsInfo::operator=(const NvEsInfo &o)
{
    __builtin_memcpy(this, &o, sizeof(*this));
    if (size) {
        buf = new char[size];
        memcpy(buf, o.buf, size);
    }
    return *this;
}

NvEsInfo::~NvEsInfo()
{
    if (buf)
        delete[] buf;
}

__asm__(".global FUN_08120aa0\n.set FUN_08120aa0, _ZN8NvEsInfoaSERKS_\n"
        ".global FUN_08120b60\n.set FUN_08120b60, _ZN8NvEsInfoD1Ev");

struct NvEsPkt {
    long long x0;
    long long x8;
    long long x10;
    long long x18;
    long long x20;
    NvEsPkt();
};

NvEsPkt::NvEsPkt()
{
    x0 = 0;
    x8 = 0;
    x10 = 0;
    x18 = 0;
    x20 = 0;
}

__asm__(".global FUN_08120bc0\n.set FUN_08120bc0, _ZN7NvEsPktC1Ev");

struct NvEsDmx {
    NvEsInfo info;
    char *name;
    int arg;
    void *obj60;
    void *obj64;
    char single;
    int x6c;
    int need_hdr;
    int need_audio;
    int seeked;
    int x7c;
    int x80;
    int mode;
    unsigned char *hdr;
    unsigned hdr_len;
    char streams[0x60];
    NvEsDmx();
    void Reset() throw() __asm__("FUN_08121260");
};

NvEsDmx::NvEsDmx()
{
    name = 0;
    arg = 0;
    obj60 = 0;
    obj64 = 0;
    single = 0;
    x6c = 1;
    need_hdr = 1;
    need_audio = 1;
    seeked = 1;
    x7c = 0;
    x80 = 0;
    mode = 0;
    hdr = 0;
    hdr_len = 0;
    Reset();
}

__asm__(".global FUN_08120c40\n.set FUN_08120c40, _ZN7NvEsDmxC1Ev");
