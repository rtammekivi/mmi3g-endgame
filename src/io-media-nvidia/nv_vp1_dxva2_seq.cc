/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
class hd_acc {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void set_a(char *p, int x);
    virtual void v4();
    virtual void v5();
    virtual void set_b(char *p, char *q, int x);
};

class hd_dxva2 {
public:
    virtual int v0();
    int f4, f8, f12, f16, f20, f24, f28;
    short h32, h34, h36;
    int f40, f44, f48, f52, f56, f60;
    int f64, f68, f72, f76, f80, f84, f88, f92, f96, f100, f104;
    int f108, f112;
    char *f116;
    int f120, f124;
    hd_acc *f128;
    int seq(int x) __asm__("FUN_0824f320");
};

int hd_dxva2::seq(int x)
{
    char *p = f116;
    f128->set_a(p, x);
    char *q = f116 + 0x220;
    f128->set_b(q, q + 64, x);
    short *h = &h32;
    h[0] = -1;
    h[1] = 15;
    h[2] = 15;
    return 0x180;
}
