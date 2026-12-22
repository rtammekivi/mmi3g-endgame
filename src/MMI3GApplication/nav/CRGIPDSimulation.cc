/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 _ZN13CGuidanceLockC1EP14SGuidanceState=0x082c1e9e _ZN13CGuidanceLockD1Ev=0x082c1eae */
#include "CRGIPD.h"
#include "CRGRouteList.h"
#include "guidanceLock.h"
#include "rgTrace.h"

extern "C" void *memcpy(void *d, const void *s, unsigned int n);

struct SGuidanceState {
    int m_status;
};

struct SGuidanceData {
    int m_0;
    const void *m_maneuver;
};

extern SGuidanceState guidanceState __asm__("d_09cb8888");
extern SGuidanceData guidanceData __asm__("d_09cc74e0");
extern int currentDistance __asm__("d_09cafe54");

extern const char s_adjustSpeed[] __asm__("s_0945cae4");
extern const char s_waiting[] __asm__("s_0945cb10");
extern const char s_waitEnd[] __asm__("s_0945cb18");
extern const char s_stop[] __asm__("s_0945cb24");
extern const char s_pause[] __asm__("s_0945cb2c");
extern const char s_advance[] __asm__("s_0945cb34");
extern const char s_noRoute[] __asm__("s_0945cb3c");
extern const char s_arrived[] __asm__("s_0945cb4c");
extern const char s_routeEnd[] __asm__("s_0945cb68");
extern const char s_error[] __asm__("s_0945cb80");
extern const char s_deviation[] __asm__("s_0945cb88");
extern const char s_nextSegment[] __asm__("s_0945cb9c");
extern const char s_atEnd[] __asm__("s_0945cba4");

int optimizerState() __asm__("FUN_0829d5f4");
int isRouteStart(CRGIPD *ipd) __asm__("FUN_08299b04");
CRGRouteList *routeList() __asm__("FUN_0829908c");
int routeNumber(CRGRouteList *list) __asm__("FUN_08297408");
int hasStreetName(const void *maneuver) __asm__("FUN_0821e930");
void waitTicks(int ticks) __asm__("FUN_082ad030");
void readTwid(CRGRouteList *list, short index, int *twid, signed char *direction) __asm__("FUN_08298a90");
int isDatabaseReady(int part) __asm__("FUN_08ed200c");
int isRouteUsable(CRGRouteList *list) __asm__("FUN_082976c0");
int isRouteStarted() __asm__("FUN_082b434c");
int isNoPoint(const SNavPoint *point) __asm__("FUN_082990e0");

static inline int areBoth(int first, int second)
{
    return first & second;
}

int CRGIPD::adjustSpeed()
{
    int period = 35;
    m_lookahead = 0;
    if (optimizerState() > 5) {
        if (isRouteStart(this)) {
            int rest = currentDistance - routeNumber(routeList());
            period = 8;
            if (period > rest)
                period = rest;
            rgTrace(&traceDebug, s_adjustSpeed, currentDistance, routeNumber(routeList()));
        } else if (hasStreetName(guidanceData.m_maneuver)) {
            if (m_activeMonitor)
                m_activeMonitor->adjust(&period);
            if (period > 20)
                period = 20;
            int maximum = m_period.m_maximum;
            if (maximum >= m_period.m_minimum && m_period.m_percent > 0) {
                int adjusted = period * m_period.m_percent / 100;
                period = adjusted;
                if (adjusted < m_period.m_minimum)
                    period = m_period.m_minimum;
                if (period > maximum)
                    period = maximum;
            }
            int percent = m_period.m_percent;
            if (!percent && optimizerState() == 12)
                period = percent;
        }
    }
    return period;
}

int CRGIPD::waitForRoute()
{
    if (m_demo.m_isOn && m_demo.m_count > m_demo.m_length) {
        selectTwid(s_waiting, 0);
        if (optimizerState() == 1 && m_demo.m_count < m_demo.m_length + 5) {
            m_demo.m_count = m_demo.m_length + 5;
            return 1;
        }
        m_demo.m_count++;
        if (m_demo.m_count > m_demo.m_length + 5) {
            selectTwid(s_waitEnd, 0);
            m_demo.m_count = 0;
            if (m_message.m_count > 1) {
                signed char isAvailable = m_message.m_candidates[0].m_isAvailable;
                memcpy(&m_message.m_candidates[0], &m_message.m_candidates[1], sizeof(m_message.m_candidates[0]));
                m_message.m_candidates[0].m_isAvailable = isAvailable;
            }
            m_message.m_count = 1;
        }
        waitTicks(25);
        m_pause = 2;
        return 1;
    }
    return 0;
}

