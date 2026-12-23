/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN18CLwtPoiResultEntryC1ERK12SLwtPositionRK14CISLitLocationiiis=0x08f2684c _ZN18CLwtPoiResultEntryC1ERK12SLwtPositionRK14CISLitLocationPKcS7_iiis=0x08f2426c */
#include "CLwtLitAccess.h"
#include "CLwtPoiDatabase.h"
#include "CLwtPoiSearch.h"
#include "lwtTracing.h"

extern const char badLocation[] __asm__("s_09922dac");
extern const char startFailed[] __asm__("s_09922e18");
extern const char noType[] __asm__("s_09922e50");

int searchLwtLocations(CLwtLitAccess *access, CISLitColumns *columns, int x, int y, CLwtPoiLocationTarget *target) __asm__("FUN_08f098ac");

static inline int isEqual(int first, int second)
{
    return first == second;
}

static inline int isNullLocation(const CISLitLocation *location)
{
    return location->m_block < 0;
}

static inline int isSet(int value)
{
    return value != 0;
}

int CLwtPoiAttributeSearcher::search(CLwtPoiSearchTarget *target)
{
    m_isFound = 0;
    m_isCancelled = 0;
    m_table = getCategoryTable(m_number);
    if (m_table && m_database->openType(m_number, 0)) {
        if (m_database->searchFirst(m_x, m_y, this)) {
            while (!m_isCancelled && m_database->getSearchedDistance() < m_width && !m_isFound && m_database->searchNext(this))
                ;
        }
    }
    return m_isFound;
}

int CLwtPoiAttributeSearcher::addPoi(const char *name, const char *details, int x, int y, int type, int number, CISLitDatabaseIterator *iterator)
{
    int isFound = 0;
    if (isEqual(m_number, type) & isSet(number)) {
        if (getPoiDistance(x, y) < m_width)
            isFound = 1;
    }
    m_isFound = isFound;
    return !isFound && !m_isCancelled;
}

int CLwtPoiGeoSearcher::search(CLwtPoiSearchTarget *target)
{
    m_target = target;
    m_isCancelled = 0;
    m_range = 0;
    m_distance = 0;
    int isFinished = searchLwtLocations(getLwtLitAccess(), &m_columns, m_x, m_y, this);
    if (!isFinished)
        lwtTrace(lwtTraceInfo, badLocation);
    return isFinished;
}

int CLwtPoiGeoSearcher::addLocation(const CISLitLocation &location, int x, int y, short type, short number, int range, CISLitDatabaseIterator *iterator)
{
    if (!m_isCancelled) {
        unsigned distance;
        short direction;
        m_iterator = iterator;
        measure(x, y, &distance, &direction);
        if (!m_width || (int)distance <= m_width) {
            CLwtPoiResultEntry entry(m_entryPosition, location, type, number, distance, direction);
            m_target->addEntry(entry);
        }
    }
    int isContinued = 1;
    if (!m_isCancelled) {
        if (range > m_range) {
            m_range = range;
            m_distance = getScaledDistance(range);
            m_target->setDistance(m_distance);
        }
        if (m_width && m_distance > (unsigned)m_width || m_target->isFull() && m_target->isComplete(m_distance))
            isContinued = 0;
    }
    return isContinued && !m_isCancelled;
}

int CLwtPoiAreaSearcher::search(CLwtPoiSearchTarget *target)
{
    int isFinished = 0;
    m_target = target;
    m_isCancelled = 0;
    if (m_database->openType(m_type, 1)) {
        if (m_database->searchFirst(m_x, m_y, this)) {
            do {
                m_distance = m_database->getSearchedDistance();
                if ((unsigned)m_distance > (unsigned)m_width && (!m_isWide || target->getAmount()))
                    break;
                if (!m_hasCenter && target->isComplete(m_distance))
                    break;
                if (m_isCancelled)
                    break;
                target->setDistance(m_distance);
            } while (m_database->searchNext(this));
            isFinished = 1;
        } else {
            lwtTrace(lwtTraceInfo, startFailed);
        }
    } else {
        lwtTrace(lwtTraceInfo, noType, m_type);
    }
    return isFinished;
}

int CLwtPoiAreaSearcher::addPoi(const char *name, const char *details, int x, int y, int type, int number, CISLitDatabaseIterator *iterator)
{
    if (!m_isCancelled && (!m_number || m_number == number)) {
        unsigned distance;
        short direction;
        measure(x, y, &distance, &direction);
        if ((int)distance < m_width || m_isWide) {
            if (m_hasCenter)
                measureDistance(&m_entryPosition, &m_center, &distance, &direction);
            CLwtPoiResultEntry entry(m_entryPosition, iterator->getLocation(), name, details, type, number, distance, direction);
            entry.m_source = iterator;
            entry.m_elementAmount = (unsigned short)iterator->m_tileAmount;
            entry.m_hasDetails = isNullLocation(&iterator->m_tileStart) ^ 1;
            m_target->addEntry(entry);
        }
    }
    return m_isCancelled ^ 1;
}
