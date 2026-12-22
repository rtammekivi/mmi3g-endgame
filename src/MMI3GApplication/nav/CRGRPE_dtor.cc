/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN10CRGRPEBaseD2Ev=0x082c1af4 _ZN6CRGRPED1Ev=0x082bbd88 _ZTV6CRGRPE=0x094669ec */
#pragma interface

class CRGRPEBase {
public:
    virtual ~CRGRPEBase();

private:
    char m_state[1000];
};

class CRGRPE : public CRGRPEBase {
public:
    virtual ~CRGRPE();

private:
    int m_value1004;
};

CRGRPE::~CRGRPE()
{
    m_value1004 = 0;
}
