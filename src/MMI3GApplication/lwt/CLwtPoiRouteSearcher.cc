/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN18CLwtPoiResultEntryC1ERK12SLwtPositionRK14CISLitLocationiiis=0x08f2684c _ZN18CLwtPoiResultEntryC1ERK12SLwtPositionRK14CISLitLocationPKcS7_iiis=0x08f2426c _ZN17CLwtPoiSearchAreaC1Ev=0x08301d74 _ZN24CLwtPoiRouteSearcherBaseC1EP16CISLitSearchPoolP15CLwtPoiDatabaseP9CRouteWayRK14SLwtPoiRequest=0x08f26ebc _ZN19CLwtPoiSearcherBaseC2Ev=0x08f26dec _ZTV24CLwtPoiRouteSearcherBase=0x09922af4 _ZN14CISLitLocationC1Ev=0x0822c3c6 __movstrSI12_i4=0x0804d180 */
#include "CLwtLitAccess.h"
#include "CLwtPoiDatabase.h"
#include "CLwtPoiRouteSearcher.h"
#include "lwtTracing.h"

struct SWayEnds {
    SLwtPosition m_start;
    int m_12;
    SLwtPosition m_end;
    int m_28[10];
};

int readWayEnds(unsigned way, int isReverse, SWayEnds *ends) __asm__("FUN_082731a4");
int getPointDistance(const SLwtPosition *first, const SLwtPosition *second) __asm__("FUN_0827c6ac");
int getSquareRoot(int value) __asm__("FUN_09382ed8");
int searchLwtLocations(CLwtLitAccess *access, CISLitColumns *columns, int x, int y, CLwtPoiLocationTarget *target) __asm__("FUN_08f098ac");

extern const char noText[] __asm__("d_09922aac");
extern const char noLinkInfo[] __asm__("s_09922b48");

static inline int isNullLocation(const CISLitLocation *location)
{
    return location->m_block < 0;
}

CLwtPoiResultEntry::CLwtPoiResultEntry(const SLwtPosition &position, const CISLitLocation &location, int type, int number, int distance, short direction)
    : m_next(0), m_previous(0)
{
    set(position, location, noText, 0, type, number, distance, direction);
}

CLwtPoiResultEntry::CLwtPoiResultEntry(const SLwtPosition &position, const CISLitLocation &location, const char *name, const char *details, int type, int number,
                                       int distance, short direction)
    : m_next(0), m_previous(0)
{
    set(position, location, name, details, type, number, distance, direction);
}

int CLwtPoiRouteGeoSearcher::addLocation(const CISLitLocation &location, int x, int y, short type, short number, int range, CISLitDatabaseIterator *iterator)
{
    if (!m_searchedArea.contains(x, y) && m_area.contains(x, y) && containsPosition(x, y)) {
        unsigned distance;
        short direction;
        SLwtPosition position = lwtNoPosition;
        position.m_x = x;
        position.m_y = y;
        initScale(&position);
        measureDistance(&position, &m_position, &distance, &direction);
        m_target->addEntry(CLwtPoiResultEntry(position, location, type, number, distance, direction));
    }
    return range <= m_range && !m_isCancelled;
}

int CLwtPoiRouteGeoSearcher::search(CLwtPoiSearchTarget *target)
{
    m_target = target;
    return searchRoute();
}

void CLwtPoiRouteGeoSearcher::searchAreas()
{
    for (unsigned i = 0; i < m_areaAmount; i++) {
        int x = (m_area.m_right + m_area.m_left) / 2;
        int y = (m_area.m_top + m_area.m_bottom) / 2;
        int width = m_area.m_right - x + 1;
        int height = m_area.m_top - y + 1;
        m_range = getSquareRoot(width * width + height * height);
        searchLwtLocations(getLwtLitAccess(), &m_columns, x, y, this);
    }
}

int CLwtPoiRouteSearcher::addPoi(const char *name, const char *details, int x, int y, int type, int number, CISLitDatabaseIterator *iterator)
{
    if (!m_lastArea.contains(x, y) && iterator) {
        SLwtPosition position = lwtNoPosition;
        unsigned distance;
        short direction;
        position.m_x = x;
        position.m_y = y;
        initScale(&position);
        measureDistance(&position, &m_position, &distance, &direction);
        CLwtPoiResultEntry entry(position, iterator->getLocation(), name, 0, type, number, distance, direction);
        entry.m_source = iterator;
        entry.m_elementAmount = (unsigned short)iterator->m_tileAmount;
        entry.m_hasDetails = isNullLocation(&iterator->m_tileStart) ^ 1;
        m_target->addEntry(entry);
    }
    return m_isCancelled ^ 1;
}

int CLwtPoiRouteSearcher::search(CLwtPoiSearchTarget *target)
{
    int isFinished = 0;
    m_target = target;
    if (m_database->openType(m_number, 0))
        isFinished = searchRoute();
    return isFinished;
}

CLwtPoiRouteSearcherBase::CLwtPoiRouteSearcherBase(CISLitSearchPool *pool, CLwtPoiDatabase *database, CRouteWay *way, const SLwtPoiRequest &request)
    : m_pool(pool), m_database(database), m_target(0), m_way(way), m_width(request.m_width), m_length(request.m_length), m_distance(0),
      m_maximum(request.m_maximum), m_isFailed(0), m_linkLength(0), m_areaAmount(0), m_range(0), m_finishedAmount(0), m_isCancelled(0)
{
    m_position.m_x = request.getX();
    m_position.m_y = request.getY();
    initScale(&m_position);
}

int CLwtPoiRouteSearcherBase::containsPosition(int x, int y) const
{
    int isContained = 0;
    for (unsigned short i = 0; !isContained && i < m_areaAmount; i++)
        isContained = m_areas[i].contains(x, y);
    return isContained;
}

int CLwtPoiRouteSearcherBase::readLink(unsigned link)
{
    SWayEnds ends;
    if (!readWayEnds(link & ~0x8001u, link & 1, &ends)) {
        m_linkEnd = ends.m_end;
        m_linkLength = getPointDistance(&ends.m_start, &ends.m_end);
        return 1;
    }
    lwtTrace(lwtTraceInfo, noLinkInfo, link);
    m_isFailed = 1;
    return 0;
}
