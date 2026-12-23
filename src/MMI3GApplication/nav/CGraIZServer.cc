/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "CGraIZServer.h"
#include "rgTrace.h"

int convertCoordinates(int from, int x, int y, int to, int *longitude, int *latitude) __asm__("FUN_08e81000");
int gra_send_maneuver_announcements(const SGraManeuver *maneuver) __asm__("FUN_08f32488");
int gra_send_maneuver_arms(const SGraManeuverArms *arms) __asm__("FUN_08f3250c");

int CGraIZServer::findSlot(int from, int to) const
{
    for (unsigned short i = 0; i < SlotCount; i++) {
        if (m_slots[i].m_from == from && m_slots[i].m_to == to)
            return (short)i;
    }
    return -1;
}

int CGraIZServer::findWays(unsigned short id, unsigned char count, int *from, int *to) const
{
    unsigned int slot = m_first;
    for (unsigned short i = 0; m_count > i; i++) {
        if (m_slots[slot].m_id == id && i + count <= m_count) {
            *from = m_slots[slot].m_from;
            *to = m_slots[(slot + count - 1) & 7].m_to;
            return 1;
        }
        slot = (slot + 1) & 7;
    }
    return 0;
}

int CGraIZServer::position(unsigned short id, SNavPoint *position) const
{
    unsigned int slot = m_first;
    for (unsigned short i = 0; m_count > i; i++) {
        if (m_slots[slot].m_id == id) {
            *position = m_slots[slot].m_point;
            return 1;
        }
        slot = (slot + 1) & 7;
    }
    return 0;
}

const unsigned char *CGraIZServer::firstDescription(unsigned short id, unsigned short *size)
{
    const unsigned char *description = 0;
    *size = 0;
    m_descriptionIndex = m_first;
    for (unsigned short i = 0; i < m_count; i++) {
        if (m_slots[m_descriptionIndex].m_id == id) {
            *size = m_slots[m_descriptionIndex].m_descriptionSize;
            if (*size)
                description = m_slots[m_descriptionIndex].m_description;
            break;
        }
        m_descriptionIndex = (m_descriptionIndex + 1) & 7;
    }
    return description;
}

const unsigned char *CGraIZServer::nextDescription(unsigned short *size, unsigned short *id)
{
    m_descriptionIndex = (m_descriptionIndex + 1) & 7;
    *size = m_slots[m_descriptionIndex].m_descriptionSize;
    *id = m_slots[m_descriptionIndex].m_id;
    const unsigned char *description = 0;
    if (*size)
        description = m_slots[m_descriptionIndex].m_description;
    return description;
}

int CGraIZServer::points(unsigned short id, SGraIZManeuverPoint *points, unsigned char count) const
{
    unsigned short slot = m_first;
    for (unsigned short i = 0; m_count > i; i++) {
        if (m_slots[slot].m_id == id) {
            for (unsigned char j = 0; j < count; j++, slot++) {
                points[j].m_point = m_slots[slot & 7].m_point;
                points[j].m_kind = m_slots[slot & 7].m_kind;
            }
            return 1;
        }
        slot = (slot + 1) & 7;
    }
    return 0;
}

void CGraIZServer::fillManeuver(const SGraIZWay *ways, const SGraIZSlot *slot, SGraManeuverEntry *entry) const
{
    entry->m_id = slot->m_id;
    entry->m_from.m_longitude = slot->m_fromEnd.m_longitude;
    entry->m_from.m_latitude = slot->m_fromEnd.m_latitude;
    entry->m_to.m_longitude = slot->m_toStart.m_longitude;
    entry->m_to.m_latitude = slot->m_toStart.m_latitude;
    entry->m_maneuver.m_longitude = slot->m_maneuver.m_longitude;
    entry->m_maneuver.m_latitude = slot->m_maneuver.m_latitude;
    entry->m_nextDistance = slot->m_index + 1 < m_count ? ways[slot->m_index + 1].m_distance : 0xffff;
    entry->m_distance = ways[slot->m_index].m_length;
    if (((ways[slot->m_index].m_state == 0) | (ways[slot->m_index].m_state == 3)) != 0)
        entry->m_flags = 0;
    else
        entry->m_flags = 3;
    unsigned int kind = ways[slot->m_index].m_kind;
    if (kind <= 8)
        entry->m_flags = kind ? entry->m_flags | (kind - 1 & 7) << 4 : entry->m_flags;
    entry->m_40 = -1;
}

void CGraIZServer::fillArms(const SGraIZWay *ways, const SGraIZSlot *slot, SGraManeuverArmsEntry *entry) const
{
    entry->m_id = slot->m_id;
    entry->m_from.m_longitude = slot->m_fromEnd.m_longitude;
    entry->m_from.m_latitude = slot->m_fromEnd.m_latitude;
    entry->m_to.m_longitude = slot->m_toStart.m_longitude;
    entry->m_to.m_latitude = slot->m_toStart.m_latitude;
    entry->m_maneuver.m_longitude = slot->m_maneuver.m_longitude;
    entry->m_maneuver.m_latitude = slot->m_maneuver.m_latitude;
    entry->m_start.m_longitude = slot->m_fromStart.m_longitude;
    entry->m_start.m_latitude = slot->m_fromStart.m_latitude;
    convertCoordinates(3, slot->m_center.m_x, slot->m_center.m_y, 5, &entry->m_center.m_longitude,
        &entry->m_center.m_latitude);
    entry->m_radius = slot->m_radius;
    unsigned int kind = ways[slot->m_index].m_kind;
    unsigned int flags = kind <= 8 ? kind - 1 : 0;
    entry->m_flags = flags;
    if (ways[slot->m_index].m_flags >> 1 & 1) {
        entry->m_nextDistance = -3;
    } else if (slot->m_index + 1 < m_count) {
        entry->m_nextDistance = ways[slot->m_index + 1].m_distance;
        entry->m_flags = ((ways[slot->m_index + 1].m_state == 0) | (ways[slot->m_index + 1].m_state == 3)) != 0 ? flags : 24 | flags;
    } else {
        entry->m_nextDistance = -1;
    }
    entry->m_distance = ways[slot->m_index].m_length;
    unsigned int wayKind = ways[slot->m_index].m_kind;
    if (wayKind - 2 < 2)
        entry->m_flags = (int)slot->m_flags < 0 ? entry->m_flags | 32 : entry->m_flags;
    entry->m_flags = slot->m_flags & 1 ? entry->m_flags | 64 : entry->m_flags;
    entry->m_flags = slot->m_flags >> 30 & 1 ? entry->m_flags | 128 : entry->m_flags;
    entry->m_flags = slot->m_flags >> 2 & 1 ? entry->m_flags | 256 : entry->m_flags;
}

int CGraIZServer::sendManeuvers(unsigned short first)
{
    int error = 0;
    SGraManeuverEntry *entry = m_maneuver.m_entries;
    SGraManeuverArmsEntry *arms = m_arms.m_entries;
    if (m_count) {
        for (unsigned short i = 0; m_count > i; i++) {
            const SGraIZSlot *slot = &m_slots[first];
            const SGraIZWay *ways = m_ways.m_ways;
            fillManeuver(ways, slot, entry++);
            fillArms(ways, slot, &arms[i]);
            first = (first + 1) & 7;
        }
        m_maneuver.m_count = m_count;
        m_arms.m_count = m_count;
        error = gra_send_maneuver_arms(&m_arms);
        error |= gra_send_maneuver_announcements(&m_maneuver);
    }
    return error;
}
