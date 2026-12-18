/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZdlPv=0x0806a364 _ZTV9V0804e9b0=0x080737d8 _ZN9V0804ea10D2Ev=0x0806d318 _ZN9V0804e9f0D2Ev=0x0806d2b4 _ZN9V0804e9b0D2Ev=0x0806cfbc _ZN9V0804e9b0D0Ev=0x0806cffc */

struct V0804ea10 {
    virtual ~V0804ea10();
    virtual int p2(int ms) = 0;
    virtual void p3() = 0;
    virtual void p4();
    virtual int p5(void *buf, int n) = 0;
};

struct V0804e9f0 {
    virtual ~V0804e9f0();
    virtual void q2() = 0;
    virtual int q3(int ms) = 0;
    virtual void q4();
    virtual int q5(const void *buf, int n) = 0;
};

struct V0804e9b0 : V0804ea10, V0804e9f0 {
    V0804e9b0();
    virtual ~V0804e9b0();
};

V0804e9b0::~V0804e9b0()
{
}
