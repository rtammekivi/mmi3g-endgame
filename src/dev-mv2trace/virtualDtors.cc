/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZTV9V08043e14=0x0804e5c0 _ZN9B08043e14D2Ev=0x0804787c _ZN9V08043e14D2Ev=0x08043e14 _ZN9B08043e14C2Ev=0x08047864 _ZN9V08043e14C1Ev=0x08043dcc _ZTV9V080490fc=0x0804ea58 _ZN9B080490fcD2Ev=0x0804ab24 _ZN9V080490fcD2Ev=0x080490fc _ZTV9V0804bc00=0x0804ecd8 _ZN9B0804bc00D2Ev=0x0804643c _ZN9V0804bc00D2Ev=0x0804bc00 */

struct B08043e14 {
    B08043e14();
    ~B08043e14();
};

struct V08043e14 : B08043e14 {
    int m4;
    int m8;
    int m12;
    int m16;
    int m20;
    int m24;
    int m28;
    int m32;
    V08043e14();
    virtual ~V08043e14();
};

V08043e14::V08043e14() : m4(0xfeb0), m8(500), m12(500), m16(1000), m20(0), m24(0), m28(1), m32(0)
{
}

V08043e14::~V08043e14()
{
}

struct B080490fc {
    ~B080490fc();
};

struct V080490fc : B080490fc {
    virtual ~V080490fc();
};

V080490fc::~V080490fc()
{
}

struct B0804bc00 {
    ~B0804bc00();
};

struct V0804bc00 : B0804bc00 {
    virtual ~V0804bc00();
};

V0804bc00::~V0804bc00()
{
}
