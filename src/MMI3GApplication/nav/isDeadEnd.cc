/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
#include "CWhereAmI.h"

int readBlock(unsigned segment, int direction, SPositionBlock *block) __asm__("FUN_082731a4");
int readConnections(const SPositionBlock *block, SCandidateList *connections, int types, int maximum)
    __asm__("FUN_08270710");

int isDeadEnd(const SCandidate *candidate)
{
    int isDead = 0;
    unsigned segment = candidate->m_segment;
    int direction = candidate->m_direction;
    bool isRunning = true;
    for (unsigned steps = 0; isRunning && steps < 20; steps++) {
        SCandidateList connections;
        SPositionBlock block;
        if (readBlock(segment, direction, &block) == 0 && readConnections(&block, &connections, 6, 7) == 0) {
            if (connections.m_count == 1) {
                segment = connections.m_candidates[0].m_segment;
                direction = connections.m_candidates[0].m_direction;
            } else if (connections.m_count == 0) {
                isDead = 1;
                isRunning = false;
            } else {
                isRunning = false;
            }
        }
    }
    return isDead;
}
