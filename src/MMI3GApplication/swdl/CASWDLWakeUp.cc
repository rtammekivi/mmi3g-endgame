/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo s_wakeUpTrace __asm__("d_09ce3574");
extern const char s_wakeUp[] __asm__("s_095af4f4");

class CASWDLRetryTimer {
public:
    void start(int ms, int count) __asm__("FUN_086ed104");

private:
    int m_timer[17];
};

class CASWDLConfigClient {
public:
    void wakeUp(const CHBString &version) __asm__("FUN_0863a7b8");

private:
    void request(unsigned id, bool start) __asm__("FUN_08718b30");

    int m_client[11];
    CASWDLRetryTimer m_retryTimer;
    CHBString m_version;
};

void CASWDLConfigClient::wakeUp(const CHBString &version)
{
    CHBTrace trace(&s_wakeUpTrace);
    if (trace.isEnabled(64))
        trace.debug(s_wakeUp, version.c_str());
    m_version = version;
    request(0x80000001, true);
    request(0x80000005, true);
    m_retryTimer.start(1000, -1);
}

class CASWDLConfigStore {
public:
    void setVersion(const CHBString &version) __asm__("FUN_086a54fc");
    void setSource(const CHBString &source) __asm__("FUN_086a5bac");
    void setTarget(const CHBString &target) __asm__("FUN_086a5c00");

private:
    int m_store[17];
    CHBString m_version;
    int m_state[48];
    CHBString m_source;
    int m_mode[2];
    CHBString m_target;
};

void CASWDLConfigStore::setVersion(const CHBString &version)
{
    m_version = version;
}

void CASWDLConfigStore::setSource(const CHBString &source)
{
    m_source = source;
}

void CASWDLConfigStore::setTarget(const CHBString &target)
{
    m_target = target;
}
