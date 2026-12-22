/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CHBStubBaseC2EPKci=0x0806f134 _ZN18CSPHBtPresCtrlStubC1Ev=0x09138954 _ZTV18CSPHBtPresCtrlStub=0x099d2d2c */
#include "CHBString.h"

extern const char s_btPresCtrl[] __asm__("s_099d2da4");

class CHBStubBase {
public:
    CHBStubBase(const char *name, int version);
    virtual void v0();
    char m_4[104];
};

struct BtPresCtrlAttributes {
    int m_0;
    CHBString m_4;
    int m_8;
};

class CSPHBtPresCtrlStub : public CHBStubBase {
public:
    CSPHBtPresCtrlStub();
    virtual void v0();

private:
    BtPresCtrlAttributes m_attributes;
    int m_states[3];
};

CSPHBtPresCtrlStub::CSPHBtPresCtrlStub() : CHBStubBase(s_btPresCtrl, 22)
{
    m_states[0] = 0;
    m_states[1] = 0;
    m_states[2] = 0;
}
