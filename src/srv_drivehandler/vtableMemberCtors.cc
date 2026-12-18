/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZTV9Y0805076c=0x08076c00 _ZN9Y0805076cC1Ev=0x0805076c _ZTV9Y080596e0=0x08077a20 _ZN9Y080596e0C1Ev=0x080596e0 _ZTV9Y080596fc=0x08077a20 _ZN9Y080596fcC1Ev=0x080596fc _ZTV9Y08059718=0x08077a20 _ZN9Y08059718C1Ev=0x08059718 _ZN9X0805f3f0C2Ev=0x0804e16c _ZTV9Y0805f3f0=0x08078460 _ZN9Y0805f3f0C1ERKi=0x0805f3f0 _ZN9X08065658C2Ev=0x0804e16c _ZTV9Y08065658=0x0807a060 _ZN9Y08065658C1ERKi=0x08065658 _ZN9X08065edcC2Ev=0x0804e16c _ZTV9Y08065edc=0x0807a178 _ZN9Y08065edcC1ERKi=0x08065edc _ZN9X08066044C2Ev=0x0804e16c _ZTV9Y08066044=0x0807a1b0 _ZN9Y08066044C1ERKi=0x08066044 _ZN9X080661acC2Ev=0x0804e16c _ZTV9Y080661ac=0x0807a1e8 _ZN9Y080661acC1ERKi=0x080661ac _ZN9X08066314C2Ev=0x0804e16c _ZTV9Y08066314=0x0807a220 _ZN9Y08066314C1ERKi=0x08066314 */

struct Y0805076c {
    Y0805076c();
    virtual void f();
    int m_4;
};

Y0805076c::Y0805076c() : m_4(0)
{
}

struct Y080596e0 {
    Y080596e0();
    virtual void f();
    int m_4;
};

Y080596e0::Y080596e0() : m_4(0)
{
}

struct Y080596fc {
    Y080596fc();
    virtual void f();
    int m_4;
};

Y080596fc::Y080596fc() : m_4(0)
{
}

struct Y08059718 {
    Y08059718();
    virtual void f();
    int m_4;
};

Y08059718::Y08059718() : m_4(0)
{
}

struct X0805f3f0 {
    X0805f3f0();
    virtual ~X0805f3f0();
    int m_d[4];
};

struct Y0805f3f0 : X0805f3f0 {
    Y0805f3f0(const int &v);
    int m_20;
};

Y0805f3f0::Y0805f3f0(const int &v) : m_20(v)
{
}

struct X08065658 {
    X08065658();
    virtual ~X08065658();
    int m_d[4];
};

struct Y08065658 : X08065658 {
    Y08065658(const int &v);
    int m_20;
};

Y08065658::Y08065658(const int &v) : m_20(v)
{
}

struct X08065edc {
    X08065edc();
    virtual ~X08065edc();
    int m_d[4];
};

struct Y08065edc : X08065edc {
    Y08065edc(const int &v);
    int m_20;
};

Y08065edc::Y08065edc(const int &v) : m_20(v)
{
}

struct X08066044 {
    X08066044();
    virtual ~X08066044();
    int m_d[4];
};

struct Y08066044 : X08066044 {
    Y08066044(const int &v);
    int m_20;
};

Y08066044::Y08066044(const int &v) : m_20(v)
{
}

struct X080661ac {
    X080661ac();
    virtual ~X080661ac();
    int m_d[4];
};

struct Y080661ac : X080661ac {
    Y080661ac(const int &v);
    int m_20;
};

Y080661ac::Y080661ac(const int &v) : m_20(v)
{
}

struct X08066314 {
    X08066314();
    virtual ~X08066314();
    int m_d[4];
};

struct Y08066314 : X08066314 {
    Y08066314(const int &v);
    int m_20;
};

Y08066314::Y08066314(const int &v) : m_20(v)
{
}
