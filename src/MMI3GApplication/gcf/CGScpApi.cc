/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 strlen=0x0804cc08 sprintf=0x0804bf58 _ZN12CtemicscpapiC2EPKc=0x089eab48 _ZN12CtemicscpapiD2Ev=0x089ec67c _ZN7CHBListI12CGcfApiEntryEC1Ev=0x08f707e8 _ZN7CHBListI12CGcfApiEntryED1Ev=0x08f7080c _ZN7CHBListI12CGcfApiEntryEixEi=0x08f70c34 _ZTV8CGScpApi=0x09931e78 _ZN8CGScpApiC1ERK9CHBStringS2_S2_i=0x08f70834 _ZN8CGScpApiD1Ev=0x08f70a00 _ZN8CGScpApiD0Ev=0x08f70ac0 _ZN8CGScpApi4nameEv=0x08f70bc2 */
#include "CHBString.h"
#include "CHBTrace.h"
#include "CGScpApi.h"

extern "C" {
unsigned strlen(const char *s);
int sprintf(char *buf, const char *fmt, ...);
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo traceScpApi __asm__("d_09d76a10");
extern const char scpApiFile[] __asm__("s_09931f54");
extern const char *scpApiServiceSuffix __asm__("d_09a5c4ac");
extern const char *scpApiCtrlFormats[] __asm__("d_09a5c4b0");

CGScpApi::CGScpApi(const CHBString &threadName, const CHBString &serviceName, const CHBString &connectionType,
                   int priority)
    : Ctemicscpapi(threadName.c_str()), m_ctrlStrings(0)
{
    m_name = serviceName + CHBString(scpApiServiceSuffix);
    m_ctrlStrings = new char *[3];
    if (m_ctrlStrings == 0)
        hbAssertFailed(62, scpApiFile);
    if (m_ctrlStrings != 0) {
        int i = 0;
        while (scpApiCtrlFormats[i] != 0) {
            m_ctrlStrings[i] = new char[((m_name.size() + 1) << 1) + strlen(scpApiCtrlFormats[i])];
            if (m_ctrlStrings[i] == 0)
                hbAssertFailed(70, scpApiFile);
            if (scpApiCtrlFormats[i + 1] != 0)
                sprintf(m_ctrlStrings[i], scpApiCtrlFormats[i], m_name.c_str(), m_name.c_str());
            else
                sprintf(m_ctrlStrings[i], scpApiCtrlFormats[i], m_name.c_str());
            i++;
        }
        m_ctrlStrings[i] = 0;
    }
    setConnectionType(connectionType.c_str());
    setPriority(priority);
    init();
    addListener(this);
    if (start() != 1)
        hbAssertFailed(99, scpApiFile);
}

CGScpApi::~CGScpApi()
{
    removeListener(this);
    close();
    if (m_ctrlStrings != 0) {
        for (int i = 0; m_ctrlStrings[i] != 0; i++) {
            if (m_ctrlStrings[i] != 0)
                delete[] m_ctrlStrings[i];
        }
        if (m_ctrlStrings != 0)
            delete[] m_ctrlStrings;
        m_ctrlStrings = 0;
    }
}

CHBString CGScpApi::destination()
{
    return CHBString(m_name.c_str());
}

const char *CGScpApi::name()
{
    return m_name.c_str();
}
