/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -lsda=_ZN6FsFile7AdvanceEv=d_0837ccb8 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_allocate_exception=0x08045c00 __cxa_throw=0x080458e8 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZTIi, d_082a9f28\n\t.set _ZTV5FsVal, 0x082b8364\n\t.set _ZTV6FsFile, 0x082b82b0");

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

struct FsSrc {
    virtual void m0();
    virtual void m1();
    virtual int Read(int h, long long pos, unsigned size, unsigned char *buf, unsigned long *got);
};

struct FsFile : FsVal {
    FsSrc *src;
    int x20;
    unsigned size;
    unsigned char *cur;
    unsigned char *data;
    unsigned char *end;
    int full;
    long long len;
    long long last;
    long long pos;
    FsFile(int o, FsSrc *src, unsigned size) throw(int);
    virtual ~FsFile();
    virtual void Advance() throw(int);
};

void FsFile::Advance() throw(int)
{
    cur += 4;
    if (cur >= end) {
        int h = x20;
        unsigned long got = 0;
        int r = src->Read(h, pos, size, data, &got);
        if (r != 0)
            throw r;
        last = pos;
        pos += got;
        end = data + got;
        cur = data;
    }
}
