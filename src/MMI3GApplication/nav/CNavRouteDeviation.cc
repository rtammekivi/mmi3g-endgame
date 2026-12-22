/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CSNCNavRouteImpl.h"

extern const CHBTraceInfo traceReadDeviation __asm__("d_09a76840");
extern const char textDeviationError[] __asm__("s_094141e4");

enum { REQUEST_RP_DEVIATIONCALCULATE = 0x80000005 };

enum { ERROR_FROM_NAVCORE = 32 };

void CNavRouteDeviation::readRP_DeviationCalculate(const SRouteHandleResult *result, const CHBMessageAddress &client)
{
    CHBTrace trace(&traceReadDeviation);
    if (!result->m_error) {
        unsigned short handle = result->m_handle;
        m_impl->deviationCalculateResult(client, handle);
    } else {
        const unsigned request = REQUEST_RP_DEVIATIONCALCULATE;
        const int code = ERROR_FROM_NAVCORE;
        const int detail = (unsigned char)result->m_error;
        trace.info(textDeviationError, result->m_error);
        m_impl->sendError(client, request, code, detail);
    }
}
