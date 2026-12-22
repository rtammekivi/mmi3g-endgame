/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "scoutError.h"

extern const char s_queueError[] __asm__("s_09426e5c");

struct CScoutNode {
    char m_values[16];
    char m_isClosed;
};

struct CScoutLink {
    int m_values[5];
    CScoutNode *m_node;
    int m_values2[15];
    unsigned int m_unused : 15;
    unsigned int m_isQueued : 1;
    unsigned int m_unused2 : 1;
    unsigned int m_isRestricted : 1;
    unsigned int m_unused3 : 14;
};

struct CScoutQueueEntry {
    CScoutLink *m_previous;
    CScoutLink *m_link;
    int m_cost;
    short m_direction;
    unsigned short m_type;
};

extern short scoutLinkCount __asm__("d_09c43f9e");
extern short scoutQueueState __asm__("d_09c43e5e");
extern short scoutQueueCount __asm__("d_09c41634");
extern CScoutQueueEntry scoutQueue[100] __asm__("d_09c41638");

int queueScoutLink(CScoutLink *previous, CScoutLink *link, int cost, int direction, unsigned short type)
    __asm__("FUN_08239dc0");

int queueScoutLink(CScoutLink *previous, CScoutLink *link, int cost, int direction, unsigned short type)
{
    if (!link) {
        SCOUT_ERROR(s_queueError, 25, 1009);
        return 0;
    }
    if (scoutLinkCount > 3000 || !link->m_node || link->m_node->m_isClosed || scoutQueueState <= 2)
        return 0;
    if (direction == 200) {
        link->m_isRestricted = 0;
    } else {
        if (!previous) {
            SCOUT_ERROR(s_queueError, 25, 1025);
            return 0;
        }
        link->m_isRestricted = previous->m_isRestricted;
    }
    for (short i = 0; i < scoutQueueCount; i++) {
        if (scoutQueue[i].m_link == link) {
            if (cost > scoutQueue[i].m_cost)
                scoutQueue[i].m_cost = cost;
            return 1;
        }
    }
    if (scoutQueueCount <= 99) {
        scoutQueue[scoutQueueCount].m_previous = previous;
        if (previous)
            previous->m_isQueued = 1;
        scoutQueue[scoutQueueCount].m_link = link;
        link->m_isQueued = 1;
        scoutQueue[scoutQueueCount].m_cost = cost;
        scoutQueue[scoutQueueCount].m_direction = direction;
        scoutQueue[scoutQueueCount].m_type = type;
        scoutQueueCount++;
    }
    return 1;
}
