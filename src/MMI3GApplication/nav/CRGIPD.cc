/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc strlen=0x0804cc08 __movstrSI12_i4=0x0804d180 _ZN10CRGIPDLockC1EP6CRGIPD=0x0829a450 _ZN10CRGIPDLockD1Ev=0x0829a46c _ZN9CNavPointC1ERK9SNavPoint=0x082c30bc _ZN8CNavLineC1ERK9SNavPointS2_=0x082c3034 _ZN9CNavPointC1Ev=0x082c30d4 _ZN8CRGMutexC1Ev=0x0829a228 _ZN13CRGIPDMonitorC1EP6CRGIPD=0x082cc6e4 memcpy=0x08049910 */
#include "CRGIPD.h"
#include "CRGRouteList.h"
#include "rgTrace.h"

extern "C" void *memcpy(void *d, const void *s, unsigned int n);
extern "C" int sscanf(const char *s, const char *format, ...) __asm__("FUN_08e856e8");
extern "C" unsigned int strlen(const char *s);

extern SMatchMessage lastMatch __asm__("d_09cafe6c");
extern const char s_newExit[] __asm__("s_0945cd3c");
extern const char s_ignoreExit[] __asm__("s_0945cd60");
extern const char s_waitOff[] __asm__("s_0945c850");
extern const char s_waitOn[] __asm__("s_0945c864");
extern const char s_waitIsOn[] __asm__("s_0945c878");
extern const char s_waitIsOff[] __asm__("s_0945c88c");
extern const char s_simulate[] __asm__("s_0945cbb0");
extern const char s_simulateTwid[] __asm__("s_0945cbcc");
extern const char s_simulateTwidError[] __asm__("s_0945cbdc");
extern const char s_init[] __asm__("s_0945cc18");
extern const char s_selectTwid[] __asm__("s_0945c830");
extern const char s_sameTwid[] __asm__("s_0945c844");
extern const char s_demoOff[] __asm__("s_0945c8a4");
extern const char s_demoOn[] __asm__("s_0945c8c0");
extern const char s_number[] __asm__("s_0945c8dc");
extern const char s_demoIsOn[] __asm__("s_0945c8e0");
extern const char s_demoIsOff[] __asm__("s_0945c8f8");
extern const char s_samePoint[] __asm__("s_0945c95c");
extern const char s_otherPoint[] __asm__("s_0945c990");
extern const char s_noTwid[] __asm__("s_0945c9c8");
extern const char s_wrongTwid[] __asm__("s_0945c9e0");
extern const char s_noPosition[] __asm__("s_0945c9f8");
extern const char s_databaseChanged[] __asm__("s_0945ca18");
extern const char s_twidsFound[] __asm__("s_0945ca68");
extern const char s_noPoint[] __asm__("s_0945caa4");
extern const SNavPoint noPoint __asm__("d_0943586c");
extern const SNavPoint destination __asm__("d_09cb88dc");
extern int simulationDatabase __asm__("d_09a32d44");

class CNavLine {
public:
    CNavLine(const SNavPoint &start, const SNavPoint &end);

    void interpolate(int length, int distance, CNavPoint *point) __asm__("FUN_082c3050");

    int m_0[6];
};

int isNoPoint(const SNavPoint *point) __asm__("FUN_082990e0");
int isSamePoint(const SNavPoint *first, const SNavPoint *second) __asm__("FUN_082c3078");
int findTwids(const SNavPoint *point, int radius, int limit, int *twids, int count, int flags) __asm__("FUN_08ed489c");
CRGRouteList *routeList() __asm__("FUN_0829908c");
void readWay(const SNavPoint *point, short *heading, int *distance) __asm__("FUN_082a21fc");

void CRGIPDExit::setExit(const SNavPoint *position)
{
    if (hasPoint(&m_exit)) {
        m_exit = *position;
        rgTrace(&traceInfo, s_newExit, m_exit.m_x, m_exit.m_y);
    } else {
        rgTrace(&traceInfo, s_ignoreExit, position->m_x, position->m_y);
    }
}

const char *CRGIPD::setCorridorWait(const char *command)
{
    if (!command)
        return 0;
    int length = strlen(command);
    if (length > 0) {
        switch (command[length - 1]) {
        case '0':
            m_corridorWait = 0;
            return s_waitOff;
        case '1':
            m_corridorWait = 1;
            return s_waitOn;
        }
    }
    return m_corridorWait ? s_waitIsOn : s_waitIsOff;
}

void CRGIPD::simulateMove(int distance, short heading)
{
    if (m_running && m_mode == 2) {
        CRGIPDLock lock(this);
        CNavPoint position(m_message.m_position);
        position.move(distance, heading);
        m_message.m_position = position;
        m_match.m_position = m_message.m_position;
        m_message.m_counter++;
        m_match.m_heading = heading;
        lastMatch.m_position = m_message.m_position;
        lastMatch.m_heading = heading;
        lastMatch.m_quality = m_match.m_quality;
    }
}

