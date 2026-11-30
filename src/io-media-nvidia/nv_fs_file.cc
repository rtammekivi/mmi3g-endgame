/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -lsda=_ZN6FsFileC2EiP5FsSrcj=d_0837cc68,_ZN6FsFileC1EiP5FsSrcj=d_0837cc7c */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_allocate_exception=0x08045c00 __cxa_throw=0x080458e8 __cxa_call_unexpected=0x08045228 _ZnajRKSt9nothrow_t=0x08045e1c _ZSt7nothrow=0x083806d0 */
__asm__(".set _ZTIi, d_082a9f28\n\t.set _ZTV5FsVal, 0x082b8364\n\t.set _ZTV6FsFile, 0x082b82b0");

namespace std {
struct nothrow_t {
};
extern const nothrow_t nothrow;
}
void *operator new[](unsigned n, const std::nothrow_t &) throw();

struct FsVal {
    virtual ~FsVal() {}
    virtual void ReadBytes(char *buf, int n) throw(int);
    virtual void ReadBytes2(char *buf, int n) throw(int);
    virtual void Match(const char *s, int n) throw(int);
    virtual unsigned U32() throw(int);
    virtual unsigned short U16() throw(int);
    virtual unsigned char U8() throw(int);
    virtual bool Bool() throw(int);
    virtual unsigned Bits(unsigned n) throw(int);
    virtual unsigned BitsLsb(unsigned n) throw(int);
    virtual unsigned BitsMsb(unsigned n) throw(int);
    virtual void SkipBytes(int n) throw(int);
    virtual void SkipBits(unsigned n) throw(int);
    virtual unsigned long long Pos() = 0;
    virtual void Seek(long long pos) throw(int) = 0;
    virtual unsigned Word() = 0;
    virtual void Advance() throw(int) = 0;
    virtual void SetVal(unsigned v, int len);
    unsigned avail;
    unsigned cache;
    const int order;
    FsVal(int o) : order(o) {}
};

struct FsSrc;

struct FsFile : FsVal {
    FsSrc *src;
    int x20;
    unsigned size;
    unsigned char *cur;
    unsigned char *data;
    unsigned char *end;
    int full;
    long long len;
    FsFile(int o, FsSrc *src, unsigned size) throw(int);
    virtual ~FsFile();
};

FsFile::FsFile(int o, FsSrc *src, unsigned size) throw(int) : FsVal(o)
{
    this->src = src;
    this->size = size;
    full = 0;
    data = new (std::nothrow) unsigned char[size];
    if (data == 0)
        throw (int)0x80000010;
}

extern "C" void FUN_08182780(void) __attribute__((alias("_ZN6FsFileC2EiP5FsSrcj")));
extern "C" void FUN_081828c0(void) __attribute__((alias("_ZN6FsFileC1EiP5FsSrcj")));
