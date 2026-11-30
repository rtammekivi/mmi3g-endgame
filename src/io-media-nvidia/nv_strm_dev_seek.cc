/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_allocate_exception=0x08045c00 __cxa_throw=0x080458e8 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZTIi, d_082a9f28");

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
    unsigned Avail() __asm__("FUN_08181e60");
};

struct FqSrc {
    virtual int m0();
    virtual int m1();
    virtual int m2();
    virtual int m3();
    virtual int m4();
    virtual int m5(long long off, int whence);
    virtual int SetPos(long long pos);
    virtual int GetPos(long long *pos);
};

struct FqStream : FsVal {
    FqSrc *src;
    long long start;
    FqStream(int o);
    unsigned long long pos() throw(int) __asm__("FUN_08198820");
    void seek(long long pos) throw(int) __asm__("FUN_08198960");
};

unsigned long long FqStream::pos() throw(int)
{
    long long p;
    int r = src->GetPos(&p);
    if (r < 0)
        throw r;
    return p - (Avail() >> 3);
}

void FqStream::seek(long long pos) throw(int)
{
    int r;
    long long p = start + pos;
    unsigned rem = p & 3;
    p -= rem;
    r = src->SetPos(p);
    if (r < 0)
        throw r;
    Advance();
    SetVal(Word(), 32 - rem * 8);
}
