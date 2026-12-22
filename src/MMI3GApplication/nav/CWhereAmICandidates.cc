/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x08049910 */
#include "CWhereAmICandidates.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);

int isIndexValid(int index, short count) __asm__("FUN_0820ed9c");
int headingDifference(short left, short right) __asm__("FUN_08e80d30");
int oppositeDirection(char direction) __asm__("FUN_0820ed4a");

void CWhereAmICandidates::remove(SCandidateList *list, int index)
{
    if (isIndexValid(index, list->m_count)) {
        if (index != list->m_count - 1)
            memcpy(&list->m_candidates[index], &list->m_candidates[list->m_count - 1], sizeof(SCandidate));
        list->m_count--;
    }
}

void CWhereAmICandidates::removeTurned(int reference, SCandidateList *list)
{
    for (int i = 0; i < list->m_count;) {
        if (headingDifference(list->m_candidates[i].m_heading, list->m_current.m_heading) > 10)
            remove(list, i);
        else
            i++;
    }
}

int isConnected(const SCandidate *from, const SCandidate *to, int mode)
{
    int connected = 1;
    switch (mode) {
    case 2:
        connected = isTurnAllowed(to->m_segment, oppositeDirection(to->m_direction), from->m_segment);
        break;
    case 1:
        connected = isTurnAllowed(from->m_segment, from->m_direction, to->m_segment);
        break;
    case 0: {
        int leaving = isTurnAllowed(to->m_segment, oppositeDirection(to->m_direction), from->m_segment);
        bool bothAllowed = leaving && isTurnAllowed(from->m_segment, from->m_direction, to->m_segment);
        connected = bothAllowed;
        break;
    }
    }
    return connected;
}

void CWhereAmICandidates::removeDeadEnds(int reference, SCandidateList *list)
{
    for (int i = 0; i < list->m_count;) {
        if (isDeadEnd(&list->m_candidates[i]))
            remove(list, i);
        else
            i++;
    }
}
