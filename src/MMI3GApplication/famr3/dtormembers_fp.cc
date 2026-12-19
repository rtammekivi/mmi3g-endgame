/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9B084fa938D2Ev=0x080ab768 _ZN11M084fa938_0D1Ev=0x0809cfb4 _ZN11M084fa938_1D1Ev=0x0809b908 _ZN9X084fa938D0Ev=0x084fa938 _ZTV9X084fa938=0x09545218 _ZdlPv=0x0807e414 */
struct P084fa938 { virtual ~P084fa938(); char p[136]; };
struct Q084fa938 { virtual void q(); };
struct B084fa938 : P084fa938, Q084fa938 { ~B084fa938(); char b[212]; };
struct M084fa938_0 { ~M084fa938_0(); char x[24]; };
struct M084fa938_1 { ~M084fa938_1(); char x[4]; };
struct X084fa938 : B084fa938 {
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
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    M084fa938_0 m0;
    M084fa938_0 m1;
    M084fa938_0 m2;
    M084fa938_1 m3;
    ~X084fa938();
};
X084fa938::~X084fa938() {}
