/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -lsda=_ZN7hc_PoolC2Ev=d_0837ef34,_ZN7hc_PoolC1Ev=d_0837ef40,_ZN7hc_PoolD2Ev=d_0837ef54,_ZN7hc_PoolD1Ev=d_0837ef60,_ZN7hc_PoolD0Ev=d_0837ef6c */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 */
__asm__("_ZTV9hc_PoolIf = 0x082bf5c0");
__asm__("_ZTV7hc_Pool = 0x082bf584");
__asm__(".set _ZN4hc_QC1Ej, FUN_0824d700");
__asm__(".set _ZN4hc_QD1Ev, FUN_0824d080");
__asm__(".set _ZN4hc_Q3putERKhi, FUN_0824d1c0");
__asm__(".set _ZN5hc_Q2C1Ej, FUN_0824d280");
__asm__(".set _ZN5hc_Q2D1Ev, FUN_0824d3e0");
__asm__(".set _ZN5hc_Q23putERKhi, FUN_0824d520");

void hc_free(void *p) __asm__("FUN_0816ff20");

struct hc_Q {
    int d[12];
    hc_Q(unsigned n);
    ~hc_Q();
    int put(const unsigned char &v, int timeout);
};

struct hc_Q2 {
    int d[12];
    hc_Q2(unsigned n);
    ~hc_Q2();
    int put(const unsigned char &v, int timeout);
};


struct hc_Buf {
    unsigned size;
    void *base;
    int ref1;
    int ref2;
    hc_Buf() : size(0), base(0), ref1(0), ref2(0) {}
};

struct hc_PoolIf {
    virtual void f0();
    virtual ~hc_PoolIf() {}
};

struct hc_Pool : hc_PoolIf {
    hc_Buf b0[20];
    hc_Buf b1[20];
    hc_Buf b2[10];
    hc_Q q0;
    int last0;
    hc_Q q1;
    int last1;
    hc_Q2 q2;
    int last2;
    hc_Pool();
    virtual void k0();
    virtual ~hc_Pool();
};

hc_Pool::hc_Pool() : q0(20), last0(-1), q1(20), last1(-1), q2(10), last2(-1)
{
    int i;

    for (i = 0; i < 20; i++)
        q0.put(i, -1);
    for (i = 0; i < 20; i++)
        q1.put(i, -1);
    for (i = 0; i < 10; i++)
        q2.put(i, -1);
}

hc_Pool::~hc_Pool()
{
    int i;
    hc_Buf *b;

    for (i = 0, b = b0; i < 20; i++) {
        if (b[i].base)
            hc_free(b[i].base);
        b[i].base = 0;
    }
    for (i = 0, b = b1; i < 20; i++) {
        if (b[i].base)
            hc_free(b[i].base);
        b[i].base = 0;
    }
    for (i = 0, b = b2; i < 10; i++) {
        if (b[i].base)
            hc_free(b[i].base);
        b[i].base = 0;
    }
}

__asm__(".global FUN_0824bbe0\n.set FUN_0824bbe0, _ZN7hc_PoolC2Ev\n"
        ".global FUN_0824be40\n.set FUN_0824be40, _ZN7hc_PoolC1Ev\n"
        ".global FUN_0824c0a0\n.set FUN_0824c0a0, _ZN7hc_PoolD2Ev\n"
        ".global FUN_0824c300\n.set FUN_0824c300, _ZN7hc_PoolD1Ev\n"
        ".global FUN_0824c560\n.set FUN_0824c560, _ZN7hc_PoolD0Ev");
