/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc labs=0x08049574 __movstrSI12_i4=0x0804d180 __sdivsi3_i4=0x08048e3c */
#include "CGraIZServer.h"
#include "cdmMutex.h"
#include "rgTrace.h"

struct SWayEnds {
    SNavPoint m_start;
    int m_12;
    SNavPoint m_end;
    int m_28[8];
    int m_60;
    short m_heading;
};

struct SGraIZReply {
    int m_x;
    int m_y;
    short m_heading;
};

extern SCdmMutex graIZWaysMutex __asm__("d_09d66a2c");
extern STraceChannel graWarning __asm__("d_09d669f8");
extern unsigned int systemState __asm__("d_09d11b3c");

extern "C" void *memcpy(void *to, const void *from, unsigned int size);
extern "C" void *memset(void *data, int value, unsigned int size);
extern "C" long labs(long value);
extern "C" unsigned int atomic_set_value(unsigned int *value, unsigned int bits) __asm__("FUN_0804b36c");
extern const char s_generateAnnouncementsTsEmpty[] __asm__("s_09923a00");
extern const char s_destinationReached[] __asm__("s_099239e8");
extern const char s_generateAnnouncementsTsStartid[] __asm__("s_09923a70");
extern const char s_announcementsSentTs[] __asm__("s_09923abc");
extern const char s_routeNotValidTs[] __asm__("s_09923ad8");
extern const char s_graizPMMid[] __asm__("s_09923af0");
extern const char s_graWarningCouldnT[] __asm__("s_099238b8");
extern const char s_graWarningCouldnT2[] __asm__("s_09923904");
extern const char s_graWarningCanNot[] __asm__("s_09923944");
extern const char s_graWarningCanNot2[] __asm__("s_09923978");
extern const char s_graWarningAddmaneuverCouldn[] __asm__("s_099239b4");
extern const char s_text[] __asm__("s_099239fc");
extern const char s_graWarningGraSend[] __asm__("s_09923a38");
extern const char s_graWarningGraSend2[] __asm__("s_09923a38");
extern const char s_graWarningHandlepositiontomaneuverCan[] __asm__("s_09923b28");
int convertCoordinates(int from, int x, int y, int to, int *longitude, int *latitude) __asm__("FUN_08e81000");
int readWayEnds(unsigned int way, int isReverse, SWayEnds *ends) __asm__("FUN_082731a4");
int navTime() __asm__("FUN_08e882c4");
void setScale(SNavPoint *point) __asm__("FUN_0827c314");
unsigned int pointDistance(const SNavPoint *first, const SNavPoint *second) __asm__("FUN_0827c6ac");
SGraIZReply *positionReply() __asm__("FUN_08f321e8");
void readPosition(SGraIZReply *reply, int *twid, int *distance) __asm__("FUN_08f31c18");
int gra_send_maneuver_announcements(const SGraManeuver *maneuver) __asm__("FUN_08f32488");
int gra_send_maneuver_arms(const SGraManeuverArms *arms) __asm__("FUN_08f3250c");
int gra_send_state(const SGraState *state) __asm__("FUN_08f325a0");
int gra_send_arm_state(const SGraState *state) __asm__("FUN_08f32618");

static inline short hasState(unsigned int state)
{
    return (atomic_set_value(&systemState, 0) & state) != 0;
}

void CGraIZServer::measure(SGraIZSlot *const slot)
{
    SNavPoint center;
    SNavPoint point;
    unsigned int count;
    unsigned int i;
    const SGraIZRoutePoint *points = m_expander.points((int *)&count);
    if (count) {
        memset(&center, 0, sizeof(center));
        for (i = 0; i < count; i++) {
            center.m_x += points[i].m_x - slot->m_point.m_x;
            center.m_y += points[i].m_y - slot->m_point.m_y;
        }
        unsigned int radius = 0;
        center.m_x /= (int)count;
        center.m_y /= (int)count;
        center.m_x += slot->m_point.m_x;
        center.m_y += slot->m_point.m_y;
        setScale(&center);
        for (i = 0; i < count; i++) {
            memset(&point, 0, sizeof(point));
            point.m_x = points[i].m_x;
            point.m_y = points[i].m_y;
            setScale(&point);
            unsigned int distance = pointDistance(&center, &point);
            if (radius < distance)
                radius = distance;
        }
        slot->m_center = center;
        slot->m_radius = (unsigned short)radius;
    }
}

