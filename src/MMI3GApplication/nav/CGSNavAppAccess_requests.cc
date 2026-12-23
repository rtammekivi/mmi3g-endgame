/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CNavStringListC1ERKS_=0x0806c508 _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN15CNavRouteOptionC1ERKS_=0x0833d0b8 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGSNavAppAccess.h"

extern const CHBTraceInfo traceInfo __asm__("d_09d0f9dc");
extern const char muteText[] __asm__("s_098506e8");
extern const char demuteText[] __asm__("s_098506f0");
extern const char guidanceInstructionsFormat[] __asm__("s_098506f8");
extern const char formatSml[] __asm__("s_0985073c");
extern const char setRouteText[] __asm__("s_09850740");
extern const char activeText[] __asm__("s_09850798");
extern const char notActiveText[] __asm__("s_098507a0");
extern const char setRouteOptionsText[] __asm__("s_098507c8");
extern const char setGuidanceFormat[] __asm__("s_098507f8");
extern const char getDestinationsText[] __asm__("s_098508b8");
extern const char getDestinationsInfoText[] __asm__("s_098508d4");
extern const char recentRoutesFormat[] __asm__("s_098508f4");
extern const char statusText[] __asm__("s_09850918");

void CGSNavAppAccess::mute(int isMuted)
{
    CHBTrace trace(&traceInfo);
    trace.info(guidanceInstructionsFormat, isMuted ? muteText : demuteText);
    if (!m_proxy)
        return;
    if (isMuted)
        m_proxy->requestAFA_Mute(0);
    else
        m_proxy->requestAFA_Demute(1);
}

void CGSNavAppAccess::setCurrentRoute(int id)
{
    CHBTrace trace(&traceInfo);
    if (!m_proxy)
        return;
    trace.info(setRouteText);
    m_proxy->requestDM_LastDestinations_Get(this, id);
}

void CGSNavAppAccess::setRouteOptions(const int &criterion)
{
    CHBTrace trace(&traceInfo);
    trace.info(setRouteOptionsText);
    if (!m_proxy)
        return;
    if (m_isGuidanceActive) {
        int state;
        const CNavRoute &route = m_proxy->getRIC_Route(state);
        if (state == 2) {
            CNavRouteOption options(route.at(0).m_option);
            options.setCriterion(criterion);
            m_proxy->requestRG_SetRouteOptions(options);
        }
    } else {
        int state;
        const CNavRouteOption &currentOptions = m_proxy->getRIC_RouteOptions(state);
        if (state == 2) {
            CNavRouteOption options(currentOptions);
            options.setCriterion(criterion);
            m_proxy->requestRI_SetRouteOptions(this, options);
        }
    }
}

void CGSNavAppAccess::setRouteGuidance(int isActive)
{
    CHBTrace trace(&traceInfo);
    if (!m_proxy)
        return;
    trace.info(setGuidanceFormat, isActive ? activeText : notActiveText);
    if (isActive) {
        if (m_isGuidanceActive) {
            int state;
            const CNavRoute &route = m_proxy->getRG_CurrentRoute(state);
            if (state == 2) {
                m_isLocationSet.set(0);
                const CNavLocation &destination = route.at(0).m_details.getDescription();
                if (!(*m_location.location() == destination))
                    m_proxy->requestRI_SetDestination(this, m_destination);
            }
        } else {
            m_proxy->requestRI_StartGuidance(this);
        }
    } else {
        m_proxy->requestRG_Stop();
    }
}

void CGSNavAppAccess::getLastDestinations(const CHBString &path, const CHBString &name, const CHBString &language)
{
    CHBTrace trace(&traceInfo);
    trace.info(getDestinationsText);
    m_name = name;
    m_path = path;
    m_language = language;
    createLastDestinationsFile();
    m_lastDestinationsPath.set(path + name);
}

void CGSNavAppAccess::getLastDestinationsInfo()
{
    CHBTrace trace(&traceInfo);
    trace.info(getDestinationsInfoText);
    trace.info(recentRoutesFormat, m_lastDestinations.count());
    CNavStringList names;
    CNavStringList formats;
    names.clear();
    formats.clear();
    formats.append(formatSml);
    m_lastDestinationsInfo.set(formats, names, m_lastDestinations.count(), statusText);
}
