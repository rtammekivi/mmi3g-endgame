/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CGRouteSettingsC1Ev=0x09341720 _ZN12CGRouteEntryC1Ev=0x09341df8 _ZN18CGRouteMarkerEntryC1Ev=0x09342344 */
#include "CGRouteData.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceStateAndEvent __asm__("d_09d8aa9c");
extern const char s_stateAndEvent[] __asm__("s_09a11988");
extern const char *const routeStateNames[] __asm__("d_09a5f720");
extern const char *const routeEventNames[] __asm__("d_09a5f740");

CGRouteEntry::CGRouteEntry() : m_id(0), m_segment(0), m_length(0), m_state(0), m_job(0), m_isDrawn(0)
{
}

void CGRouteData::logStateAndEvent(unsigned event) const
{
    CHBTrace trace(&traceStateAndEvent);
    if (trace.isEnabled(8)) {
        unsigned state = m_state;
        unsigned index = event;
        if (state > 7)
            state = 7;
        if (index > 8)
            index = 8;
        trace.info(s_stateAndEvent, this, routeStateNames[state], routeEventNames[index]);
    }
}

void CGRouteData::redraw()
{
    CGRouteProvider *provider = m_map->m_provider;
    if (provider && m_isVisible)
        provider->redraw();
}

CGRouteMarkerEntry::CGRouteMarkerEntry()
{
}

void CGRouteData::cancelJobs()
{
    if (!m_jobs)
        hbAssertFailed(1314, s_CGRouteData_cpp);
    for (int i = 0; i < m_entries.count(); i++) {
        int job = m_entries.at(i).m_job;
        if (!m_entries.at(i).m_isDrawn && job && m_jobs)
            m_jobs->cancel(job);
    }
}

void CGRouteData::resetDrawn()
{
    for (int i = m_entries.count() - 1; i != -1; i--)
        m_entries.at(i).m_isDrawn = 0;
}

void CGRouteData::clearSelections()
{
    for (int i = 0; i < m_entries.count(); i++)
        m_entries.at(i).m_settings.clearSelection();
    for (int i = 0; i < m_guides.count(); i++)
        m_guides.at(i).m_settings.clearSelection();
}

void CGRouteData::removeUnknownPlaces()
{
    for (int i = m_places.count() - 1; i != -1; i--) {
        if (!isKnown(m_places.at(i), m_entries))
            m_places.remove(i, i);
    }
}
