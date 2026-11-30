/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -lsda=_ZN5FsMemC2EiPhjj=d_0837cbc8,_ZN5FsMemC1EiPhjj=d_0837cbdc,_ZN5FsMemC2EiPhS0_S0_=d_0837cbf0,_ZN5FsMemC1EiPhS0_S0_=d_0837cc04,_ZN5FsMem3SetEPhjj=d_0837cc18,_ZN5FsMem3SetEPhS0_S0_=d_0837cc2c,_ZN5FsMem4SeekEx=d_0837cc40,_ZN5FsMem7AdvanceEv=d_0837cc54 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_allocate_exception=0x08045c00 __cxa_throw=0x080458e8 __cxa_call_unexpected=0x08045228 _ZTV5FsVal=0x082b8364 _ZTV5FsMem=0x082b8308 */
__asm__(".set _ZTIi, d_082a9f28\n\t.set _ZTV5FsVal, 0x082b8364\n\t.set _ZTV5FsMem, 0x082b8308");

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
    int order;
    FsVal(int o) { order = o; }
};

struct FsMem : FsVal {
    unsigned char *cur;
    unsigned char *base;
    unsigned char *end;
    unsigned start;
    FsMem(int o, unsigned char *buf, unsigned start, unsigned size) throw(int);
    FsMem(int o, unsigned char *cur, unsigned char *begin, unsigned char *end) throw(int);
    virtual ~FsMem();
    virtual unsigned long long Pos();
    virtual void Seek(long long pos) throw(int);
    virtual unsigned Word();
    virtual void Advance() throw(int);
    virtual void Set(unsigned char *buf, unsigned start, unsigned size) throw(int);
    virtual void Set(unsigned char *cur, unsigned char *begin, unsigned char *end) throw(int);
};

FsMem::FsMem(int o, unsigned char *buf, unsigned start, unsigned size) throw(int) : FsVal(o)
{
    FsMem::Set(buf, start, size);
}

FsMem::FsMem(int o, unsigned char *cur, unsigned char *begin, unsigned char *end) throw(int) : FsVal(o)
{
    FsMem::Set(cur, begin, end);
}

void FsMem::Set(unsigned char *buf, unsigned start, unsigned size) throw(int)
{
    if (start >= size)
        throw (int)0x80000043;
    base = buf;
    end = buf + size;
    this->start = start;
    Seek(0);
}

void FsMem::Set(unsigned char *cur, unsigned char *begin, unsigned char *end) throw(int)
{
    if (end <= begin)
        throw (int)0x80000043;
    if (__builtin_expect(begin > cur || cur >= end, 0))
        throw (int)0x80000043;
    base = begin;
    this->end = end;
    start = cur - begin;
    Seek(0);
}

unsigned long long FsMem::Pos()
{
    return (unsigned)(cur - base - start - (avail >> 3));
}

void FsMem::Seek(long long pos) throw(int)
{
    if (base + start + pos >= end)
        throw (int)0x80000043;
    unsigned long long p = start + pos;
    cur = base + (p >> 2) * 4;
    SetVal(Word(), 32 - (p & 3) * 8);
}

unsigned FsMem::Word()
{
    unsigned char *p = cur;
    return p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3];
}

void FsMem::Advance() throw(int)
{
    cur += 4;
    if (cur >= end)
        throw (int)0x80000043;
}

extern "C" void FUN_08181f00(void) __attribute__((alias("_ZN5FsMemC2EiPhjj")));
extern "C" void FUN_08181fe0(void) __attribute__((alias("_ZN5FsMemC1EiPhjj")));
extern "C" void FUN_081820c0(void) __attribute__((alias("_ZN5FsMemC2EiPhS0_S0_")));
extern "C" void FUN_081821a0(void) __attribute__((alias("_ZN5FsMemC1EiPhS0_S0_")));
extern "C" void FUN_08182280(void) __attribute__((alias("_ZN5FsMem3SetEPhjj")));
extern "C" void FUN_081823a0(void) __attribute__((alias("_ZN5FsMem3SetEPhS0_S0_")));
extern "C" void FUN_081824c0(void) __attribute__((alias("_ZN5FsMem3PosEv")));
extern "C" void FUN_081824e0(void) __attribute__((alias("_ZN5FsMem4SeekEx")));
extern "C" void FUN_08182640(void) __attribute__((alias("_ZN5FsMem4WordEv")));
extern "C" void FUN_08182680(void) __attribute__((alias("_ZN5FsMem7AdvanceEv")));
