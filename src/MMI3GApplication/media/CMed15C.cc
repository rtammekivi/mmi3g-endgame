/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12Base087cbdacC2Ei=0x0879371c _ZN10Pl087cbdacC1Ev=0x08774414 _ZN9S087cbdacC2Eii=0x087cbdac _ZTV9S087cbdac=0x096258c4 */
#pragma interface

struct Pl087cbdac {
    Pl087cbdac();
    char m_pad[12];
};

class Base087cbdac {
public:
    Base087cbdac(int a);
    virtual ~Base087cbdac();

private:
    char m_pad[16];
};

class S087cbdac : public Base087cbdac {
public:
    S087cbdac(int a, int b);
    virtual ~S087cbdac();

private:
    int m_14;
    long long m_18;
    long long m_20;
    int m_28;
    int m_2c;
    int m_30;
    Pl087cbdac m_34;
    char m_pad40[28];
    int m_5c;
};

S087cbdac::S087cbdac(int a, int b) : Base087cbdac(b), m_14(a), m_18(0), m_20(0), m_28(0), m_2c(0), m_30(0), m_5c(0)
{
}
