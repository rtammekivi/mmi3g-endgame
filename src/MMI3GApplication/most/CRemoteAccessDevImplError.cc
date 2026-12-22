/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo errorInfo __asm__("d_09cf6c30");
extern const char errorText[] __asm__("d_095de264");

struct CMostMessage {
    char m_0[20];
    int m_20;
    short m_24;
    unsigned short m_26;
};

class CRemoteError {
public:
    int code() const __asm__("FUN_087590bc");
    int info() const __asm__("FUN_087590d8");
};

struct CRemoteAccessProperties {
    char m_0[184];
    CRemoteError m_184;
};

class CMostErrorProperty {
public:
    int setCode(int code) __asm__("FUN_08741d04");
    int setInfo(int info) __asm__("FUN_08741d44");
    int notify(int force) __asm__("FUN_08c5ae20");
};

class CRemoteSession {
public:
    int isOpen() const { return m_6 != 32767; }
    CMostErrorProperty *property() __asm__("FUN_08754eb8");

private:
    short m_0[3];
    short m_6;
};

class CRemoteAccessDevImpl {
public:
    void processErrorOccurence(const CMostMessage &message) __asm__("FUN_08742288");

private:
    char m_0[160];
    CRemoteAccessProperties *m_160;
    int m_164[7];
    CRemoteSession *m_192;
};

void CRemoteAccessDevImpl::processErrorOccurence(const CMostMessage &message)
{
    CHBTrace trace(&errorInfo);
    if (trace.isEnabled(64))
        trace.debug(errorText, message.m_20, message.m_26);
    if (message.m_20 == 1 && m_192->isOpen() == 1) {
        int code = m_160->m_184.code();
        m_192->property()->setCode(code);
        int info = m_160->m_184.info();
        m_192->property()->setInfo(info);
        m_192->property()->notify(1);
    }
}
