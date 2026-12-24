/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN12CWayIteratorC1Ev=0x0822a308 _ZN10CMostTrailC1Ev=0x093a10f4 _ZN9CTextLineC1EPKc=0x08e7cbcc _ZN13CHRISegmentIdC1ERK12CSegmentText=0x08214100 __movstrSI12_i4=0x0804d180 memset=0x0804b7cc memcpy=0x08049910 */
#pragma interface
#include "mmiMost.h"

extern "C" void *memset(void *data, int value, unsigned int size);

struct STrailPosition {
    int m_x;
    int m_y;
    int m_heading;
    int m_time;
    int m_16;
    int m_speed;
    int m_flags;
};

class CWayIterator {
public:
    CWayIterator() __asm__("FUN_0822a308");
    CWayIterator &operator++() __asm__("FUN_0822e7fc");
    CWayIterator &operator--() __asm__("FUN_093a1090");
    void stepBack() __asm__("FUN_093a1064");
    const STrailPosition &operator*() __asm__("FUN_0822a34c");
    int operator==(const CWayIterator &other) const __asm__("FUN_0822e81c");
    int operator!=(const CWayIterator &other) const __asm__("FUN_093a10b0");

private:
    int m_handle;
    int m_count;
    char m_way[896];
    short m_segment;
    unsigned int m_index;
    unsigned short m_wayNumber;
    int m_atEnd;
};

class CTrail {
public:
    CWayIterator begin() __asm__("FUN_0820cd38");
    CWayIterator end() __asm__("FUN_0820d23c");
    int count() __asm__("FUN_0820d188");
};

class CTrailDirectory {
public:
    CTrail *trail(int id) __asm__("FUN_0820ca98");
};

CTrailDirectory *trailDirectory() __asm__("FUN_0820c9d8");

class CSegmentText {
public:
    virtual operator const char *() const;
};

class CTextLine : public CSegmentText {
public:
    CTextLine(const char *text);
    virtual operator const char *() const;

private:
    char m_text[256];
    int m_length;
};

class CHRISegmentId {
public:
    CHRISegmentId(const CSegmentText &text);
    int trailId() const __asm__("FUN_081fcfe8");

private:
    int m_values[7];
};

struct SWayPoint {
    int m_time;
    STmcPosition m_position;
    short m_16;
    unsigned short m_speed;
    short m_flags;
};

struct SWayTarget {
    int m_0[7];
    STmcPosition m_position;
    int m_40[10];
};

enum { TRAIL_NEAREST_POINT = 245, TRAIL_REVERSE = 246, UNKNOWN_SPEED = 0xffff, MINIMUM_SPEED = 50, TRAIL_TARGET = 14 };

extern const char s_noTrail[] __asm__("s_09a23d80");
extern const char s_noTrailId[] __asm__("s_09a23dac");
extern const char s_nearestOption[] __asm__("s_09a23dcc");
extern const char s_reverseOption[] __asm__("s_09a23df0");
extern const char s_unknownOption[] __asm__("s_09a23e10");
extern const char s_point[] __asm__("s_09a23e3c");
extern const char s_wayPoint[] __asm__("s_09a23e58");
extern const char s_destination[] __asm__("s_09a23e5c");
extern const char s_base[] __asm__("s_09a23e64");
extern const char s_empty[] __asm__("s_09a23e6c");
extern const char s_noPosition[] __asm__("s_09a23e78");
extern const char s_updateFlags[] __asm__("s_09a23ea0");
extern const char s_noChange[] __asm__("s_09a23ee4");
extern const char s_noPoint[] __asm__("s_09a23f04");
extern const char s_notStored[] __asm__("s_09a23f20");
extern const char s_unknownTrail[] __asm__("s_09a23f60");
extern const char s_noNumber[] __asm__("s_09a23f70");

int allocateWay() __asm__("FUN_08ed0050");
int readWayPoint(int number, int index, SWayPoint *point) __asm__("FUN_08ed0208");
int readWayStart(int number, SWayPoint *point) __asm__("FUN_08ed03c8");
int setWayDestination(int number, const SWayPoint *point) __asm__("FUN_08ed03f0");
int setWayBase(int number, const SWayPoint *point) __asm__("FUN_08ed0414");
int addWayPoint(int number, const SWayPoint *point) __asm__("FUN_08ed0438");
int lastWayPoint(int number) __asm__("FUN_08ed05d0");
int changeWayPoint(int number, int index, const SWayPoint *point) __asm__("FUN_08ed068c");
int clearTarget(int number) __asm__("FUN_08ecb8b0");
int readTarget(int number, SWayTarget *target) __asm__("FUN_08ecb728");
int writeTarget(int number, const SWayTarget *target) __asm__("FUN_08ecb604");
int setTargetType(SWayTarget *target, int type) __asm__("FUN_08ecb9ec");
int convertCoordinates(int from, int x, int y, int to, int *longitude, int *latitude) __asm__("FUN_08e81000");
int initScale(STmcPosition *position) __asm__("FUN_0827c314");
short readCurrentPosition(int *segment, STmcPosition *position, int caller, int timeout) __asm__("FUN_08eabf00");
void getWay(const STmcPosition *from, const STmcPosition *to, int *distance, short *heading) __asm__("FUN_0827c708");
int measureLine(const STmcPosition *from, const STmcPosition *to, const STmcPosition *position) __asm__("FUN_0827cc10");

