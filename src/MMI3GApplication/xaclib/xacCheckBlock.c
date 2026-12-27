/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -fno-regmove */

#include "xacVectors.h"

typedef struct {
    const char *m_block;
    unsigned m_index;
    int m_tile;
    unsigned short m_number;
} SXacBlockRef;

const char *xacCheckBlock(const SXacBlockRef *ref) __asm__("FUN_08270f7c");

static inline int isOther(int number, int expected)
{
    return number != expected;
}

const char *xacCheckBlock(const SXacBlockRef *ref)
{
    const char *block = ref->m_block;
    if (block) {
        if (block[0] != 'V')
            return 0;
        if (block[1] != 'E')
            return 0;
        if (!isOther(XAC_BE16(((const SXacVectorBlock *)block)->m_number), ref->m_number))
            return block;
    }
    return 0;
}
