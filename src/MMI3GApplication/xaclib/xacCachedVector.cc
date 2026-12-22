/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rtti -fno-optimize-sibling-calls */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */

#include "xacTrace.h"
extern "C" void *memcpy(void *, const void *, unsigned);
#include "xacVectors.h"

extern const char s_readFailed[] __asm__("s_09432b38");

typedef struct {
    char m_reserved0[20];
    SXacVectorHead m_first;
    SXacVectorHead m_last;
    SXacVector m_vector;
} SXacCachedVector;

int xacCacheVector(SXacGlobals *state, const char *block, unsigned number, unsigned offset,
                   int kinds) __asm__("FUN_08272938");
void xacAddDirections(SXacVector *vector, SXacVectorHead *first, SXacVectorHead *last) __asm__("FUN_08272324");
void xacAddLength(SXacVector *vector) __asm__("FUN_082722d8");
short xacTurnAngle(short angle) __asm__("FUN_08e80d5c");
int xacReadVectorAt(SXacGlobals *state, const char *block, unsigned number, unsigned offset, char direction,
                    SXacVectorInfo *info, unsigned mode) __asm__("FUN_08272ef4");

int xacReadVectorAt(SXacGlobals *state, const char *block, unsigned number, unsigned offset, char direction,
                    SXacVectorInfo *info, unsigned mode)
{
    int result;
    SXacCachedVector *cached;
    int needsLength;
    int needsAngles;

    if (!state)
        return -1;
    if (!info)
        return -1;
    result = xacCacheVector(state, block, number, offset, 7);
    switch (result) {
    case -1:
        xacTrace(s_readFailed, number, offset);
        return -1;
    default:
        return -1;
    case 0:
        break;
    }
    cached = (SXacCachedVector *)state->m_vectors.m_last;
    needsLength = 0;
    if (mode >> 4 & 1)
        if (!cached->m_vector.m_words[8])
            needsLength = 1;
    needsAngles = 0;
    if (needsLength || (mode >> 3 & 1)) {
        needsAngles = 1;
        if (!cached->m_vector.m_words[7] || *(short *)&cached->m_vector.m_words[9] < 0)
            xacAddDirections(&cached->m_vector, &cached->m_first, &cached->m_last);
        if (needsLength)
            xacAddLength(&cached->m_vector);
    }
    memcpy(&info->m_vector, &cached->m_vector, sizeof(SXacVector));
    info->m_vector.m_id = number << 16 | (offset & 0x7ffe);
    ((char *)info)[66] = direction;
    if (direction) {
        info->m_head = cached->m_first;
        info->m_vector.m_head = cached->m_last;
    } else {
        info->m_head = cached->m_last;
        info->m_vector.m_head = cached->m_first;
        if (needsAngles)
            *(short *)((char *)info + 64) = xacTurnAngle(*(short *)((char *)info + 64));
    }
    return 0;
}
