/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

#include "xacTrace.h"

typedef struct {
    int m_layer;
    unsigned char m_vectorKinds;
    SXacList m_blocks;
    SXacList m_names;
    SXacList m_vectors;
    SXacList m_kinds;
    SXacList m_regions;
    int m_firstBlock;
    int m_lastBlock;
} SXacLists;

extern const char s_xac_glob[] __asm__("s_09435b28");
#define XAC_SOURCE_FILE s_xac_glob

void xacInitLists(SXacLists *state) __asm__("FUN_0827d5cc");

void xacInitLists(SXacLists *state)
{
    if (!state) {
        xacAssertFailed(0, XAC_SOURCE_FILE, 868);
        return;
    }
    state->m_names.m_count = 0;
    state->m_names.m_layer = -1;
    state->m_vectors.m_count = 0;
    state->m_vectors.m_layer = -1;
    state->m_kinds.m_count = 0;
    state->m_kinds.m_layer = -1;
    state->m_kinds.m_kind = -1;
    state->m_regions.m_count = 0;
    state->m_regions.m_layer = -1;
    state->m_firstBlock = -1;
    state->m_blocks.m_count = 0;
    state->m_blocks.m_layer = -1;
    state->m_lastBlock = -1;
}