class CMostTrail {
public:
    CMostTrail();
    int select(const char *segmentId) __asm__("FUN_093a11b4");
    void setOptions(const int *options, int amount) __asm__("FUN_093a1250");
    int importTrail() __asm__("FUN_093a1aa0");

private:
    int isRunning() __asm__("FUN_093a12e0");
    void tracePoint(const char *name, const SWayPoint &point, int number) __asm__("FUN_093a133c");
    int addPoint() __asm__("FUN_093a1380");
    int storeDestination() __asm__("FUN_093a1404");
    void convertPoint(const STrailPosition &source, SWayPoint *target) __asm__("FUN_093a1488");
    void readNext() __asm__("FUN_093a150c");
    int readFirst() __asm__("FUN_093a15e0");
    void findNearestPoint() __asm__("FUN_093a1750");
    int updateFlags() __asm__("FUN_093a18fc");
    int storeTarget() __asm__("FUN_093a19f4");

    int m_isReverse;
    int m_isNearest;
    CTrail *m_trail;
    CWayIterator m_position;
    CWayIterator m_next;
    CWayIterator m_end;
    int m_isFirst;
    int m_isLast;
    int m_number;
    STmcPosition m_current;
    SWayPoint m_point;
    SWayPoint m_previous;
    SWayPoint m_base;
    int m_distance;
    int m_index;
    int m_baseIndex;
};

void CWayIterator::stepBack()
{
    if (m_index) {
        m_segment--;
        m_index--;
        m_atEnd = 0;
    }
}

int CWayIterator::operator!=(const CWayIterator &other) const
{
    return !(m_index == other.m_index && m_wayNumber == other.m_wayNumber) && !(m_atEnd && other.m_atEnd);
}

CMostTrail::CMostTrail()
    : m_isReverse(0), m_isNearest(0), m_trail(0), m_isFirst(1), m_isLast(0), m_number(-1), m_current(tmcNoPosition)
{
    memset(&m_point, 0, sizeof(m_point));
    memset(&m_previous, 0, sizeof(m_previous));
    memset(&m_base, 0, sizeof(m_base));
    m_distance = -1;
    m_index = 0;
    m_baseIndex = 0;
}

int CMostTrail::select(const char *segmentId)
{
    CTextLine line(segmentId);
    CHRISegmentId segment(line);
    int id = segment.trailId();
    if (id) {
        m_trail = trailDirectory()->trail(id);
        if (!m_trail) {
            navTrace(&mostWarning, s_noTrail, id);
            return 0;
        }
        return 1;
    }
    navTrace(&mostWarning, s_noTrailId, segmentId);
    return 0;
}

void CMostTrail::setOptions(const int *options, int amount)
{
    m_isReverse = 0;
    m_isNearest = 0;
    if (!options)
        return;
    for (int i = 0; i < amount; i++) {
        switch (options[i]) {
        case TRAIL_NEAREST_POINT:
            navTrace(&mostInfo, s_nearestOption, i, options[i]);
            m_isNearest = 1;
            break;
        case TRAIL_REVERSE:
            navTrace(&mostInfo, s_reverseOption, i, options[i]);
            m_isReverse = 1;
            break;
        default:
            navTrace(&mostInfo, s_unknownOption, i, options[i]);
            break;
        }
    }
}

void CMostTrail::tracePoint(const char *name, const SWayPoint &point, int number)
{
    if (name)
        navTrace(&mostInfo, s_point, name, number, point.m_time, point.m_position.m_x, point.m_position.m_y,
            (unsigned short)point.m_flags);
}

int CMostTrail::addPoint()
{
    int result = addWayPoint(m_number, &m_point);
    if (result <= 0 || m_index % 20 == 0)
        tracePoint(s_wayPoint, m_point, m_index);
    return result > 0;
}

int CMostTrail::storeDestination()
{
    int result = setWayDestination(m_number, &m_point);
    tracePoint(s_destination, m_point, m_index);
    if (!result) {
        result = setWayBase(m_number, &m_base);
        tracePoint(s_base, m_base, m_baseIndex);
    }
    return result == 0;
}

void CMostTrail::convertPoint(const STrailPosition &source, SWayPoint *target)
{
    target->m_time = source.m_time;
    target->m_flags = source.m_flags;
    target->m_16 = source.m_heading;
    target->m_speed = source.m_speed;
    int isUnknown = target->m_speed == UNKNOWN_SPEED || target->m_speed < MINIMUM_SPEED;
    if (isUnknown)
        target->m_speed = MINIMUM_SPEED;
    target->m_position = tmcNoPosition;
    convertCoordinates(5, source.m_x, source.m_y, 3, &target->m_position.m_x, &target->m_position.m_y);
    initScale(&target->m_position);
}