int CGraIZServer::fillSlot(const SGraIZWay *const way, CGraIZRoute *route, unsigned short index, unsigned short slotIndex)
{
    SWayEnds ends;
    int hasPoint = 0;
    SGraIZSlot *slot = &m_slots[slotIndex];
    int isExpanded = m_expander.expand(route, way->m_from, way->m_to) == 0;
    if (isExpanded) {
        slot->m_fromEnd.m_latitude = 0;
        slot->m_fromEnd.m_longitude = 0;
        slot->m_toStart.m_latitude = 0;
        slot->m_toStart.m_longitude = 0;
        if (way->m_point.m_x && way->m_point.m_y) {
            slot->m_point = way->m_point;
            hasPoint = 1;
            convertCoordinates(3, way->m_point.m_x, way->m_point.m_y, 5, &slot->m_maneuver.m_longitude,
                &slot->m_maneuver.m_latitude);
        } else {
            slot->m_maneuver.m_latitude = 0;
            slot->m_maneuver.m_longitude = 0;
        }
        if (!readWayEnds(way->m_from & 0xffff7ffe, way->m_from & 1, &ends)) {
            convertCoordinates(3, ends.m_end.m_x, ends.m_end.m_y, 5, &slot->m_fromEnd.m_longitude,
                &slot->m_fromEnd.m_latitude);
            if (way->m_kind != 2) {
                if (!hasPoint) {
                    slot->m_maneuver.m_longitude = slot->m_fromEnd.m_longitude;
                    slot->m_maneuver.m_latitude = slot->m_fromEnd.m_latitude;
                    slot->m_point = ends.m_end;
                }
            }
            convertCoordinates(3, ends.m_start.m_x, ends.m_start.m_y, 5, &slot->m_fromStart.m_longitude,
                &slot->m_fromStart.m_latitude);
        } else {
            rgTrace(&graWarning, s_graWarningCanNot, way->m_from);
        }
        if (!readWayEnds(way->m_to & 0xffff7ffe, way->m_to & 1, &ends)) {
            convertCoordinates(3, ends.m_start.m_x, ends.m_start.m_y, 5, &slot->m_toStart.m_longitude,
                &slot->m_toStart.m_latitude);
            if (way->m_kind == 2) {
                if (!hasPoint) {
                    slot->m_maneuver.m_longitude = slot->m_toStart.m_longitude;
                    slot->m_maneuver.m_latitude = slot->m_toStart.m_latitude;
                    slot->m_point = ends.m_start;
                }
            }
        } else {
            rgTrace(&graWarning, s_graWarningCanNot2, way->m_to);
        }
        slot->m_kind = way->m_kind;
        slot->m_from = way->m_from;
        slot->m_to = way->m_to;
        unsigned int flags = way->m_flags;
        slot->m_flags = flags;
        unsigned int tunnelFlags = m_expander.hasTunnel() ? flags | 0x80000000 : flags;
        slot->m_flags = tunnelFlags;
        slot->m_flags = m_expander.hasFerry() ? tunnelFlags | 0x40000000 : tunnelFlags;
        measureArms(slot);
    } else {
        rgTrace(&graWarning, s_graWarningAddmaneuverCouldn);
    }
    return isExpanded;
}

int CGraIZServer::setWays(const SGraIZWayList *ways)
{
    CGraIZRoute route;
    unsigned int count = ways->m_count;
    int isSet = 0;
    acquireCdmMutex(&graIZWaysMutex);
    const SGraIZWay *way = m_ways.m_ways;
    memcpy(&m_ways, ways, sizeof(m_ways));
    releaseCdmMutex(&graIZWaysMutex);
    if (m_ways.m_state || !m_ways.m_count) {
        if (!m_isCleared) {
            rgTrace(&graWarning, s_generateAnnouncementsTsEmpty, navTime(), m_ways.m_state ? s_destinationReached : s_text);
            m_arms.m_count = 0;
            m_maneuver.m_count = 0;
            int error = gra_send_maneuver_arms(&m_arms);
            error |= gra_send_maneuver_announcements(&m_maneuver);
            if (error)
                rgTrace(&graWarning, s_graWarningGraSend, error);
            else
                m_isCleared = 1;
        }
    } else {
        m_isCleared = isSet;
        if (m_lastId != (short)way->m_id || m_count != m_ways.m_count) {
            int first = findSlot(way->m_from, way->m_to);
            if (first < 0)
                first = m_next;
            unsigned short slot = first;
            unsigned int start = slot;
            route.open();
            if (!route.isInvalid()) {
                rgTrace(&graWarning, s_generateAnnouncementsTsStartid, navTime(), count, (short)way->m_id, start, m_first);
                m_count = isSet;
                for (unsigned short i = 0; i < count; i++, way++) {
                    if (way->m_from == m_slots[slot].m_from && way->m_to == m_slots[slot].m_to)
                        isSet = 1;
                    else
                        isSet = fillSlot(way, &route, i, slot);
                    if (isSet) {
                        if (way->m_descriptionSize)
                            memcpy(m_slots[slot].m_description, way->m_description, way->m_descriptionSize);
                        m_slots[slot].m_descriptionSize = way->m_descriptionSize;
                        m_slots[slot].m_id = way->m_id;
                        m_slots[slot].m_index = i;
                        m_next = slot = (slot + 1) & 7;
                        m_count++;
                    }
                }
                int error = sendManeuvers(start);
                if (error) {
                    rgTrace(&graWarning, s_graWarningGraSend2, error);
                } else {
                    m_first = first;
                    m_lastId = m_ways.m_ways[0].m_id;
                    isSet = 1;
                    rgTrace(&graWarning, s_announcementsSentTs, navTime());
                }
            } else {
                rgTrace(&graWarning, s_routeNotValidTs, navTime());
            }
        }
    }
    return isSet;
}

