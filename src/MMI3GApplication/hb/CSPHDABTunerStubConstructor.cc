/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CHBStubBaseC2EPKci=0x0806f134 _ZN16CSPHDABTunerStubC1Ev=0x09168790 _ZTV16CSPHDABTunerStub=0x099d51cc _ZN12Attribute108C1Ev=0x0907605c _ZN12Attribute124C1Ev=0x09076a28 _ZN12Attribute160C1Ev=0x09076118 _ZN12Attribute188C1Ev=0x090766f4 _ZN12Attribute196C1Ev=0x09168164 _ZN12Attribute224C1Ev=0x091683e8 _ZN12Attribute272C1Ev=0x09168184 _ZN12Attribute312C1Ev=0x09168770 _ZN12Attribute372C1Ev=0x091681a4 _ZN12Attribute392C1Ev=0x090765d0 _ZN12Attribute444C1Ev=0x090767d8 */
#include "CHBString.h"

extern const char s_dabTuner[] __asm__("s_099d5280");

class CHBStubBase {
public:
    CHBStubBase(const char *name, int version);
    virtual void v0();
    char m_4[104];
};

struct Attribute108 {
    Attribute108();

    int m_0[4];
};

struct Attribute124 {
    Attribute124();

    int m_0[9];
};

struct Attribute160 {
    Attribute160();

    int m_0[7];
};

struct Attribute188 {
    Attribute188();

    int m_0[2];
};

struct Attribute196 {
    Attribute196();

    int m_0[7];
};

struct Attribute224 {
    Attribute224();

    int m_0[12];
};

struct Attribute272 {
    Attribute272();

    int m_0[10];
};

struct Attribute312 {
    Attribute312();

    int m_0[15];
};

struct Attribute372 {
    Attribute372();

    int m_0[5];
};

struct Attribute392 {
    Attribute392();

    int m_0[13];
};

struct Attribute444 {
    Attribute444();

    int m_0[11];
};

class CSPHDABTunerStub : public CHBStubBase {
public:
    CSPHDABTunerStub();
    virtual void v0();

private:
    Attribute108 m_108;
    Attribute124 m_124;
    Attribute160 m_160;
    Attribute188 m_188;
    Attribute196 m_196;
    Attribute224 m_224;
    Attribute272 m_272;
    Attribute312 m_312;
    Attribute372 m_372;
    Attribute392 m_392;
    Attribute444 m_444;
    CHBString m_488;
    int m_state0;
    int m_state1;
    int m_state2;
    int m_state3;
    int m_state4;
    int m_state5;
    int m_state6;
    int m_state7;
    int m_state8;
    int m_state9;
    int m_state10;
    int m_state11;
    int m_state12;
    int m_state13;
    int m_state14;
    int m_state15;
    int m_state16;
    int m_state17;
    int m_state18;
    int m_state19;
    int m_state20;
    int m_state21;
};

CSPHDABTunerStub::CSPHDABTunerStub() : CHBStubBase(s_dabTuner, 37)
{
    m_state0 = 0;
    m_state1 = 0;
    m_state2 = 0;
    m_state3 = 0;
    m_state4 = 0;
    m_state5 = 0;
    m_state6 = 0;
    m_state7 = 0;
    m_state8 = 0;
    m_state9 = 0;
    m_state10 = 0;
    m_state11 = 0;
    m_state12 = 0;
    m_state13 = 0;
    m_state14 = 0;
    m_state15 = 0;
    m_state16 = 0;
    m_state17 = 0;
    m_state18 = 0;
    m_state19 = 0;
    m_state20 = 0;
    m_state21 = 0;
}
