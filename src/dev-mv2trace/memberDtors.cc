/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9M080442f4D1Ev=0x08044296 _ZN9D080442f4D1Ev=0x080442f4 _ZN9M08047a54D1Ev=0x08047a28 _ZN9D08047a54D1Ev=0x08047a54 _ZN9M0804cf64D1Ev=0x0804cf30 _ZN9D0804cf64D1Ev=0x0804cf64 */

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