int CRGIPD::deviate(int twid)
{
    signed char direction;
    SCrossing crossing;
    int previousTwid;
    if (!m_demo.m_isOn || currentDistance >= m_demo.m_limit)
        return 0;
    if (m_demo.m_count < m_demo.m_length) {
        m_demo.m_count++;
        return 0;
    }
    if (isDatabaseReady(1))
        return 0;
    readTwid(routeList(), m_ends.m_index - 1, &previousTwid, &direction);
    if (readCrossing(previousTwid, direction, &crossing))
        return 0;
    for (short i = 0; i < crossing.m_count; i++) {
        const SSegmentPart *part = &crossing.m_parts[i];
        if (part->m_twid == (int)(twid & 0xffff7ffe) || part->m_twid == previousTwid)
            continue;
        unsigned int attributes = part->m_attributes;
        if ((attributes & 7) > 4)
            continue;
        int isKnown = attributes & 0x80000000;
        if (!isKnown)
            continue;
        if ((int)((attributes >> 3) & 3) - part->m_direction == 1)
            continue;
        if (attributes & 0x300)
            continue;
        int isRestricted = part->m_restrictions & 0x2000;
        if (isRestricted)
            continue;
        m_message.m_count = 1;
        memcpy(&m_message.m_candidates[1], &m_message.m_candidates[0], sizeof(m_message.m_candidates[1]));
        m_message.m_candidates[1].m_isAvailable = 0;
        m_isDemoDone++;
        startAt(part->m_twid | (part->m_direction == 1));
        m_demo.m_count++;
        m_demo.m_limit = currentDistance - 1;
        return 1;
    }
    return 0;
}

void CRGIPD::drive(int distance)
{
    if (m_running && m_mode == 1) {
        m_speed += 50;
        m_message.m_counter++;
        m_message.m_speed = m_speed;
        m_match.m_speed = m_speed;
        m_match.m_quality = distance;
        CGuidanceLock lock(&guidanceState);
        if (!isNoPoint(&m_way.m_point) && lock.isGuiding())
            return;
        if (m_corridorWait && optimizerState() > 5)
            m_isReady = !isRouteUsable(routeList());
        if (m_isReady) {
            if (!m_mode) {
                selectTwid(s_stop, 1);
                return;
            }
            if (m_pause > 0) {
                m_pause--;
                selectTwid(s_pause, 0);
                return;
            }
            if (m_message.m_candidates[0].m_offset >= distance) {
                startVehicle(m_message.m_candidates[0].m_offset - distance);
                m_message.m_distance += distance;
                selectTwid(s_advance, 0);
                return;
            }
            if (optimizerState() <= 5 && !isRouteStarted()) {
                selectTwid(s_noRoute, 0);
                return;
            }
            if (guidanceState.m_status > 4) {
                selectTwid(s_arrived, 0);
                return;
            }
            if (waitForRoute())
                return;
            if (distance <= m_message.m_candidates[0].m_offset)
                distance = m_message.m_candidates[0].m_offset + 1;
            int twid;
            do {
                int isEnd = routeList()->isEnd(m_ends.m_index + 1);
                if (isEnd) {
                    rgTrace(&traceError, s_routeEnd, m_ends.m_index + 1);
                    if (m_message.m_candidates[0].m_offset > 0) {
                        selectTwid(s_atEnd, 1);
                        startVehicle(0);
                        return;
                    }
                    selectTwid(s_error, 1);
                    return;
                }
                m_message.m_count = 1;
                m_message.m_candidates[0].m_isAvailable = 1;
                m_message.m_candidates[0].m_12 = isEnd;
                m_message.m_distance += m_message.m_candidates[0].m_offset;
                m_pause = 2;
                m_ends.m_index++;
                twid = routeList()->elementId(m_ends.m_index);
                distance -= (short)m_message.m_candidates[0].m_offset;
                if (m_lookahead > distance)
                    distance = m_lookahead;
                startAt(twid);
            } while (areBoth(distance > m_message.m_candidates[0].m_offset, distance > 50));
            if (m_message.m_candidates[0].m_offset <= distance)
                startVehicle(1);
            else
                startVehicle(m_message.m_candidates[0].m_offset - distance);
            int isDeviation = deviate(twid);
            selectTwid(isDeviation ? s_deviation : s_nextSegment, isDeviation);
        } else {
            waitTicks(100);
        }
    }
}
