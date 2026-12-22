/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "../tmc/tmcJobs.h"

typedef struct ScoutSettings {
    int m_reserved0[3];
    int m_reuse;
} ScoutSettings;

typedef struct WayList WayList;
typedef struct Way Way;

enum { SCOUT_REUSE_NONE, SCOUT_REUSE_ALL, SCOUT_REUSE_END, WAY_LIMIT = 0x7fffffff };

extern char s_isQuiet __asm__("d_09c43e7b");
extern ScoutSettings *s_settings __asm__("d_09c452c4");
extern unsigned s_reuseEnd __asm__("d_09c4bd10");
extern unsigned s_reuseStart __asm__("d_09c4bd14");
extern int s_wayCost __asm__("d_09c4b994");
extern WayList s_ways __asm__("d_09c4b998");
extern TmcTraceChannel scoutTraceMarks __asm__("d_09bf0114");
extern TmcTraceChannel scoutTraceInfo __asm__("d_09c41614");
extern const char s_initialise[] __asm__("s_09427ab4");
extern const char s_reuse[] __asm__("s_09427ac0");
extern const char s_expand[] __asm__("s_09427ad4");

void rewindWays(WayList *ways) __asm__("FUN_08ecdc58");
int wayCost(WayList *ways) __asm__("FUN_08eccd98");
unsigned lastWayLink(WayList *ways) __asm__("FUN_08ecd214");
Way *currentWay(WayList *ways) __asm__("FUN_08ecd4b8");
int findWayLink(Way *way, int cost, int limit, unsigned link) __asm__("FUN_08ecc354");
int wayLinkCount(WayList *ways) __asm__("FUN_08ecd5c4");
int appendWay(WayList *target, Way *way, int first) __asm__("FUN_08ece8c0");
int wayKind(WayList *ways) __asm__("FUN_08ecd548");
int setWayKind(WayList *target, int kind) __asm__("FUN_08ecdaa4");
void scoutInitialiseKnownWay(void) __asm__("FUN_08248480");
int scoutExpandKnownWay(WayList *target, unsigned link) __asm__("FUN_08248550");

void scoutInitialiseKnownWay(void)
{
    unsigned end;
    tmcTrace(&scoutTraceMarks, s_initialise);
    s_reuseStart = s_reuseEnd = 0;
    if (s_settings->m_reuse != SCOUT_REUSE_NONE) {
        rewindWays(&s_ways);
        s_wayCost = wayCost(&s_ways);
        end = lastWayLink(&s_ways);
        if (!s_isQuiet)
            tmcTrace(&scoutTraceInfo, s_reuse, s_settings->m_reuse, s_reuseStart, s_reuseEnd);
        switch (s_settings->m_reuse) {
        case SCOUT_REUSE_ALL:
            s_reuseStart = 0;
            s_reuseEnd = 0;
            break;
        case SCOUT_REUSE_END:
            s_reuseStart = 0;
            s_reuseEnd = end;
            break;
        }
    }
}

int scoutExpandKnownWay(WayList *target, unsigned link)
{
    Way *const way = currentWay(&s_ways);
    int index;
    tmcTrace(&scoutTraceMarks, s_expand);
    if (!way)
        return 0;
    index = findWayLink(way, s_wayCost, WAY_LIMIT, link);
    if (index < 0)
        return 0;
    index++;
    if (index != wayLinkCount(&s_ways)) {
        if (appendWay(target, way, index) < 0)
            return 0;
    }
    setWayKind(target, wayKind(&s_ways));
    return 1;
}