void CMostTrail::readNext()
{
    m_isFirst = 0;
    if (!m_trail)
        return;
    if (m_isReverse) {
        convertPoint(*m_next, &m_point);
        m_position = m_next;
        --m_next;
        m_index--;
        m_isLast = m_index == 0;
    } else {
        convertPoint(*m_next, &m_point);
        m_position = m_next;
        ++m_next;
        m_index++;
        m_isLast = m_next == m_end;
    }
}

int CMostTrail::readFirst()
{
    int isRead = 1;
    m_isFirst = 1;
    m_index = 0;
    if (m_trail) {
        m_end = m_trail->end();
        CWayIterator begin = m_trail->begin();
        if (begin == m_end) {
            navTrace(&mostWarning, s_empty);
            isRead = 0;
        } else if (m_isReverse) {
            m_index = m_trail->count() - 1;
            m_position = m_end;
            --m_position;
            convertPoint(*m_position, &m_point);
            m_next = m_position;
            --m_next;
            m_isLast = m_index == 0;
        } else {
            m_position = begin;
            convertPoint(*m_position, &m_point);
            m_next = m_position;
            ++m_next;
            m_isLast = m_next == m_end;
        }
    } else {
        isRead = 0;
    }
    return isRead;
}

static inline int isSet(int flags)
{
    return ((unsigned)flags >> 10) & 1;
}

void CMostTrail::findNearestPoint()
{
    if (m_isFirst) {
        m_distance = -1;
        m_current = tmcNoPosition;
        m_base = m_point;
        m_baseIndex = m_index;
        if (m_isNearest) {
            readCurrentPosition(0, &m_current, 0, 50);
            m_previous = m_point;
            if (m_current.m_x || m_current.m_y) {
                short heading = 0;
                getWay(&m_point.m_position, &m_current, &m_distance, &heading);
            } else {
                navTrace(&mostNotice, s_noPosition);
            }
        }
    } else if (m_isNearest && (m_current.m_x || m_current.m_y) && (m_point.m_position.m_x || m_point.m_position.m_y)
        && (isSet(m_point.m_flags) || m_isLast)) {
        int distance = -1;
        if (m_previous.m_position.m_x || m_previous.m_position.m_y) {
            distance = measureLine(&m_previous.m_position, &m_point.m_position, &m_current);
        } else {
            short heading = 0;
            getWay(&m_point.m_position, &m_current, &distance, &heading);
        }
        if (distance != -1 && (distance < m_distance || m_distance == -1)) {
            m_base = m_point;
            m_baseIndex = m_index;
            m_distance = distance;
        }
        m_previous = m_point;
    }
}

int CMostTrail::updateFlags()
{
    SWayPoint point;
    short amount = lastWayPoint(m_number);
    if (amount > 2) {
        amount -= 2;
        if (m_baseIndex >= 0) {
            if (m_baseIndex > amount)
                return 1;
            int count = m_isReverse ? amount - m_baseIndex : m_baseIndex;
            navTrace(&mostInfo, s_updateFlags, count, m_distance, m_baseIndex);
            for (int i = 0; i < count; i++) {
                if (!readWayPoint(m_number, i + 2, &point)) {
                    point.m_flags |= 3;
                    if (changeWayPoint(m_number, i + 2, &point)) {
                        navTrace(&mostWarning, s_noChange, i);
                        return 0;
                    }
                } else {
                    navTrace(&mostWarning, s_noPoint, i);
                    return 0;
                }
            }
        }
    }
    return 1;
}

int CMostTrail::storeTarget()
{
    struct {
        SWayTarget m_target;
        SWayPoint m_start;
    } way;
    int isStored = clearTarget(m_number) == 0;
    if (isStored)
        isStored = readTarget(m_number, &way.m_target) == 0;
    if (isStored)
        isStored = readWayStart(m_number, &way.m_start) == 0;
    if (isStored) {
        way.m_target.m_position = way.m_start.m_position;
        isStored = setTargetType(&way.m_target, TRAIL_TARGET) == 0;
    }
    if (isStored)
        isStored = writeTarget(m_number, &way.m_target) == 0;
    if (!isStored)
        navTrace(&mostWarning, s_notStored, m_number);
    return isStored;
}

int CMostTrail::importTrail()
{
    if (!m_trail) {
        navTrace(&mostWarning, s_unknownTrail);
        return 0;
    }
    int number = allocateWay();
    if (number <= 0) {
        navTrace(&mostWarning, s_noNumber, number);
        return 0;
    }
    m_number = number;
    int isImported = readFirst();
    while (isImported && isRunning()) {
        if (!m_isLast)
            isImported = addPoint();
        if (m_isFirst || m_isNearest)
            findNearestPoint();
        if (m_isLast)
            isImported = storeDestination() && isImported;
        readNext();
    }
    if (isImported) {
        isImported = updateFlags();
        if (isImported)
            isImported = storeTarget();
    }
    return isImported;
}
