/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memset=0x0804b7cc */

#include "xacTrace.h"

extern const char s_xac_glob[] __asm__("s_09435b28");
extern const char s_nameStatistics[] __asm__("s_09435b7c");
extern const char s_vectorStatistics[] __asm__("s_09435bdc");
extern const char s_statistics[] __asm__("s_09435c10");
extern char g_state[100] __asm__("d_09c9a640");
#define XAC_SOURCE_FILE s_xac_glob

void *memset(void *destination, int value, unsigned size);

typedef struct {
    int m_position;
    short m_layer;
    short m_kind;
    unsigned m_limit;
} SXacKey;

void xacClearKey(SXacKey *key) __asm__("FUN_0827ceec");
void xacPrintNameCache(SXacNameCache *cache, const char *title) __asm__("FUN_0827d064");
void xacPrintVectorCache(SXacVectorCache *cache, const char *title) __asm__("FUN_0827d330");
void xacInitGridLinks(SXacCacheLink *links) __asm__("FUN_0827d4b0");
void xacInitState(SXacGlobals *state, int mode) __asm__("FUN_0827d63c");
void xacResetState(void) __asm__("FUN_0827d738");
void xacPrintVectorStatistics(void) __asm__("FUN_0827d77c");
void xacPrintNameStatistics(void) __asm__("FUN_0827d848");

void xacClearKey(SXacKey *key)
{
    key->m_position = 0;
    key->m_layer = 0;
    key->m_kind = 0;
    key->m_limit = 0x3ffff;
}

void xacPrintNameCache(SXacNameCache *cache, const char *title)
{
    xacTrace(s_nameStatistics, title, cache->m_count, *(long long *)&cache->m_hitsLow,
             *(long long *)&cache->m_missesLow);
}

void xacPrintVectorCache(SXacVectorCache *cache, const char *title)
{
    xacTrace(s_vectorStatistics, title, cache->m_count, *(long long *)&cache->m_hitsLow,
             *(long long *)&cache->m_missesLow);
}

void xacInitGridLinks(SXacCacheLink *links)
{
    int i;
    XAC_ASSERT(links, 753);
    if (!links)
        return;
    for (i = 0; i < 4; i++) {
        links[i].m_entry = -1;
        links[i].m_next = -1;
        links[i].m_previous = -1;
    }
}

void xacResetState(void)
{
    memset(g_state, 0, 100);
    SXacGlobals *state = xacState();
    if (state)
        xacInitState(state, 0);
}

void xacPrintVectorStatistics(void)
{
    SXacGlobals *state = xacState();
    if (state)
        xacPrintVectorCache(&state->m_vectors, s_statistics);
}

void xacPrintNameStatistics(void)
{
    SXacGlobals *state = xacState();
    if (state)
        xacPrintNameCache(&state->m_names, s_statistics);
}
