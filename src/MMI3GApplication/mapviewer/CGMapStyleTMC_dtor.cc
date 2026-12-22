/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN14CGMapStyleBaseD2Ev=0x0927ccb8 _ZN13CGMapStyleTMCD1Ev=0x09279bc8 _ZTV13CGMapStyleTMC=0x099fcd18 */
#pragma interface

class CGMapStyleBase {
public:
    virtual ~CGMapStyleBase();

private:
    char m_state[12];
};

class CGMapStyleTMC : public CGMapStyleBase {
public:
    virtual ~CGMapStyleTMC();

private:
    int m_value16;
    int m_value20;
    char m_part0[44];
    int m_value68;
};

CGMapStyleTMC::~CGMapStyleTMC()
{
    m_value16 = 0;
    m_value20 = 0;
    m_value68 = 0;
}
