/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CRouteSegmentC1ERK15SRouteSegmentId=0x08213e40 _ZN10CTrailDataC1EPKvt=0x08e9d2bc _ZN11CTrailRouteC1EP10CTrailFile=0x0821688c _ZN11CTrailRouteD1Ev=0x08216904 */
#include "CRouteManager.h"

extern const char textEmpty[] __asm__("s_094193c0");
extern const char textStoreMetaInfo[] __asm__("s_09419ab8");
extern const char textByteCount[] __asm__("s_09419ae0");
extern const char textDeleteStart[] __asm__("s_09419b3c");
extern const char textNoTrail[] __asm__("s_09419b60");

enum { CLEAR_TRAILS = 9 };

int CRouteManager::trailStoreMetaInfo(SRouteSegmentId *target, const STrailMetaInfo &info)
{
    CRouteSegment segment((const SRouteSegmentId &)info);
    CTrailData data(info.m_data, info.m_size);
    segment.print(routeLogInfo, textStoreMetaInfo, textEmpty);
    logMessage(routeLogInfo, textByteCount, (unsigned short)*data.size());
    m_routes.storeTrailInfo(segment, data);
    segment.store(target);
    return 1;
}

int CRouteManager::trailDeleteStart(SRouteSegmentId *target, const SRouteSegmentId &id)
{
    CRouteSegment segment(id);
    segment.print(routeLogInfo, textDeleteStart, textEmpty);
    if (segment.isEmpty()) {
        if (!m_routes.clear(CLEAR_TRAILS))
            logMessage(routeLogWarning, textNoTrail);
        return 1;
    }
    if (m_routes.removeSegment(segment)) {
        segment.store(target);
        return 1;
    }
    logMessage(routeLogWarning, textNoTrail);
    return 0;
}

int CRouteManager::storeTrailName(int id, const STrailName &name, SRouteSegmentId *target)
{
    int isStored = 0;
    CTrailFile *file = trailDirectory()->file(id);
    if (file) {
        CTrailData data(name.m_text, name.m_size);
        if (file->store(data)) {
            isStored = 1;
            CTrailRoute route(file);
            route.segment()->store(target);
        }
    }
    return isStored;
}

int CRouteManager::trailRename(SRouteSegmentId *id, const STrailName &name)
{
    int isStored = 0;
    CRouteSegment segment(*id);
    if (segment.isEmpty()) {
        isStored = storeTrailName(trailDirectory()->nextId(), name, id);
    } else if (segment.type() == SEGMENT_TRAIL) {
        if (segment.trailState() == 1)
            isStored = storeTrailName(segment.trailId(), name, id);
    }
    return isStored;
}
