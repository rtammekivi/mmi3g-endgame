/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN20CGMapObjectSelectionC1Ev=0x08d32a78 _ZN16CGMapNameHitListD1Ev=0x081117ac _ZN20CGMapSelectionLookupC1ERK20CGMapObjectSelectionP22CGMapSelectionListeneri=0x09288790 */
#define MAPNAME_FILE "s_099fe8b0"
#include "CGMapNameHit.h"
#include "CGMapNameIcon.h"
#include "CGMapNameManager.h"

class CGMapStyleHandler {
public:
    unsigned maximumCount(int category) const { return m_maximumCounts[category]; }

    int m_0[386];
    unsigned m_maximumCounts[13];
};

class CGMapSelectionLookup {
public:
    CGMapSelectionLookup(const CGMapObjectSelection &selection, CGMapSelectionListener *listener, int request);

private:
    CGMapObjectSelection m_selection;
    SGMapSelectionId m_id;
};

extern const CHBTraceInfo traceFindPositions __asm__("d_09d85b44");
extern const CHBTraceInfo traceRequestPOIStringForInfo __asm__("d_09d85b14");
extern const char s_099ff394[] __asm__("s_099ff394");
extern const char s_099ff03c[] __asm__("s_099ff03c");
extern const char s_099fee58[] __asm__("s_099fee58");

int CGMapNameManager::isLandmarkAllowed(int x, int y)
{
    int allowed = 1;
    if (m_modes[4] == 1 || m_names[4].shownCount() >= m_styles->maximumCount(4)) {
        unsigned count = 0;
        for (CGMapNameIcon *name = (CGMapNameIcon *)m_names[4].m_first; name; name = (CGMapNameIcon *)name->m_next) {
            if (name->isShown()) {
                int minX = x - m_landmarkSpacing.m_x;
                int maxX = x + m_landmarkSpacing.m_x;
                int minY = y - m_landmarkSpacing.m_y;
                int maxY = y + m_landmarkSpacing.m_y;
                if (name->geoPosition().m_x < maxX && name->geoPosition().m_x > minX
                    && name->geoPosition().m_y < maxY && name->geoPosition().m_y > minY) {
                    count++;
                    if (count >= m_styles->maximumCount(4)) {
                        allowed = 0;
                        break;
                    }
                }
            }
        }
    }
    return allowed;
}

int CGMapNameManager::isBelowLimit(const CGMapNameRect &area, int category, unsigned limit)
{
    unsigned count = 0;
    if (!limit)
        limit = m_styles->m_maximumCounts[category];
    if (m_names[category].m_shownCount >= limit) {
        for (CGMapName *name = m_names[category].m_first; name; name = name->m_next) {
            if (name->isShown() && name->overlaps(0, area)) {
                count++;
                if (count >= limit)
                    break;
            }
        }
    }
    return count < limit;
}

int CGMapNameManager::step(CGMapNameContext *view)
{
    CHBTrace trace(&traceFindPositions);
    trace.info(s_099ff394, m_priority, m_subStep);
    if (findPositions(view))
        m_subStep++;
    if (m_subStep > 3) {
        m_subStep = 0;
        m_priority--;
        if (m_priority < 0) {
            m_isFinished = 1;
            finishPositions(view);
        }
    }
    if (m_redrawSteps)
        m_redrawSteps--;
    return m_isFinished != 1;
}

void CGMapNameManager::selectArea(CGMapObjectSelection &selection, CGMapSelectionListener *listener, int request)
{
    CHBTrace trace(&traceRequestPOIStringForInfo);
    if (selection.m_kind == 5)
        hbAssertFailed(4288, mapNameFile);
    trace.info(s_099ff03c, selection.m_kind, selection.m_poiIndex, selection.m_hits.count());
    trace.info(s_099fee58, m_isLookupActive);
    startLookup(new CGMapSelectionLookup(selection, listener, request));
}

void CGMapNameManager::insertArea(CGMapProjection *projection, CGMapSelectionListener *listener, CGMapNameContext *view, int request,
                                  const SGMapNamePoint &position, const SGMapNameSize &size, CGMapViewSurface *surface, int color, int style)
{
    CGMapObjectSelection selection;
    selection.m_language = m_language;
    collectArea(projection, view, selection, position, size, *surface, color, style);
    selection.m_kind = 2;
    if (style)
        selectArea(selection, listener, request);
    else
        respond(selection, listener, request);
}
