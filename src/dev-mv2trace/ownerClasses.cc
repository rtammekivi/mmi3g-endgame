/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9L0804c26cC1Ei=0x0804c26c _ZN9L0804c26cD1Ev=0x0804c214 _ZTV9V0804ed58=0x0804ed50 _ZN9V0804ed58C1Esi=0x0804c28c _ZN9V0804ed58D1Ev=0x0804c4bc _ZN9V0804ed58D0Ev=0x0804c484 _ZN9V0804ed585closeEv=0x0804c420 _ZN9B0804ab70C2Ev=0x0804ab70 _ZN9B0804ab70D2Ev=0x0804ab88 _ZTV9V0804eab8=0x0804eab0 _ZN9V0804eab8C1Es=0x080493f4 _ZN9V0804eab8D1Ev=0x08049434 _ZN9V0804eab8D0Ev=0x08049478 _ZTV9V0804eadc=0x0804ead4 _ZN9V0804eadcD1Ev=0x080495f0 _ZN9V0804eadcD0Ev=0x08049628 */

struct O0804c420 {
    virtual ~O0804c420();
};

struct L0804c26c {
    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
    L0804c26c(int capacity);
    ~L0804c26c();
};

struct V0804ed58 {
    short m4;
    L0804c26c m8;
    int m24;
    O0804c420 *m28;
    V0804ed58(short a, int b);
    virtual ~V0804ed58();
    void close();
};

V0804ed58::V0804ed58(short a, int b) : m4(a), m8(10), m24(b), m28(0)
{
}

V0804ed58::~V0804ed58()
{
    close();
}

struct B0804ab70 {
    B0804ab70();
    virtual ~B0804ab70();
};

struct V0804eab8 : B0804ab70 {
    V0804ed58 m4;
    O0804c420 *m36;
    V0804eab8(short a);
    virtual ~V0804eab8();
};

V0804eab8::V0804eab8(short a) : m4(a, 1), m36(0)
{
}

V0804eab8::~V0804eab8()
{
    delete m36;
    m36 = 0;
}

struct V0804eadc : B0804ab70 {
    O0804c420 *m4;
    virtual ~V0804eadc();
};

V0804eadc::~V0804eadc()
{
    delete m4;
    m4 = 0;
}
