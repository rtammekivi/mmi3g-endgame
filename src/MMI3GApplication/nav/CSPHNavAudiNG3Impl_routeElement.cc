/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN13CRoadInfoListC1ERK13CRoadInfoData=0x083387bc _ZN13CRoadInfoListD1Ev=0x08336e20 */
#include "CSPHNavAudiNG3Impl.h"

extern const CHBTraceInfo traceRouteUpdate __asm__("d_09ce093c");
extern const char noText[] __asm__("d_09564c30");
extern const char s_intersectionFound[] __asm__("s_09564f10");
extern const char s_ampersand[] __asm__("s_09564f5c");
extern const char s_streetName[] __asm__("s_09564f60");
extern const char s_startEta[] __asm__("s_09564fbc");

void CSPHNavAudiNG3Impl::buildRouteListElement(CRouteListElement &element, const CRouteCostSection &section,
                                               int hasIntersection)
{
    CHBTrace trace(&traceRouteUpdate);
    CRoadInfoList roads(section.roads());
    roads.sort();
    element.m_startDistance = section.m_distance;
    element.m_endDistance = section.m_72;
    element.m_startEta = section.m_time;
    element.m_hasInterchange = 0;
    element.m_name = noText;
    int isIntersection = 0;
    for (int i = 0; i < roads.count(); i++) {
        if (roads.at(i).kind() == 0) {
            if (roads.at(i).junctionType() == 2)
                isIntersection = 1;
            if (roads.at(i).hasAttribute(12290))
                element.m_hasInterchange = 1;
        }
    }
    if (hasIntersection && !section.m_intersection.isEmpty()) {
        if (trace.isEnabled(64))
            trace.debug(s_intersectionFound, section.m_intersection.c_str());
        element.m_name = section.m_intersection;
        CHBStringIterator separator = element.m_name.find(CHBString(s_ampersand));
        if (separator != element.m_name.end()) {
            separator++;
            element.m_name = element.m_name.mid(separator);
        }
    }
    if (element.m_name.isEmpty()) {
        for (int i = 0; i < roads.count(); i++) {
            if (roads.at(i).kind() == 0) {
                element.m_name = roads.at(i).name(9);
                if (element.m_name.isEmpty())
                    element.m_name = roads.at(i).number();
                if (!element.m_name.isEmpty()) {
                    if (!hasIntersection)
                        break;
                    if (isIntersection)
                        break;
                }
            }
        }
    }
    if (trace.isEnabled(64))
        trace.debug(s_streetName, element.m_name.c_str(), element.m_startDistance, element.m_endDistance);
    if (trace.isEnabled(64))
        trace.debug(s_startEta, element.m_startEta, element.m_hasInterchange);
}
