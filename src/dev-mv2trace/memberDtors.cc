/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9M080442f4D1Ev=0x08044296 _ZN9D080442f4D1Ev=0x080442f4 _ZN9M08047a54D1Ev=0x08047a28 _ZN9D08047a54D1Ev=0x08047a54 _ZN9M0804cf64D1Ev=0x0804cf30 _ZN9D0804cf64D1Ev=0x0804cf64 _ZN9B0804911cD2Ev=0x0804911c _ZN9M08047d3cD1Ev=0x08047d3c _ZN9M08047aa8D1Ev=0x08047aa8 _ZN9M08047a28D1Ev=0x08047a28 _ZN9D08047d54D1Ev=0x08047d54 _ZN9M0804ce94D1Ev=0x0804ce94 _ZN9M0804bdc4D1Ev=0x0804bdc4 _ZN9M08046fdcD1Ev=0x08046fdc _ZN9D0804a3a4D1Ev=0x0804a3a4 _ZN9M080490fcD1Ev=0x080490fc _ZN9M08049f30D1Ev=0x08049f30 _ZN9D08047a54D1Ev=0x08047a54 _ZdaPv=0x080458b0 _ZN9K0804b6bcC1Ev=0x0804b6bc _ZN9K0804b6bcD1Ev=0x0804b658 _ZN9K0804b778C1Ev=0x0804b778 _ZN9K0804b778D1Ev=0x0804b720 _ZN9K0804b7f4C1Ev=0x0804b7f4 _ZN9K0804b7f4D1Ev=0x0804b628 _ZN9K0804b3f8C1Ev=0x0804b3f8 _ZN9K0804b3f8D1Ev=0x0804b43c _ZN9D0804ba58C1Ei=0x0804b80c _ZN9D0804ba58D1Ev=0x0804ba58 */

struct M080442f4 {
    ~M080442f4();
};

struct D080442f4 {
    char m_d[4];
    M080442f4 m_4;
    ~D080442f4();
};

D080442f4::~D080442f4()
{
}

struct M08047a54 {
    char m_d[60];
    ~M08047a54();
};

struct D08047a54 {
    char m_d[4];
    M08047a54 m_4;
    ~D08047a54();
};

D08047a54::~D08047a54()
{
}

struct M0804cf64 {
    ~M0804cf64();
};

struct D0804cf64 {
    char m_d[4];
    M0804cf64 m_4;
    ~D0804cf64();
};

D0804cf64::~D0804cf64()
{
}

struct M0804ce94 {
    char m_d[0x2064 - 76];
    ~M0804ce94();
};

struct M0804bdc4 {
    char m_d[20];
    ~M0804bdc4();
};

struct M08046fdc {
    char m_d[24];
    ~M08046fdc();
};

struct D0804a3a4 {
    char m_d[56];
    int m56;
    char m_e[16];
    M0804ce94 m76;
    int m2064;
    M0804bdc4 m2068;
    M08046fdc m207c;
    int m2094;
    ~D0804a3a4();
};

D0804a3a4::~D0804a3a4()
{
    m2064 = 0;
    m56 = 0;
}

struct O0804911c {
    virtual ~O0804911c();
};

struct M080490fc {
    ~M080490fc();
};

struct M08049f30 {
    char m_d[0x5c];
    ~M08049f30();
};

struct B0804911c {
    int m0;
    M080490fc m4;
    D0804a3a4 m8;
    M08049f30 m20a0;
    O0804911c *m20fc;
    ~B0804911c();
};

B0804911c::~B0804911c()
{
    delete m20fc;
    m20fc = 0;
}

struct M08047d3c {
    char m_d[0x1c];
    ~M08047d3c();
};

struct M08047aa8 {
    int m0;
    int m4;
    D08047a54 *m8;
    D08047a54 m12;
    ~M08047aa8();
};

M08047aa8::~M08047aa8()
{
    delete[] m8;
    m8 = 0;
}

struct M08047a28 {
    char m_d[60];
    ~M08047a28();
};

struct D08047d54 : B0804911c {
    int m2100;
    M08047d3c m2104;
    M08047aa8 m2120;
    M08047a28 m216c;
    ~D08047d54();
};

D08047d54::~D08047d54()
{
    m2100 = 0;
}


struct K0804b6bc {
    char m_d[28];
    K0804b6bc();
    ~K0804b6bc();
};

struct K0804b778 {
    char m_d[28];
    K0804b778();
    ~K0804b778();
};

struct K0804b7f4 {
    char m_d[28];
    K0804b7f4();
    ~K0804b7f4();
};

struct K0804b3f8 {
    char m_d[16];
    K0804b3f8();
    ~K0804b3f8();
};

struct D0804ba58 {
    int m0;
    K0804b6bc m4;
    K0804b6bc m32;
    K0804b778 m60;
    K0804b778 m88;
    K0804b7f4 m116;
    K0804b6bc m144;
    K0804b3f8 m172;
    K0804b3f8 m188;
    D0804ba58(int a);
    ~D0804ba58();
};

D0804ba58::D0804ba58(int a) : m0(a)
{
}

D0804ba58::~D0804ba58()
{
}
