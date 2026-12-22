/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBClientC2EiiiPKiPvS2_=0x080936c8 _ZN17CSPHDABTunerProxyC1Eii=0x0916aae0 _ZTV17CSPHDABTunerProxy=0x099d52a4 _ZN12Attribute100C1Ev=0x0907605c _ZN12Attribute116C1Ev=0x09076a28 _ZN12Attribute152C1Ev=0x09076118 _ZN12Attribute180C1Ev=0x090766f4 _ZN12Attribute188C1Ev=0x09168164 _ZN12Attribute216C1Ev=0x091683e8 _ZN12Attribute264C1Ev=0x09168184 _ZN12Attribute304C1Ev=0x09168770 _ZN12Attribute364C1Ev=0x091681a4 _ZN12Attribute384C1Ev=0x090765d0 _ZN12Attribute436C1Ev=0x090767d8 */
#include "CHBString.h"

const int *attributeInfo() __asm__("FUN_0916a87c");

class CHBClient {
public:
    CHBClient(int a, int b, int service, const int *info, void *versions, void *requests);
    virtual ~CHBClient();

private:
    char m_4[96];
};

struct Attribute100 {
    Attribute100();

    int m_0[4];
};

struct Attribute116 {
    Attribute116();

    int m_0[9];
};

struct Attribute152 {
    Attribute152();

    int m_0[7];
};

struct Attribute180 {
    Attribute180();

    int m_0[2];
};

struct Attribute188 {
    Attribute188();

    int m_0[7];
};

struct Attribute216 {
    Attribute216();

    int m_0[12];
};

struct Attribute264 {
    Attribute264();

    int m_0[10];
};

struct Attribute304 {
    Attribute304();

    int m_0[15];
};

struct Attribute364 {
    Attribute364();

    int m_0[5];
};

struct Attribute384 {
    Attribute384();

    int m_0[13];
};

struct Attribute436 {
    Attribute436();

    int m_0[11];
};

class CSPHDABTunerProxy : public CHBClient {
public:
    CSPHDABTunerProxy(int a, int b);
    virtual ~CSPHDABTunerProxy();

private:
    Attribute100 m_100;
    Attribute116 m_116;
    Attribute152 m_152;
    Attribute180 m_180;
    Attribute188 m_188;
    Attribute216 m_216;
    Attribute264 m_264;
    Attribute304 m_304;
    Attribute364 m_364;
    Attribute384 m_384;
    Attribute436 m_436;
    CHBString m_480;
    int m_484;
    char m_488[84];
    int m_572;
};

CSPHDABTunerProxy::CSPHDABTunerProxy(int a, int b)
    : CHBClient(a, b, 37, attributeInfo(), &m_484, &m_572)
{
}
