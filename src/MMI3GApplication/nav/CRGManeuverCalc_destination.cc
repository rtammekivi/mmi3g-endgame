/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "CRGManeuverCalc.h"

struct CDestinationLock {
    void open(const CRGManeuverRequest *request) __asm__("FUN_082c1e9e");
    void close() __asm__("FUN_082c1eae");
    void checkStart(void *route, int index, int end) __asm__("FUN_082c213c");
    void checkEnd(void *route, int index, int end) __asm__("FUN_082c22ec");

    int m_state;
};

struct CDestinationCheck {
    int m_0;
    CDestinationLock m_lock;
};

struct CRouteOptions {
    int m_0[2];
    int m_isExact;
};

int routeNumber(void *route) __asm__("FUN_08297408");
int restDistance(void *route) __asm__("FUN_082974e4");
int offsetOf(void *route, int index) __asm__("FUN_0829899c");
int isSkipped(void *route, int index) __asm__("FUN_08298d18");
int segmentLength(void *route, int index) __asm__("FUN_08298a14");
int isEnd(void *route, int index) __asm__("FUN_08298c28");
CRouteOptions *routeOptions() __asm__("FUN_0829a3ec");
void setGuidance(int *guidance, int kind) __asm__("FUN_0828c862");
void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
extern int s_traceContext[] __asm__("d_09cb7b34");
extern const char s_zoomTrace[] __asm__("s_0945bcac");

int CRGManeuverCalc::setDestination(const CRGManeuverRequest *request, CRGManeuver *maneuver)
{
    if (offsetOf(m_route, maneuver->m_way.m_offset) < 3000) {
        CDestinationCheck start;
        CDestinationCheck end;
        if (!request->m_isStartChecked) {
            start.m_lock.open(request);
            start.m_lock.checkStart(m_route, maneuver->m_way.m_offset, maneuver->m_wayEndIndex);
            start.m_lock.close();
        }
        if (!request->m_isEndChecked) {
            end.m_lock.open(request);
            end.m_lock.checkEnd(m_route, maneuver->m_way.m_offset, maneuver->m_wayEndIndex);
            end.m_lock.close();
        }
    }
    if ((unsigned int)(request->m_type - 2) > 1) {
        int distance = routeNumber(m_route);
        int limit = 0x80000000;
        if (request->m_positionKind > 1) {
            limit = request->m_position;
            if (distance > 0)
                limit += distance;
        }
        if (isSkipped(m_route, maneuver->m_way.m_offset) || offsetOf(m_route, maneuver->m_way.m_offset) <= limit) {
            setAction(maneuver, 23);
            maneuver->getFlags()->set(64);
            if (request->m_positionKind > 1) {
                if (limit < 0)
                    limit = 0;
                maneuver->m_position = limit;
                maneuver->m_nextWay.m_0 = limit;
            } else {
                if (distance < 0) {
                    distance = segmentLength(m_route, maneuver->m_way.m_offset) - 10;
                    if (distance < 0)
                        distance = 0;
                }
                maneuver->m_position = distance;
                maneuver->m_nextWay.m_0 = distance;
            }
            maneuver->m_viaPosition = 0;
            return 0;
        }
    }
    if (request->m_type == 2) {
        if ((offsetOf(m_route, maneuver->m_way.m_offset) <= 200 && !routeOptions()->m_isExact) || isSkipped(m_route, maneuver->m_way.m_offset)) {
            setAction(maneuver, 3);
            maneuver->getFlags()->set(2);
            maneuver->getFlags()->set(4);
            maneuver->getFlags()->clear(8);
            maneuver->m_nextWay.m_0 = maneuver->m_position = offsetOf(m_route, maneuver->m_way.m_offset) + segmentLength(m_route, maneuver->m_way.m_offset) - 10;
            if (request->m_reason != 13) {
                int limit = restDistance(m_route);
                if (limit < 0)
                    limit = 200;
                else
                    limit /= 10;
                if (limit > 200)
                    limit = 200;
                if (limit < maneuver->m_nextWay.m_0) {
                    maneuver->m_position = limit;
                    maneuver->m_nextWay.m_0 = limit;
                }
            }
            if (maneuver->m_nextWay.m_0 <= 0) {
                maneuver->m_position = 1;
                maneuver->m_nextWay.m_0 = 1;
            }
            maneuver->m_viaPosition = 0;
            setGuidance(&maneuver->m_guidance, 64);
            rgTrace(s_traceContext, s_zoomTrace, maneuver->m_position);
            maneuver->m_nextWay.m_index = maneuver->m_way.m_offset;
            while (!isEnd(m_route, maneuver->m_nextWay.m_index) && !isSkipped(m_route, maneuver->m_nextWay.m_index))
                maneuver->m_nextWay.m_index++;
        }
    }
    return 0;
}
