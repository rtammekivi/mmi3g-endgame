/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN24CSNCNavRouteGuidanceStubC1Ev=0x08e50910 _ZTV24CSNCNavRouteGuidanceStub=0x0986cd58 _ZN11CHBStubBaseC2EPKci=0x0806f134 _ZN16CNavValue81cfb9cC1Ev=0x081cfb9c _ZN13CHBByteBufferC1Ev=0x0807dd08 _ZN16CNavValue81cfeb8C1Ev=0x081cfeb8 _ZN16CNavValue81cfbfeC1Ev=0x081cfbfe _ZN16CNavValue8e33658C1Ei=0x08e33658 _ZN16CNavValue81cfcbcC1Ev=0x081cfcbc _ZN16CNavValue81cfd48C1Ev=0x081cfd48 _ZN16CNavValue81cfdb2C1Ev=0x081cfdb2 _ZN16CNavValue81cfe28C1Ev=0x081cfe28 _ZN16CNavValue81cff18C1Ev=0x081cff18 */
#include "CSNCNavRouteGuidanceData.h"

extern const char interfaceName[] __asm__("s_0986cdf0");

class CHBStubBase {
public:
    CHBStubBase(const char *name, int capacity);
    virtual ~CHBStubBase();

private:
    char m_4[104];
};

class CSNCNavRouteGuidanceStub : public CHBStubBase {
public:
    CSNCNavRouteGuidanceStub();
    virtual ~CSNCNavRouteGuidanceStub();

private:
    CNavValue81cfb9c m_108;
    CHBString m_120;
    CHBString m_124;
    CHBString m_128;
    CHBString m_132;
    CHBByteBuffer m_136;
    CHBByteBuffer m_160;
    CNavValue81cfeb8 m_184;
    CNavValue81cfbfe m_212;
    CNavValue8e33658 m_216;
    CNavValue81cfcbc m_304;
    unsigned short m_356;
    unsigned char m_358;
    int m_360;
    unsigned char m_364;
    char m_pad365[1];
    CNavValue81cfd48 m_366;
    CNavValue81cfdb2 m_372;
    CNavValue81cfe28 m_384;
    CHBString m_412;
    CNavValue81cff18 m_416;
    CHBByteBuffer m_432;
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
};

CSNCNavRouteGuidanceStub::CSNCNavRouteGuidanceStub()
    : CHBStubBase(interfaceName, 30), m_state0(0), m_state1(0), m_state2(0), m_state3(0), m_state4(0), m_state5(0), m_state6(0), m_state7(0), m_state8(0), m_state9(0), m_state10(0), m_state11(0), m_state12(0), m_state13(0), m_state14(0), m_state15(0), m_state16(0), m_state17(0), m_state18(0), m_state19(0), m_state20(0)
{
}
