/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -fno-defer-pop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CVideoChannel.h"

extern const CHBTraceInfo traceVideoControl __asm__("d_09cdbf90");
extern const char msgSwitchVideoPath[] __asm__("s_095161b0");

enum {
    SWITCH_OK,
    SWITCH_NOT_RELEASED = 4,
    SWITCH_DRIVER_ERROR,
    SWITCH_NO_VIEWPORT = 8,
    SWITCH_MODE_KEEP = 2
};

int CVideoControlInterface::switchVideoPath(const unsigned char &source, const unsigned char &sink, const int &mode, const unsigned char &viewport, const int enable, const int request)
{
    CHBTrace trace(&traceVideoControl);
    trace.info(msgSwitchVideoPath, source, sink, mode, viewport, enable, request);
    int found = 0;
    int result = SWITCH_NOT_RELEASED;
    if (enable) {
        unsigned char selected;
        if (mode != SWITCH_MODE_KEEP)
            found = selectViewport(source, sink, selected, 1);
        else
            found = selectViewport(source, sink, selected, 0);
        if (found) {
            result = switchViewport(selected, mode, viewport, request) ? SWITCH_OK : SWITCH_DRIVER_ERROR;
            showViewport(sink, 1, request);
        } else {
            result = SWITCH_NO_VIEWPORT;
        }
    } else {
        if (releaseViewport(source, sink))
            result = SWITCH_OK;
    }
    return result;
}