void CRGIPD::simulateStart(const SNavPoint *position)
{
    if (m_mode != 2) {
        rgTrace(&traceDebug, s_simulate, position->m_x, position->m_y);
        m_mode = 2;
        if (position->m_x || position->m_y) {
            CRGIPDLock lock(this);
            m_message.m_source = 8;
            m_message.m_position = *position;
            m_message.m_count = 0;
            m_match.m_type = 3;
            m_match.m_position = *position;
            lastMatch.m_type = 3;
            lastMatch.m_position = *position;
        }
    }
}

void CRGIPD::initMatch()
{
    CRGIPDLock lock(this);
    memset(&m_match, 0, sizeof(m_match));
    m_match.m_type = 4;
    m_match.m_speed = m_speed;
    m_match.m_quality = 35;
}

void CRGIPD::initPosition()
{
    CRGIPDLock lock(this);
    memset(&m_message, 0, sizeof(m_message));
    m_message.m_kind = 4;
    m_message.m_source = 6;
    m_message.m_quality = 12;
    m_message.m_accuracy = 0x400;
    m_message.m_speed = m_speed;
    m_message.m_count = 1;
    m_message.m_valid = 1;
    m_message.m_candidates[0].m_isAvailable = 1;
}

int lockInit(CRGMutex *mutex) __asm__("FUN_08e88e3c");

CRGMutex::CRGMutex()
{
    m_state = 0;
    lockInit(this);
}

CRGIPD::CRGIPD()
    : m_8(0), m_mode(0), m_running(0), m_twid(0), m_dataVersion(-1), m_isDemoDone(0), m_corridorWait(0), m_isReady(1),
      m_speed(0), m_pause(0), m_lookahead(0), m_monitor(0), m_activeMonitor(0)
{
    memset(&m_message, 0, sizeof(m_message));
    memset(&m_match, 0, sizeof(m_match));
    memset(&m_position, 0, sizeof(m_position));
    m_demo.init();
    m_way.init();
    m_ends.init();
    m_period.m_maximum = 10000;
    m_period.m_percent = 100;
    m_period.m_minimum = 1;
    m_monitor = new CRGIPDMonitor(this);
    resetMonitor();
}

void CRGWayPosition::init()
{
    m_point = CNavPoint();
    m_heading = 0;
    m_distance = 0;
    m_travelled = 0;
}

void SWayEnds::init()
{
    m_heading = 0;
    m_end = noPoint;
    m_length = 0;
    m_start = noPoint;
    m_index = 0;
}

void CRGIPD::selectTwid(const char *caller, int force)
{
    if (!(m_message.m_candidates[0].m_direction == 1 ? m_twid == (m_message.m_candidates[0].m_twid | 1) : m_twid == m_message.m_candidates[0].m_twid))
        force = 1;
    if (force) {
        rgTrace(&traceDebug, s_selectTwid, caller, m_message.m_candidates[0].m_twid, m_message.m_candidates[0].m_direction, m_message.m_candidates[0].m_offset);
        m_twid = m_message.m_candidates[0].m_direction == 1 ? m_message.m_candidates[0].m_twid | 1 : m_message.m_candidates[0].m_twid;
    } else {
        rgTrace(&traceDebug, s_sameTwid, caller, m_message.m_candidates[0].m_offset);
    }
}

const char *CRGIPD::setDemo(const char *command)
{
    if (!command)
        return 0;
    int length = strlen(command);
    if (length > 4) {
        if (length == 5) {
            switch (command[4]) {
            case '0':
                m_demo.m_isOn = 0;
                m_demo.m_count = 0;
                m_demo.m_limit = 0;
                m_demo.m_length = 5;
                m_isDemoDone = 0;
                return s_demoOff;
            case '1':
                m_demo.m_isOn = 1;
                m_demo.m_count = 0;
                m_demo.m_limit = 0x7fffffff;
                m_demo.m_length = 5;
                m_isDemoDone = 0;
                return s_demoOn;
            }
        } else if (length > 5) {
            m_demo.m_isOn = 1;
            m_demo.m_count = 0;
            m_demo.m_limit = 0x7fffffff;
            if (sscanf(command + 5, s_number, &m_demo.m_length) != 1)
                m_demo.m_length = 5;
            m_isDemoDone = 0;
            return s_demoOn;
        }
    }
    return m_demo.m_isOn ? s_demoIsOn : s_demoIsOff;
}

