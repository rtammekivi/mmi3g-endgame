/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c d_09a31390=0x09a31390 */
#include "CHBTrace.h"
#include "CGMmeExploreImpl.h"

extern const CHBTraceInfo traceBrowseEvent __asm__("d_09cdae40");
extern const char msgBrowseEvent[] __asm__("s_09502e14");

const char *browseEventName(int event) __asm__("FUN_08f7579c");

void CGMmeExploreStub::browseEvent(const int &event, const unsigned long long &bid)
{
    CHBTrace trace(&traceBrowseEvent);
    trace.info(msgBrowseEvent, m_name.c_str(), browseEventName(event), bid);
    onBrowseEvent(event, bid);
}
