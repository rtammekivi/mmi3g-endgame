/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN17CTelephonyDevCtrlC2EP18CBTTelephonyConfig=0x08419684 _ZN17CTelephonyDevCtrlD2Ev=0x084195dc _ZN16CBTTelephonyStubC2Ev=0x0846ab90 _ZN16CBTTelephonyStubD2Ev=0x0846ab60 _ZN18CBTTelephonyConfigC1Ev=0x08408e24 _ZN18CBTTelephonyConfigD1Ev=0x08408ed0 _ZTV20CPBTTelephonyDevCtrl=0x09506c5c _ZN20CPBTTelephonyDevCtrlC1Ev=0x08408d98 _ZN20CPBTTelephonyDevCtrlD1Ev=0x084084c0 _ZN20CPBTTelephonyDevCtrlD0Ev=0x08408550 */
#pragma interface
#include "CHBString.h"

extern const char msgDial[] __asm__("s_09506f28");
extern const char msgHangupIncoming[] __asm__("s_09506ff0");
extern const char msgHangupDialling[] __asm__("s_09507008");
extern const char msgHangupActive[] __asm__("s_09507020");
extern const char msgHangupOnhold[] __asm__("s_09507034");
extern const char msgHangupEmergency[] __asm__("s_09507048");
extern const char msgHandsFreeMode[] __asm__("s_0950708c");
extern const char msgPrivateMode[] __asm__("s_095070a8");
extern const char msgInvalidMode[] __asm__("s_095070c0");
extern const char fileNameBTTelephony[] __asm__("s_09506ea4");

