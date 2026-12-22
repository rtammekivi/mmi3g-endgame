/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: longjmp=0x08049cac */
#include "scoutError.h"

extern const char s_queueError[] __asm__("s_09426e5c");

struct CScoutLink {
    int m_values[4];
    char m_isClosed;
    CScoutLink *m_next;
    int m_values2[14];
    unsigned int m_unused4 : 9;
    unsigned int m_kind : 4;
    unsigned int m_unused5 : 19;
    unsigned int m_unused : 15;
    unsigned int m_isQueued : 1;
    unsigned int m_unused2 : 1;
    unsigned int m_isRestricted : 1;
    unsigned int m_unused3 : 14;
    int m_cost;
    int m_values3[10];
    short m_unused6;
    short m_direction;
    short m_distance;
    unsigned short m_type;

    int isEndLink() const { return m_kind == 7 || m_kind == 8; }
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

extern int scoutJump[] __asm__("d_09c42608");

extern "C" void longjmp(int *jump, int value) __attribute__((noreturn));

CScoutLink *updateScoutLink(CScoutLink *previous, CScoutLink *link, int cost, short direction, unsigned short type)
    __asm__("FUN_082399f4");
void processScoutQueue() __asm__("FUN_08239f28");
int queueScoutLink(CScoutLink *previous, CScoutLink *link, int cost, int direction, unsigned short type)
    __asm__("FUN_08239dc0");

int queueScoutLink(CScoutLink *previous, CScoutLink *link, int cost, int direction, unsigned short type)
{
    if (!link) {
        SCOUT_ERROR(s_queueError, 25, 1009);
        return 0;
    }
    if (scoutLinkCount > 3000 || !link->m_next || link->m_next->m_isClosed || scoutQueueState <= 2)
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

void processScoutQueue()
{
    for (short i = 0; i < scoutQueueCount; i++) {
        CScoutLink *link = scoutQueue[i].m_link;
        CScoutLink *previous = scoutQueue[i].m_previous;
        link->m_isQueued = 0;
        if (previous)
            previous->m_isQueued = 0;
        if (link->m_kind != 8) {
            int count = 0;
            CScoutLink *current = updateScoutLink(previous, link, scoutQueue[i].m_cost, scoutQueue[i].m_direction,
                                                  scoutQueue[i].m_type);
            while (current) {
                CScoutLink *next = current->m_next;
                count++;
                if (count > 1000)
                    longjmp(scoutJump, 23);
                if (!next || next->m_isClosed)
                    break;
                if (((next->m_kind == 7 | next->m_kind == 8) != 0 ? next->m_cost : 0) < ((current->m_kind == 7 | current->m_kind == 8) != 0 ? current->m_cost : 0) || next->m_distance < current->m_distance) {
                current = updateScoutLink(current, next, (current->m_kind == 7 | current->m_kind == 8) != 0 ? current->m_cost : 0, current->m_direction, current->m_type);
                } else {
                    break;
                }
            }
        }
    }
    scoutQueueCount = 0;
}

