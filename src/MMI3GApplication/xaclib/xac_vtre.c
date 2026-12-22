/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */

#include "xacVectors.h"

int xacGetFlaggedClass(void *layer, SXacVector *vector) __asm__("FUN_08270514");
int xacGetVectorClass(void *layer, SXacVector *vector) __asm__("FUN_08270588");
int xacGetFollowingVector(const SXacVectorInfo *from, int index, SXacVectorInfo *to) __asm__("FUN_0827076c");

static inline int xacIsMarked(const SXacVector *vector)
{
    return (vector->m_words[1] & 0x1f00000) != 0;
}

int xacGetVectorClass(void *layer, SXacVector *vector)
{
    if (vector->m_words[0] & 0x300)
        return 3;
    if (xacIsMarked(vector))
        return 3;
    return xacGetFlaggedClass(layer, vector);
}

int xacGetFollowingVector(const SXacVectorInfo *from, int index, SXacVectorInfo *to)
{
    if (from == 0 || to == 0 || index < -1)
        return -1;
    if (index >= from->m_count)
        return -1;
    if (index == -1) {
        to->m_head = from->m_head;
        to->m_vector = from->m_vector;
    } else {
        to->m_head = from->m_vector.m_head;
        to->m_vector = from->m_next[index];
    }
    return 0;
}