void CRGIPD::startVehicle(int offset)
{
    m_message.m_candidates[0].m_offset = offset;
    CNavPoint start(m_ends.m_end);
    start.move(-m_message.m_candidates[0].m_offset, m_ends.m_heading);
    m_message.m_position = start;
    m_match.m_position = m_message.m_position;
    if (isRouteActive() && isSameRoute()) {
        CNavPoint end;
        CNavPoint current(m_match.m_position);
        int hasEnd = routeList()->readPosition(&end) != -1;
        if (hasEnd && isSamePoint(&current, &end)) {
            rgTrace(&traceDebug, s_samePoint, current.m_x, current.m_y, end.m_x, end.m_y);
        } else {
            rgTrace(&traceDebug, s_otherPoint, current.m_x, current.m_y, end.m_x, end.m_y);
            m_match.m_position = end;
            m_message.m_position = end;
        }
        m_way.m_point = end;
        m_way.m_travelled = 0;
        readWay(&end, &m_way.m_heading, &m_way.m_distance);
    }
}

int CRGIPD::startAt(int twid)
{
    m_message.m_candidates[0].m_twid = twid & 0xffff7ffe;
    m_message.m_candidates[0].m_direction = twid & 1;
    m_match.m_twid = twid;
    if (!twid) {
        rgTrace(&traceInfo, s_noTwid);
        return 0;
    }
    if (!(twid & 0x7ffe)) {
        rgTrace(&traceInfo, s_wrongTwid);
        return 0;
    }
    SSegmentPosition position;
    if ((m_position.m_part.m_direction == 1 ? twid == (m_position.m_part.m_twid | 1) : twid == m_position.m_part.m_twid)
        && m_dataVersion == dataVersion()) {
        memcpy(&position, &m_position, sizeof(position));
    } else {
        if (readPosition(twid, &position)) {
            rgTrace(&traceDebug, s_noPosition);
            return 0;
        }
        memcpy(&m_position, &position, sizeof(m_position));
        m_dataVersion = dataVersion();
    }
    m_ends.m_heading = position.m_part.m_heading;
    m_ends.m_end = position.m_part.m_end;
    m_ends.m_length = position.m_part.m_length;
    m_ends.m_start = position.m_start;
    traceStart();
    m_match.m_heading = m_ends.m_heading;
    m_message.m_heading = m_ends.m_heading;
    startVehicle(position.m_part.m_length - 1);
    return 1;
}

void CRGIPD::findStart(int database, const SNavPoint *position)
{
    int twid;
    if (database != databaseId())
        rgTrace(&traceInfo, s_databaseChanged, database, databaseId());
    if (!isNoPoint(position)) {
        int count = findTwids(position, 0x40000, 100, &twid, 1, 0);
        rgTrace(&traceInfo, s_twidsFound, count, twid & 0xffff7ffe, twid & 1, position->m_x, position->m_y, 0x40000);
        if (count > 0)
            startAt(twid);
    } else {
        rgTrace(&traceInfo, s_noPoint);
    }
}

void CRGIPD::simulateStep()
{
    if (m_running && m_mode == 2) {
        int distance = ++m_way.m_travelled * 20;
        if (distance > m_way.m_distance && distance - m_way.m_distance <= 19)
            distance = m_way.m_distance;
        if (distance <= m_way.m_distance) {
            CNavPoint position;
            CNavPoint end(destination);
            CNavLine line(m_way.m_point, end);
            line.interpolate(m_way.m_distance, m_way.m_distance - distance, &position);
            m_speed += 50;
            CRGIPDLock lock(this);
            m_message.m_position = position;
            m_message.m_heading = m_way.m_heading;
            m_message.m_distance += 20;
            m_message.m_counter++;
            m_message.m_40 += 20;
            m_message.m_speed = m_speed;
            m_match.m_position = position;
            m_match.m_heading = m_way.m_heading;
            m_match.m_speed = m_speed;
            lastMatch.m_position = position;
            lastMatch.m_heading = m_way.m_heading;
            lastMatch.m_speed = m_speed;
        }
    }
}

void CRGIPD::simulateStart(int twid)
{
    rgTrace(&traceInfo, s_simulateTwid, twid);
    m_mode = 0;
    CNavPoint position(m_match.m_position);
    m_isDemoDone = 0;
    m_speed = 0;
    initPosition();
    initMatch();
    m_demo.m_count = 0;
    m_demo.m_limit = 0x7fffffff;
    m_way.init();
    m_ends.init();
    int isStarted;
    {
        CRGIPDLock lock(this);
        isStarted = startAt(twid);
    }
    if (!(isStarted && simulationDatabase == databaseId())) {
        if (!isStarted)
            rgTrace(&traceInfo, s_simulateTwidError, twid);
        findStart(simulationDatabase, &position);
        simulationDatabase = databaseId();
    }
    m_pause = 2;
    memset(&m_position, 0, sizeof(m_position));
    m_dataVersion = -1;
    m_twid = 0;
    m_running = 1;
    selectTwid(s_init, 1);
}
