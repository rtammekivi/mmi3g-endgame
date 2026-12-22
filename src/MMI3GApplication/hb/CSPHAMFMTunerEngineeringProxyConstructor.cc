/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBClientC2EiiiPKiPvS2_=0x080936c8 _ZN29CSPHAMFMTunerEngineeringProxyC1Eii=0x0912f7b8 _ZTV29CSPHAMFMTunerEngineeringProxy=0x099d241c _ZN12Attribute104C1Ev=0x09074078 _ZN12Attribute116C1Ev=0x09074184 _ZN12Attribute160C1Ev=0x09074384 _ZN12Attribute172C1Ev=0x090744b4 _ZN12Attribute200C1Ev=0x09074668 _ZN12Attribute240C1Ev=0x090748a4 _ZN12Attribute260C1Ev=0x09074b68 _ZN12Attribute300C1Ev=0x0907505e _ZN12Attribute320C1Ev=0x09074cae _ZN12Attribute352C1Ev=0x09074ed8 _ZN12Attribute392C1Ev=0x09074d8c */
#include "CHBString.h"

const int *attributeInfo() __asm__("FUN_0912f768");

class CHBClient {
public:
    CHBClient(int a, int b, int service, const int *info, void *versions, void *requests);
    virtual ~CHBClient();

private:
    char m_4[96];
};

struct Attribute104 {
    Attribute104();

    int m_0[3];
};

struct Attribute116 {
    Attribute116();

    int m_0[11];
};

struct Attribute160 {
    Attribute160();

    int m_0[3];
};

struct Attribute172 {
    Attribute172();

    int m_0[7];
};

struct Attribute200 {
    Attribute200();

    int m_0[10];
};

struct Attribute240 {
    Attribute240();

    int m_0[5];
};

struct Attribute260 {
    Attribute260();

    int m_0[6];
};

struct Attribute300 {
    Attribute300();

    int m_0[5];
};

struct Attribute320 {
    Attribute320();

    int m_0[7];
};

struct Attribute352 {
    Attribute352();

    int m_0[10];
};

struct Attribute392 {
    Attribute392();

    int m_0;
};

class CSPHAMFMTunerEngineeringProxy : public CHBClient {
public:
    CSPHAMFMTunerEngineeringProxy(int a, int b);
    virtual ~CSPHAMFMTunerEngineeringProxy();

private:
    char m_100[4];
    Attribute104 m_104;
    Attribute116 m_116;
    Attribute160 m_160;
    Attribute172 m_172;
    Attribute200 m_200;
    Attribute240 m_240;
    Attribute260 m_260;
    CHBString m_284;
    char m_288[12];
    Attribute300 m_300;
    Attribute320 m_320;
    CHBString m_348;
    Attribute352 m_352;
    Attribute392 m_392;
    char m_396[16];
    int m_412;
};

CSPHAMFMTunerEngineeringProxy::CSPHAMFMTunerEngineeringProxy(int a, int b)
    : CHBClient(a, b, 36, attributeInfo(), &m_412, 0)
{
}
