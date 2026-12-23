/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CNavIntersectionsC1Ei=0x08dab764 _ZN17CNavIntersectionsD1Ev=0x080fe54c _ZN22CGNavAppManeuverListSMC2EP12CGNavAppImplRK9CHBStringiiiiiii=0x08dac740 _ZN22CGNavAppManeuverListSMD2Ev=0x08dac674 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZN26CGNavAppMotorwayExitListSMD1Ev=0x08daba04 _ZN26CGNavAppMotorwayExitListSMD0Ev=0x08daba38 _ZTV26CGNavAppMotorwayExitListSM=0x0984e394 _ZN26CGNavAppMotorwayExitListSMC1EP12CGNavAppImpliiiiii=0x08dab934 */
#include "CGNavAppManeuverListSM.h"

extern const CHBTraceInfo traceInfo __asm__("d_09d0f97c");
extern const char listName[] __asm__("s_0984e3ec");
extern const char createdText[] __asm__("s_0984e400");
extern const char populateFormat[] __asm__("s_0984e444");

CGNavAppMotorwayExitListSM::CGNavAppMotorwayExitListSM(CGNavAppImpl *ctrl, int minSegments, int maxSegments, int minDistance,
    int maxDistance, int isListShrunk, int isEnabled)
    : CGNavAppManeuverListSM(ctrl, listName, 70, minSegments, maxSegments, minDistance, maxDistance, isListShrunk, isEnabled)
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(64))
        trace.debug(createdText);
}

CGNavAppMotorwayExitListSM::~CGNavAppMotorwayExitListSM()
{
}

void CGNavAppMotorwayExitListSM::populateList(const CNavIntersections &list, int startIndex)
{
    CHBTrace trace(&traceInfo);
    if (trace.isEnabled(64))
        trace.debug(populateFormat, startIndex);
    CNavIntersections entries(list.count() - startIndex);
    for (int i = startIndex; i < list.count(); i++)
        entries.append(list.at(i));
    m_ctrl->setRG_MotorwayExitList(reinterpret_cast<const CGNavAppRouteEventList &>(entries));
}
