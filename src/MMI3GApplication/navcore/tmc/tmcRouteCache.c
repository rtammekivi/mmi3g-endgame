/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 */
#include "tmcRouteCache.h"

extern const char s_delayRemoved[] __asm__("s_0942e170");
extern const char s_delayChanged[] __asm__("s_0942e194");

TmcTmcContext *tmcContext(void) __asm__("FUN_0824fc64");
int routeInformation(TmcTmcContext *context, int messageId, int *routeId, int *start, int *end, int *exit, int *delay,
                     int *velocity) __asm__("FUN_08262348");

void tmcUpdateRouteEntry(TmcRouteCache *const cache, const int messageId, const int index, const int known)
{
    TmcRouteEntry entry;
    int delay;
    if (!routeInformation(tmcContext(), messageId, &entry.m_routeId, &entry.m_start, &entry.m_end, &entry.m_exit, &delay,
                          &entry.m_velocity)) {
        if (entry.m_delay && !delay) {
            if (known) {
                tmcTrace(&tmcTraceInfo, s_delayRemoved, messageId);
                entry.m_delay = delay;
            }
        } else {
            tmcTrace(&tmcTraceInfo, s_delayChanged, delay, messageId);
            entry.m_delay = delay;
        }
        entry.m_time = tmcTime();
        entry.m_flags = (entry.m_flags | TMC_ROUTE_VALID) & ~TMC_ROUTE_UNAVAILABLE;
        memcpy(tmcRouteEntry(cache, index), &entry, sizeof(entry));
    } else if (known) {
        tmcRouteEntry(cache, index)->m_flags |= TMC_ROUTE_UNAVAILABLE;
    }
}

static __inline__ int isReleased(const TmcRouteEntry *const entry)
{
    return !(entry->m_flags & TMC_ROUTE_VALID);
}

void tmcAddRoute(TmcRouteCache *const cache, const int messageId)
{
    int known = -1;
    int unused = -1;
    int oldest = -1;
    int time = -1;
    int i;
    for (i = 0; i < TMC_ROUTE_ENTRIES; i++) {
        const TmcRouteEntry *const entry = tmcRouteEntry(cache, i);
        if (entry->m_messageId == messageId) {
            known = i;
            break;
        }
        if (!entry->m_messageId) {
            if (unused == -1)
                unused = i;
        } else if (isReleased(entry) && time < entry->m_time) {
            oldest = i;
            time = entry->m_time;
        }
    }
    if (known >= 0)
        tmcUpdateRouteEntry(cache, messageId, known, 1);
    else if (unused >= 0)
        tmcUpdateRouteEntry(cache, messageId, unused, 0);
    else if (oldest >= 0)
        tmcUpdateRouteEntry(cache, messageId, oldest, 0);
}

void tmcReleaseRoute(TmcRouteCache *const cache, const int messageId)
{
    int i;
    for (i = 0; i < TMC_ROUTE_ENTRIES; i++) {
        TmcRouteEntry *const entry = tmcRouteEntry(cache, i);
        if (entry->m_messageId == messageId) {
            entry->m_flags &= ~TMC_ROUTE_VALID;
            break;
        }
    }
}

void tmcReleaseRoutes(TmcRouteCache *const cache)
{
    int i;
    for (i = 0; i < TMC_ROUTE_ENTRIES; i++)
        tmcRouteEntry(cache, i)->m_flags &= ~TMC_ROUTE_VALID;
}
