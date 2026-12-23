/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CNavIntersectionsC1Ei=0x08dab764 _ZN17CNavIntersectionsD1Ev=0x080fe54c _ZN22CGNavAppManeuverListSMC2EP12CGNavAppImplRK9CHBStringiiiiiii=0x08dac740 _ZN22CGNavAppManeuverListSMD2Ev=0x08dac674 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZN20CGNavAppPoiOnRouteSMD1Ev=0x08dab6fc _ZN20CGNavAppPoiOnRouteSMD0Ev=0x08dab730 _ZTV20CGNavAppPoiOnRouteSM=0x0984e288 _ZN20CGNavAppPoiOnRouteSMC1EP12CGNavAppImpliiiiii=0x08dab62c */
#include "CGNavAppManeuverListSM.h"

extern const CHBTraceInfo traceInfo __asm__("d_09d0f970");
extern const char listName[] __asm__("s_0984e2e0");
extern const char createdText[] __asm__("s_0984e2f0");
extern const char populateFormat[] __asm__("s_0984e32c");

CGNavAppPoiOnRouteSM::CGNavAppPoiOnRouteSM(CGNavAppImpl *ctrl, int minSegments, int maxSegments, int minDistance,
    int maxDistance, int isListShrunk, int isEnabled)
    : CGNavAppManeuverListSM(ctrl, listName, 69, minSegments, maxSegments, minDistance, maxDistance, isListShrunk, isEnabled)
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(64))
        trace.debug(createdText);
}

CGNavAppPoiOnRouteSM::~CGNavAppPoiOnRouteSM()
{
}

void CGNavAppPoiOnRouteSM::populateList(const CNavIntersections &list, int startIndex)
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(64))
        trace.debug(populateFormat, startIndex);
    CNavIntersections entries(list.count() - startIndex);
    for (int i = startIndex; i < list.count(); i++)
        entries.append(list.at(i));
    m_ctrl->setRG_POIOnRouteList(reinterpret_cast<const CGNavAppPoiSegmentList &>(entries));
}
