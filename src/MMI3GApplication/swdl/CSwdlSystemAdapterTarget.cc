/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN16CSwdlClientGuardC1EPv=0x086eb0e4 _ZN16CSwdlClientGuardD1Ev=0x086eb108 */
#include "CASWDLString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const CHBTraceInfo s_resetTrace __asm__("d_09ce56e8");
extern const char s_resetSent[] __asm__("s_095cbf18");
extern const char s_targetFile[] __asm__("s_095cbee4");
extern const char s_iocDirectory[] __asm__("s_095cae50");
void sleepMilliseconds(int time) __asm__("FUN_08080784");

class CSwdlClientGuard {
public:
    CSwdlClientGuard(void *client);
    ~CSwdlClientGuard();
    int m_0[2];
};

struct CPowerState {
    unsigned char kind() __asm__("FUN_08674a6c");
    void prepareReset() __asm__("FUN_08688a18");
};

CPowerState *powerState() __asm__("FUN_08681224");

struct CSwdlCommand {
    void set(int command, int parameter)
    {
        m_command = command;
        m_parameter = parameter;
    }
    int m_0;
    int m_command;
    int m_parameter;
};

struct CSwdlSystemRequest {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void send();
    int m_4[4];
    CSwdlCommand m_command;
    void setText(const CHBString &text) { m_text = text; }
    CHBString m_text;
    bool m_isForced;
};

CSwdlSystemRequest *createSystemRequest() __asm__("FUN_0862c7e0");

struct CSwdlSystemAdapterTarget {
    void requestReset(int isStandby, int isWarm) __asm__("FUN_086d8064");
    void sendRequest(int command, int parameter, const CASWDLString &text, bool isForced) __asm__("FUN_086d82e0");
    void setResetMode(const int &mode) __asm__("FUN_08623760");
    int m_0[19];
    void *m_client;
};

void CSwdlSystemAdapterTarget::requestReset(int isStandby, int isWarm)
{
    CHBTrace trace(&s_resetTrace);
    CSwdlClientGuard guard(m_client);
    CPowerState *power = powerState();
    unsigned char kind = power->kind();
    if (kind == 2 || kind == 3)
        power->prepareReset();
    sleepMilliseconds(1000);
    setResetMode(isStandby ? 2 : isWarm ? 1 : 5);
    if (trace.isEnabled(64))
        trace.debug(s_resetSent, isStandby, isWarm);
}

void CSwdlSystemAdapterTarget::sendRequest(int command, int parameter, const CASWDLString &text, bool isForced)
{
    CSwdlClientGuard guard(m_client);
    CSwdlSystemRequest *request = createSystemRequest();
    if (!request)
        hbAssertFailed(190, s_targetFile);
    request->m_command.set(command, parameter);
    request->setText(CHBString(text.c_str()));
    request->m_isForced = isForced;
    request->send();
}

struct CSwdlDeviceUnit {
    int m_0[5];
    int m_isApplicationMissing;
    int m_isLoaderMissing;
};

struct CSwdlDeviceUnits {
    CSwdlDeviceUnit *at(int index) __asm__("FUN_08644dcc");
};

struct CSwdlDirectory {
    int open(const CASWDLString &path) __asm__("FUN_086e44f8");
    int m_0[40];
};

struct CSwdlIocTarget {
    void prepare(CSwdlDeviceUnits *units) __asm__("FUN_086d5c0c");
    int hasLoader() __asm__("FUN_086d50e0");
    int hasApplication() __asm__("FUN_086d507c");
    void reportReady(int, int isReady) __asm__("FUN_086b2a78");
    int m_0[86];
    CSwdlDirectory m_directory;
    int m_isLoaderForced;
    int m_isApplicationForced;
};

void CSwdlIocTarget::prepare(CSwdlDeviceUnits *units)
{
    m_directory.open(CASWDLString(s_iocDirectory));
    m_isLoaderForced = 0;
    m_isApplicationForced = 0;
    if (!hasLoader()) {
        if (units->at(0)->m_isLoaderMissing)
            m_isLoaderForced = 1;
    }
    if (!hasApplication()) {
        if (units->at(0)->m_isApplicationMissing)
            m_isApplicationForced = 1;
    }
    reportReady(0, m_isApplicationForced ^ 1);
}