void hbErrorMsg(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

class CTelephonyLogList {
public:
    int count() const { return m_count; }
    void append(const CHBString &line) __asm__("FUN_08064d54");
    void remove(int first, int last) __asm__("FUN_080b4860");
    void clear() __asm__("FUN_0806e1c4");

private:
    int m_count;
    int m_capacity;
    CHBString *m_items;
};

class CBTTelephonyConfig {
public:
    CBTTelephonyConfig();
    virtual ~CBTTelephonyConfig();

    int m_4[6];
    CTelephonyLogList *m_log;
};

class CTelephonyDevBase {
public:
    virtual ~CTelephonyDevBase();
    virtual void request0(); virtual void request1(); virtual void request2(); virtual void request3();
    virtual void request4(); virtual void request5(); virtual void request6(); virtual void request7();
    virtual void request8(); virtual void request9(); virtual void request10(); virtual void request11();
    virtual void request12(); virtual void request13(); virtual void request14(); virtual void request15();
    virtual void request16(); virtual void request17(); virtual void request18(); virtual void request19();
    virtual void request20(); virtual void request21(); virtual void request22(); virtual void request23();
    virtual void request24(); virtual void request25(); virtual void request26(); virtual void request27();
    virtual void request28(); virtual void request29(); virtual void request30(); virtual void request31();
    virtual void request32();

    int m_4[4];
};

class CTelephonyDevStub {
public:
    virtual ~CTelephonyDevStub();
    virtual void stubRequest0(); virtual void stubRequest1(); virtual void stubRequest2(); virtual void stubRequest3();
    virtual void stubRequest4(); virtual void stubRequest5(); virtual void stubRequest6(); virtual void stubRequest7();
    virtual void stubRequest8(); virtual void stubRequest9(); virtual void stubRequest10(); virtual void stubRequest11();
    virtual void stubRequest12(); virtual void stubRequest13(); virtual void stubRequest14(); virtual void stubRequest15();
    virtual void stubRequest16(); virtual void stubRequest17(); virtual void stubRequest18(); virtual void stubRequest19();
    virtual void stubRequest20(); virtual void stubRequest21(); virtual void stubRequest22(); virtual void stubRequest23();
    virtual void stubRequest24(); virtual void stubRequest25(); virtual void stubRequest26(); virtual void stubRequest27();
    virtual void stubRequest28(); virtual void stubRequest29(); virtual void stubRequest30(); virtual void stubRequest31();
    virtual void stubRequest32(); virtual void stubRequest33(); virtual void stubRequest34(); virtual void stubRequest35();
    virtual void stubRequest36(); virtual void stubRequest37(); virtual void stubRequest38(); virtual void stubRequest39();
    virtual void stubRequest40(); virtual void stubRequest41(); virtual void stubRequest42(); virtual void stubRequest43();
    virtual void stubRequest44(); virtual void stubRequest45(); virtual void stubRequest46(); virtual void stubRequest47();
    virtual void stubRequest48(); virtual void stubRequest49(); virtual void stubRequest50(); virtual void stubRequest51();
    virtual void stubRequest52(); virtual void stubRequest53(); virtual void stubRequest54(); virtual void stubRequest55();
    virtual void stubRequest56(); virtual void stubRequest57(); virtual void stubRequest58(); virtual void stubRequest59();
    virtual void stubRequest60(); virtual void stubRequest61(); virtual void stubRequest62(); virtual void stubRequest63();
    virtual void stubRequest64(); virtual void stubRequest65(); virtual void stubRequest66(); virtual void stubRequest67();
    virtual void stubRequest68(); virtual void stubRequest69(); virtual void stubRequest70(); virtual void stubRequest71();
    virtual void stubRequest72(); virtual void stubRequest73(); virtual void stubRequest74(); virtual void stubRequest75();
    virtual void stubRequest76(); virtual void stubRequest77(); virtual void stubRequest78(); virtual void stubRequest79();
    virtual void stubRequest80(); virtual void stubRequest81(); virtual void stubRequest82(); virtual void stubRequest83();
    virtual void stubRequest84(); virtual void stubRequest85(); virtual void stubRequest86(); virtual void stubRequest87();

    int m_4[178];
};

class CTelephonyMostClient {
public:
    virtual ~CTelephonyMostClient();
    virtual void onEvent();

    int m_4[6];
};

class CTelephonyDevCtrl : public CTelephonyDevBase, public CTelephonyDevStub, public CTelephonyMostClient {
public:
    CTelephonyDevCtrl(CBTTelephonyConfig *config);
    virtual ~CTelephonyDevCtrl();
    void requestDialNumberWithName(const CHBString &number, const CHBString &name, const int &type) __asm__("FUN_08418b54");
    void requestHangup(const int &call) __asm__("FUN_08418ef8");
    void requestHandsFree(const int &mode) __asm__("FUN_08418db0");
};

class CBTTelephonyStub {
public:
    CBTTelephonyStub();
    virtual ~CBTTelephonyStub();
    virtual void onRequest();
    void notifyAttribute(unsigned id) __asm__("FUN_0846aca4");
    CTelephonyLogList &getLog() { return m_log; }

    int m_4[29];
    CTelephonyLogList m_log;
    int m_84[5];
};

class CPBTTelephonyDevCtrl : public CTelephonyDevCtrl, public CBTTelephonyStub {
public:
    CPBTTelephonyDevCtrl();
    virtual ~CPBTTelephonyDevCtrl();

    void log(const CHBString &line) __asm__("FUN_084085bc");
    void log(const char *line) __asm__("FUN_08408978");
    void dialNumberWithName(const CHBString &number, const CHBString &name, const int &type) __asm__("FUN_084087c4");
    void hangup(const int &call) __asm__("FUN_08408adc");
    void switchHandsFree(const int &mode) __asm__("FUN_08408c08");

private:
    CBTTelephonyConfig m_config;
};

CPBTTelephonyDevCtrl::CPBTTelephonyDevCtrl()
    : CTelephonyDevCtrl(&m_config)
{
    m_config.m_log = &getLog();
    m_config.m_log->clear();
    notifyAttribute(0xc0000002);
}

CPBTTelephonyDevCtrl::~CPBTTelephonyDevCtrl()
{
}

void CPBTTelephonyDevCtrl::log(const CHBString &line)
{
    m_config.m_log->append(line);
    if (m_config.m_log->count() > 20)
        m_config.m_log->remove(0, 0);
    notifyAttribute(0xc0000002);
}

void CPBTTelephonyDevCtrl::dialNumberWithName(const CHBString &number, const CHBString &name, const int &type)
{
    CHBString line;
    line.format(msgDial, name.c_str(), number.c_str(), type);
    log(line);
    requestDialNumberWithName(number, name, type);
}

void CPBTTelephonyDevCtrl::hangup(const int &call)
{
    switch (call) {
    case 0:
        log(msgHangupIncoming);
        break;
    case 1:
        log(msgHangupDialling);
        break;
    case 2:
        log(msgHangupActive);
        break;
    case 3:
        log(msgHangupOnhold);
        break;
    case 4:
        log(msgHangupEmergency);
        break;
    }
    requestHangup(call);
}

void CPBTTelephonyDevCtrl::switchHandsFree(const int &mode)
{
    switch (mode) {
    case 0:
        log(msgHandsFreeMode);
        break;
    case 1:
        log(msgPrivateMode);
        break;
    default:
        hbErrorMsg(143, fileNameBTTelephony, msgInvalidMode);
        break;
    }
    requestHandsFree(mode);
}
