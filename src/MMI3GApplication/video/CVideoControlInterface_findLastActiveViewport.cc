/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CVideoChannel.h"

extern const CHBTraceInfo traceVideoControl __asm__("d_09cdbf90");
extern const char msgFindLastActive[] __asm__("s_095152bc");
extern const char msgNoActiveProcessor[] __asm__("s_095152f0");
extern const char msgNoActivePath[] __asm__("s_09515340");

enum { VIDEO_ANY = 0xff, VIEWPORT_COUNT = 10 };

int viewportSource(unsigned char source, unsigned char viewport) __asm__("FUN_0842700c");

int CVideoControlInterface::findLastActiveViewport(const unsigned char &sink, unsigned char &viewport)
{
    bool found = false;
    CHBTrace trace(&traceVideoControl);
    trace.info(msgFindLastActive, sink);
    int path = 0;
    if (findPath(VIDEO_ANY, sink, path)) {
        unsigned char i = VIEWPORT_COUNT;
        do {
            i--;
            if (viewportSource(m_sources[path], i) != VIDEO_ANY) {
                found = true;
                viewport = i;
            }
        } while (!found && i != 0);
        if (!found)
            trace.info(msgNoActiveProcessor);
    } else {
        trace.info(msgNoActivePath, sink);
    }
    return found;
}
