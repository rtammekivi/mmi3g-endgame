/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CNavIntersectionsC1Ei=0x08dab764 _ZN17CNavIntersectionsD1Ev=0x080fe54c _ZN22CGNavAppManeuverListSMC2EP12CGNavAppImplRK9CHBStringiiiiiii=0x08dac740 _ZN22CGNavAppManeuverListSMD2Ev=0x08dac674 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZN23CGNavAppMajorRoadListSMD1Ev=0x08dabc98 _ZN23CGNavAppMajorRoadListSMD0Ev=0x08dabccc _ZTV23CGNavAppMajorRoadListSM=0x0984e4ac _ZN23CGNavAppMajorRoadListSMC1EP12CGNavAppImpliiiiii=0x08dabbc8 */
#include "CGNavAppManeuverListSM.h"

extern const CHBTraceInfo traceInfo __asm__("d_09d0f988");
extern const char listName[] __asm__("s_0984e504");
extern const char createdText[] __asm__("s_0984e514");
extern const char populateFormat[] __asm__("s_0984e550");

CGNavAppMajorRoadListSM::CGNavAppMajorRoadListSM(CGNavAppImpl *ctrl, int minSegments, int maxSegments, int minDistance,
    int maxDistance, int isListShrunk, int isEnabled)
    : CGNavAppManeuverListSM(ctrl, listName, 64, minSegments, maxSegments, minDistance, maxDistance, isListShrunk, isEnabled)
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(64))
        trace.debug(createdText);
}

CGNavAppMajorRoadListSM::~CGNavAppMajorRoadListSM()
{
}

void CGNavAppMajorRoadListSM::populateList(const CNavIntersections &list, int startIndex)
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(64))
        trace.debug(populateFormat, startIndex);
    CNavIntersections entries(list.count() - startIndex);
    for (int i = startIndex; i < list.count(); i++)
        entries.append(list.at(i));
    m_ctrl->setRG_MajorRoadList(reinterpret_cast<const CGNavAppRouteEventList &>(entries));
}
