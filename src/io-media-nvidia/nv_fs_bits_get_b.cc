/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -lsda=FUN_08181a20=d_0837cb78 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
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

unsigned fs_bits_get_b(FsBits *b, unsigned n) throw(int) __asm__("FUN_08181a20");
unsigned fs_bits_get_b(FsBits *b, unsigned n) throw(int)
{
    unsigned v = 0;
    if (b->avail < n) {
        if (b->avail != 0)
            v = b->cache >> (32 - b->avail);
        fs_bits_refill(b);
        register unsigned a __asm__ ("r2") = b->avail;
        v |= b->cache >> (32 - a);
    } else {
        v = b->cache >> (32 - b->avail);
    }
    if (n < 32)
        v &= (1 << n) - 1;
    b->avail -= n;
    return v;
}
