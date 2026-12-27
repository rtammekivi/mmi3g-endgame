/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "CWhereAmI.h"

int oppositeDirection(int direction) __asm__("FUN_0820ed4a") __attribute__((const));
void findNext(CWhereAmI *self, int segment, int direction, int mode, CVicinityDescription &vicinity) __asm__("FUN_0820f4ec");
void finishDescription(CVicinityDescription &vicinity, const SSearchPoint *position, const SPositionBlock *block)
    __asm__("FUN_0820e7c0");

void CWhereAmI::describeAhead(const SPositionBlock *block, const SSearchPoint *position, CVicinityDescription &vicinity)
{
    int direction = oppositeDirection(block->m_candidate.m_direction);
    findNext(this, block->m_candidate.m_segment, direction, 2, vicinity);
    finishDescription(vicinity, position, block);
}