int CGraIZServer::sendPosition()
{
    SGraIZWay way;
    SGraState armState;
    SWayEnds ends;
    SGraState state;
    int twid;
    int distance;
    int isSent = 0;
    if (!hasState(32))
        return 0;
    int first = (short)m_first;
    if (first == -1) {
        m_startDistance = isSent;
        return 0;
    }
    acquireCdmMutex(&graIZWaysMutex);
    memcpy(&way, m_ways.m_ways, sizeof(way));
    releaseCdmMutex(&graIZWaysMutex);
    int interval = way.m_distance;
    short id = m_slots[first].m_id;
    if (m_id != id) {
        m_id = id;
        m_startDistance = way.m_distance;
        m_way = isSent;
    }
    if (!interval) {
        interval = 100;
    } else {
        if (m_startDistance && m_startDistance > interval && interval > m_startDistance - interval)
            interval = m_startDistance - interval;
        interval /= 10;
        if (interval < 5)
            interval = 5;
        else if (interval > 300)
            interval = 300;
    }
    if (navTime() - m_sendTime > interval) {
        if (!way.m_from && !way.m_to) {
            armState.m_id = 0;
            armState.m_distance = 0;
            m_distance = -1;
        } else {
            m_distance = way.m_distance;
            if (way.m_distance < 0)
                m_distance = 0;
            armState.m_id = m_slots[first].m_id;
            armState.m_distance = m_distance;
        }
        SGraIZReply *reply = positionReply();
        readPosition(reply, &twid, &distance);
        armState.m_8 = 0;
        armState.m_way = twid & 0xffff7ffe;
        armState.m_direction = twid & 1 ? 0 : 128;
        SGraState *result = &armState;
        result->m_position = 0;
        if (twid) {
            if (!readWayEnds(twid & 0xffff7ffe, 1, &ends)) {
                int length = labs(ends.m_start.m_x - ends.m_end.m_x);
                length += labs(ends.m_start.m_y - ends.m_end.m_y);
                int x = labs(reply->m_x - ends.m_start.m_x);
                int position = labs(reply->m_y - ends.m_start.m_y);
                position += x;
                if (length)
                    position = position * 255 / length;
                if (position < 0)
                    position = 0;
                if (position > 255)
                    position = 255;
                result->m_position = position;
                short heading = reply->m_heading + 90;
                if (heading > 359)
                    heading -= 360;
                heading = (heading - ends.m_heading) * 255 / 360;
                short angle = heading;
                if (m_way != twid) {
                    rgTrace(&graWarning, s_graizPMMid, result->m_id, twid, (unsigned short)reply->m_heading, result->m_direction, angle);
                    m_way = twid;
                }
            } else {
                rgTrace(&graWarning, s_graWarningHandlepositiontomaneuverCan, twid, first);
            }
        }
        if (armState.m_id != m_armState.m_id || armState.m_way != m_armState.m_way || armState.m_position != m_armState.m_position
            || armState.m_direction != m_armState.m_direction || armState.m_distance != m_armState.m_distance) {
            state.m_id = armState.m_id;
            state.m_8 = armState.m_way;
            state.m_way = armState.m_8;
            state.m_distance = armState.m_distance;
            state.m_direction = armState.m_direction;
            state.m_position = armState.m_position >> 1;
            int error = gra_send_arm_state(&armState);
            error |= gra_send_state(&state);
            if (!error) {
                m_sendTime = navTime();
                memcpy(&m_armState, &armState, sizeof(armState));
                isSent = 1;
            }
        }
    }
    return isSent;
}
