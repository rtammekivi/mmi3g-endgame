/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -lsda=FUN_08181b60=d_0837cb8c,FUN_08181c40=d_0837cba0,FUN_08181d60=d_0837cbb4 */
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

void fs_bits_skip_bytes(FsBits *b, int n) throw(int) __asm__("FUN_08181b60");
void fs_bits_skip_bytes(FsBits *b, int n) throw(int)
{
    b->SkipBits(n << 3);
}

void fs_bits_skip(FsBits *b, unsigned n) throw(int) __asm__("FUN_08181c40");
void fs_bits_skip(FsBits *b, unsigned n) throw(int)
{
    if (n > b->avail) {
        n -= b->avail;
        b->avail = 0;
        while (n > 32) {
            n -= 32;
            fs_bits_refill(b);
            b->avail = 0;
        }
        fs_bits_refill(b);
    }
    b->avail -= n;
}

void fs_bits_refill(FsBits *b) throw(int)
{
    b->Load();
    b->Put(b->Next(), b->avail + 32);
}
