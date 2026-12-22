/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 */
#include "CDialupPresCtrl.h"

extern const CHBTraceInfo traceOpenFailed __asm__("d_09d01548");
extern const CHBTraceInfo traceOpenResponse __asm__("d_09d0153c");
extern const CHBTraceInfo traceCloseFailed __asm__("d_09d01530");
extern const CHBTraceInfo traceCloseResponse __asm__("d_09d01524");
extern const CHBTraceInfo traceNetworkProvider __asm__("d_09d01518");
extern const char textOpenFailed[] __asm__("s_096a15e8");
extern const char textOpenFailedResponse[] __asm__("s_096a1620");
extern const char textOpen[] __asm__("s_096a1680");
extern const char textOpenFalse[] __asm__("s_096a16b0");
extern const char textOpenTrue[] __asm__("s_096a1708");
extern const char textCloseFailed[] __asm__("s_096a1760");
extern const char textCloseFailedResponse[] __asm__("s_096a1794");
extern const char textClose[] __asm__("s_096a17f4");
extern const char textCloseFalse[] __asm__("s_096a1824");
extern const char textCloseTrue[] __asm__("s_096a187c");
extern const char textProviderError[] __asm__("s_096a18d4");
extern const char textNoProvider[] __asm__("s_096a1904");
extern const char textProvider[] __asm__("s_096a1908");

void CDialupPresCtrl::requestOpenConnectionGPRSFailed(int error)
{
    CHBTrace trace(&traceOpenFailed);
    trace.info(textOpenFailed, valueToString(errorStrings, error));
    trace.info(textOpenFailedResponse);
    responseConnect(0);
}

void CDialupPresCtrl::responseOpenConnectionGPRS(const int &result)
{
    CHBTrace trace(&traceOpenResponse);
    trace.info(textOpen, valueToString(resultStrings, result));
    if (result != 1) {
        trace.info(textOpenFalse);
        responseConnect(0);
    } else {
        trace.info(textOpenTrue);
        responseConnect(1);
    }
}

void CDialupPresCtrl::requestCloseConnectionFailed(int error)
{
    CHBTrace trace(&traceCloseFailed);
    trace.info(textCloseFailed, valueToString(errorStrings, error));
    trace.info(textCloseFailedResponse);
    responseDisconnect(0);
}

void CDialupPresCtrl::responseCloseConnection(const int &result)
{
    CHBTrace trace(&traceCloseResponse);
    trace.info(textClose, valueToString(resultStrings, result));
    if (result != 1) {
        trace.info(textCloseFalse);
        responseDisconnect(0);
    } else {
        trace.info(textCloseTrue);
        responseDisconnect(1);
    }
}

void CDialupPresCtrl::onNetworkProviderUpdate(const CHBString &provider, const int &state)
{
    CHBTrace trace(&traceNetworkProvider);
    if (state != 2) {
        trace.error(textProviderError, valueToString(errorStrings, state));
        m_networkProvider = textNoProvider;
    } else {
        m_networkProvider = provider;
        trace.info(textProvider, m_networkProvider.text());
    }
}
