/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 */
extern "C" void *memset(void *, int, unsigned int);

struct hd_pic {
    int a0, a4, a8, a12, a16, a20, a24, a28, a32, a36, a40, a44, a48, a52, a56, a60, a64, a68;
};

class hd_acc {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void end(hd_pic *p);
};

class hd_dxva2 {
public:
    virtual int v0();
    int f4, f8, f12, f16, f20;
    int f24;
    int f28, f32, f36;
    int f40, f44, f48, f52, f56, f60;
    int f64, f68, f72, f76, f80, f84, f88, f92, f96, f100, f104;
    int f108, f112, f116, f120;
    hd_acc *f124;
    int f128, f132, f136, f140, f144, f148;
    int end_pic() __asm__("FUN_0824e0c0");
};

int hd_dxva2::end_pic()
{
    if (f68 == 0 || f44 == 0)
        return 0;
    hd_pic p;
    memset(&p, 0, sizeof p);
    p.a36 = f44;
    p.a32 = f40;
    { __typeof__(p.a56) *pbv0_ = &(p.a56); *pbv0_ = f52; }
    { register int z __asm__("r1"); __asm__ volatile ("" : "=z" (z)); }
    p.a16 = f64;
    p.a8 = f60;
    p.a68 = f100;
    p.a48 = f48;
    p.a28 = f88;
    p.a60 = f96;
    p.a20 = f84;
    f124->end(&p);
    f68 = 0;
    f92 = 0;
    f56 = 0;
    f104 = 0;
    f52 = 0;
    f64 = 0;
    f88 = 0;
    f100 = 0;
    f140 = 0;
    f136 = 0;
    f132 = 0;
    f148 = 0;
    f144 = 0;
    f44 = 0;
    f40 = 0;
    f24 = -1;
    return 0;
}
