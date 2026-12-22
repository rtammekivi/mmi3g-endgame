#ifndef TMCROUTECACHE_H
#define TMCROUTECACHE_H

#include "tmcJobs.h"

enum { TMC_ROUTE_ENTRIES = 72 };
enum { TMC_ROUTE_VALID = 1, TMC_ROUTE_UNAVAILABLE = 2 };

typedef struct TmcRouteEntry {
    int m_messageId;
    unsigned m_flags;
    int m_routeId;
    int m_start;
    int m_end;
    int m_exit;
    int m_delay;
    int m_velocity;
    int m_time;
} TmcRouteEntry;

typedef struct TmcRouteCache {
    TmcRouteEntry m_entries[TMC_ROUTE_ENTRIES];
} TmcRouteCache;

typedef struct TmcTmcContext TmcTmcContext;

TmcRouteEntry *tmcRouteEntry(TmcRouteCache *cache, int index) __asm__("FUN_0825e50c");
void tmcUpdateRouteEntry(TmcRouteCache *cache, int messageId, int index, int known) __asm__("FUN_0825e524");
void tmcAddRoute(TmcRouteCache *cache, int messageId) __asm__("FUN_0825e60c");
void tmcReleaseRoute(TmcRouteCache *cache, int messageId) __asm__("FUN_0825e6ec");
void tmcReleaseRoutes(TmcRouteCache *cache) __asm__("FUN_0825e730");

#endif
