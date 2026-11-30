/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -lsda=FUN_08181100=d_0837cac4,FUN_08181200=d_0837cad8,FUN_08181300=d_0837caec,FUN_08181440=d_0837cb00,FUN_08181520=d_0837cb14,FUN_08181600=d_0837cb28,FUN_081816e0=d_0837cb3c,FUN_081817c0=d_0837cb50,FUN_081818e0=d_0837cb64 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_allocate_exception=0x08045c00 __cxa_throw=0x080458e8 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZTIi, d_082a9f28");

struct FsRd {
    virtual int m0();
    virtual int m1();
    virtual int m2();
    virtual int m3();
    virtual int m4();
    virtual int m5();
    virtual int m6();
    virtual char Byte();
    virtual int m8();
    virtual unsigned Bits(int n);
    virtual int Get1(int a);
    virtual int Get0(int a);
    virtual void Skip(int n);
    int x4;
    int x8;
    int order;
};

void fs_rd_bytes(FsRd *s, char *buf, int n) throw(int) __asm__("FUN_08181100");
void fs_rd_bytes(FsRd *s, char *buf, int n) throw(int)
{
    while (n-- != 0)
        *buf++ = s->Byte();
}

void fs_rd_bytes2(FsRd *s, char *buf, int n) throw(int) __asm__("FUN_08181200");
void fs_rd_bytes2(FsRd *s, char *buf, int n) throw(int)
{
    while (n-- != 0)
        *(unsigned char *)buf++ = s->Byte();
}

void fs_rd_match(FsRd *s, const char *str, int n) throw(int) __asm__("FUN_08181300");
void fs_rd_match(FsRd *s, const char *str, int n) throw(int)
{
    while (*str) {
        n--;
        if (*str++ != s->Byte())
            throw (int)0x80000043;
    }
    s->Skip(n);
}

unsigned fs_rd_u32(FsRd *s) throw(int) __asm__("FUN_08181440");
unsigned fs_rd_u32(FsRd *s) throw(int)
{
    return s->Bits(32);
}

unsigned short fs_rd_u16(FsRd *s) throw(int) __asm__("FUN_08181520");
unsigned short fs_rd_u16(FsRd *s) throw(int)
{
    return s->Bits(16);
}

unsigned char fs_rd_u8(FsRd *s) throw(int) __asm__("FUN_08181600");
unsigned char fs_rd_u8(FsRd *s) throw(int)
{
    return s->Bits(8);
}

bool fs_rd_bool(FsRd *s) throw(int) __asm__("FUN_081816e0");
bool fs_rd_bool(FsRd *s) throw(int)
{
    return s->Bits(1) != 0;
}

int fs_rd_ordered(FsRd *s, int a) throw(int) __asm__("FUN_081817c0");
int fs_rd_ordered(FsRd *s, int a) throw(int)
{
    switch (s->order) {
    case 0:
        return s->Get0(a);
    case 1:
        return s->Get1(a);
    }
    throw (int)0x8000000b;
}

struct FsBits {
    virtual int m0();
    virtual int m1();
    virtual int m2();
    virtual int m3();
    virtual int m4();
    virtual int m5();
    virtual int m6();
    virtual int m7();
    virtual int m8();
    virtual int m9();
    virtual int m10();
    virtual int m11();
    virtual int m12();
    virtual void SkipBits(unsigned n);
    virtual int m14();
    virtual int m15();
    virtual unsigned Next();
    virtual void Load();
    virtual void Put(unsigned w, unsigned n);
    unsigned avail;
    unsigned cache;
};

void fs_bits_refill(FsBits *b) throw(int) __asm__("FUN_08181d60");

unsigned fs_bits_get(FsBits *b, unsigned n) throw(int) __asm__("FUN_081818e0");
unsigned fs_bits_get(FsBits *b, unsigned n) throw(int)
{
    unsigned v = 0;
    if (b->avail < n) {
        unsigned k = n - b->avail;
        if (k < 32)
            v = b->cache << k;
        fs_bits_refill(b);
        v |= b->cache >> (32 - k);
    } else {
        v = b->cache >> (b->avail - n);
    }
    if (n < 32)
        v &= (1 << n) - 1;
    b->avail -= n;
    return v;
}
