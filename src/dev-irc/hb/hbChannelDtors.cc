/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZdlPv=0x0806a364 _ZTV9V0804e9b0=0x080737d8 _ZN9V0804ea10D2Ev=0x0806d318 _ZN9V0804e9f0D2Ev=0x0806d2b4 _ZN9V0804e9b0D2Ev=0x0806cf7c _ZN9V0804e9b0D1Ev=0x0806cfbc _ZN9V0804e9b0D0Ev=0x0806cffc _ZThn4_N9V0804e9b0D1Ev=0x0806cfb0 _ZThn4_N9V0804e9b0D0Ev=0x0806cff0 _ZN9R08046f585resetEv=0x080699ac _ZN9R08046f58D1Ev=0x08069960 _ZTV9V0804e93c=0x08072be8 _ZN9V0804e93cD2Ev=0x080699d4 _ZN9V0804e93cD1Ev=0x08069a30 _ZN9V0804e93cD0Ev=0x08069a8c _ZThn4_N9V0804e93cD1Ev=0x08069a24 _ZThn4_N9V0804e93cD0Ev=0x08069a80 _ZN9V0804e93c2q2Ev=0x08069bcc _ZThn4_N9V0804e93c2q2Ev=0x08069bc0 _ZN9V0804e93c2q3Ei=0x08069be8 _ZThn4_N9V0804e93c2q3Ei=0x08069bdc _ZTV9V0804eb6c=0x0807378c _ZN9V0804eb6cD1Ev=0x0806cd2c _ZN9V0804eb6cD0Ev=0x0806cdc0 _ZThn4_N9V0804eb6cD1Ev=0x0806cd20 _ZThn4_N9V0804eb6cD0Ev=0x0806cdb4 */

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

struct R08046f58 {
    void *p;
    ~R08046f58();
    void reset();
};

struct V0804e93c : V0804e9b0 {
    R08046f58 m8;
    int m12;
    int m16;
    int m20;
    virtual ~V0804e93c();
    virtual int p2(int ms);
    virtual void p3();
    virtual int p5(void *buf, int n);
    virtual void q2();
    virtual int q3(int ms);
    virtual int q5(const void *buf, int n);
};

V0804e93c::~V0804e93c()
{
    m8.reset();
    m12 = 0;
    m16 = 0;
    m20 = 0;
}

void V0804e93c::q2()
{
}

int V0804e93c::q3(int)
{
    return 1;
}

struct V0804eb6c : V0804e93c {
    V0804eb6c();
    virtual ~V0804eb6c();
};

V0804eb6c::~V0804eb6c()
{
}
