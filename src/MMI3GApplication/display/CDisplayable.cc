/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CDisplayable.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceDisplayableGetID __asm__("d_09ce2550");
extern const CHBTraceInfo traceDisplayableIsExternalVideo __asm__("d_09ce2640");

DisplayableID CDisplayable::getID() const
{
    CHBTrace trace(&traceDisplayableGetID);
    return m_id;
}

bool CDisplayable::isExternalVideo() const
{
    CHBTrace trace(&traceDisplayableIsExternalVideo);
    bool video = false;
    if (isExternalVideoID(m_id))
        video = true;
    return video;
}

bool CDisplayable::isExternalVideoID(const DisplayableID &id)
{
    int video = id == 25 || id == 17 || id == 26 || id == 32 || id == 27 || id == 29 || id == 30 || id == 31;
    if (video)
        return true;
    return false;
}
