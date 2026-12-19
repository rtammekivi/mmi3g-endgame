/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9B08dd75e4D2Ev=0x08debab8 _ZN9C08dd75e4D2Ev=0x080857fc _ZN11M08dd75e4_0D1Ev=0x08deb664 _ZN11M08dd75e4_1D1Ev=0x08deb74a _ZN11M08dd75e4_2D1Ev=0x08094ab4 _ZN11M08dd75e4_3D1Ev=0x080624a4 _ZN9X08dd75e4D1Ev=0x08dd75e4 _ZTV9X08dd75e4=0x09852fbc _ZN9B092626c0D2Ev=0x0933e560 _ZN11M092626c0_0D1Ev=0x09267588 _ZN11M092626c0_1D1Ev=0x09267800 _ZN11M092626c0_2D1Ev=0x0926387c _ZN11M092626c0_3D1Ev=0x080847ec _ZN9X092626c0D0Ev=0x092626c0 _ZTV9X092626c0=0x099f90f0 _ZdlPv=0x0807e414 */
struct B08dd75e4 { virtual ~B08dd75e4(); char b[208]; };
struct C08dd75e4 { virtual void c(); ~C08dd75e4(); char c_[32]; };
struct M08dd75e4_0 { ~M08dd75e4_0(); char x[20]; };
struct M08dd75e4_1 { ~M08dd75e4_1(); char x[16]; };
struct M08dd75e4_2 { ~M08dd75e4_2(); char x[16]; };
struct M08dd75e4_3 { ~M08dd75e4_3(); char x[4]; };
struct X08dd75e4 : B08dd75e4, C08dd75e4 {
    virtual void key();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    M08dd75e4_0 m0;
    M08dd75e4_1 m1;
    M08dd75e4_2 m2;
    M08dd75e4_2 m3;
    M08dd75e4_2 m4;
    char pad4[8];
    M08dd75e4_2 m5;
    char pad5[8];
    M08dd75e4_3 m6;
    ~X08dd75e4();
};
X08dd75e4::~X08dd75e4() {}

struct P092626c0 { virtual ~P092626c0(); char p[0]; };
struct Q092626c0 { virtual void q(); };
struct B092626c0 : P092626c0, Q092626c0 { ~B092626c0(); char b[772]; };
struct M092626c0_0 { ~M092626c0_0(); char x[32]; };
struct M092626c0_1 { ~M092626c0_1(); char x[176]; };
struct M092626c0_2 { ~M092626c0_2(); char x[692]; };
struct M092626c0_3 { ~M092626c0_3(); char x[4]; };
struct X092626c0 : B092626c0 {
    virtual void key();
    virtual void v0();
    M092626c0_0 m0;
    M092626c0_1 m1;
    M092626c0_2 m2;
    M092626c0_3 m3;
    ~X092626c0();
};
X092626c0::~X092626c0() {}
