/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "scoutTraffic.h"

typedef struct Itinerary Itinerary;
typedef struct Request Request;

typedef struct PlaceLinks {
    int m_reserved0[4];
    int m_count;
    int m_reserved20;
    unsigned *m_links;
    int m_reserved28[13];
} PlaceLinks;

typedef struct ScoutRequest {
    char m_reserved0[152];
    const void *m_start;
    const void *m_target;
} ScoutRequest;

enum { SCOUT_ERROR_START = 3, SCOUT_ERROR_TARGET = 4, SCOUT_BLOCKS_LIMIT = 2250 };

extern Request s_request __asm__("d_09c4251c");
extern short s_freeBlockCount __asm__("d_09c4265c");
extern short s_freeBlocks[] __asm__("d_09c42c9e");
extern short s_forwardSteps __asm__("d_09c43e32");
extern short s_backwardSteps __asm__("d_09c43e34");
extern int s_allocations __asm__("d_09c43f5c");
extern short s_blockCount __asm__("d_09c43fc4");
extern ScoutRequest *s_settings __asm__("d_09c452c4");
extern int s_firstAllocation __asm__("d_09c89284");
extern TmcTraceChannel scoutTraceMarks __asm__("d_09bf0114");
extern const char s_initialise[] __asm__("s_09427bb4");

int startCount(Request *request) __asm__("FUN_0823cb5c");
unsigned startLink(Request *request, int index) __asm__("FUN_0823cb78");
int targetCount(Request *request) __asm__("FUN_0823cbb8");
unsigned targetLink(Request *request, int index) __asm__("FUN_0823cef4");
int placeLink(const void *place, unsigned *link) __asm__("FUN_08ecb7bc");
int placeLinks(const void *place, PlaceLinks *links) __asm__("FUN_08ecb728");
void scoutSetStart(unsigned link) __asm__("FUN_08248eb4");
void scoutSetTarget(unsigned link) __asm__("FUN_08248f44");
void scoutInitialiseEnds(void) __asm__("FUN_08249020");
void scoutInitialiseMemory(void) __asm__("FUN_08249268");

void scoutInitialiseEnds(void)
{
    PlaceLinks links;
    unsigned link;
    tmcTrace(&scoutTraceMarks, s_initialise);
    if (startCount(&s_request)) {
        const unsigned start = startLink(&s_request, 0);
        if (!start)
            longjmp(s_errorContext, SCOUT_ERROR_START);
        scoutSetStart(start);
    } else {
        if (placeLink(s_settings->m_start, &link) != 0 || !link) {
            if (placeLinks(s_settings->m_start, &links) != 0 || links.m_count <= 0)
                longjmp(s_errorContext, SCOUT_ERROR_START);
            link = links.m_links[0];
        }
        scoutSetStart(link);
    }
    if (targetCount(&s_request)) {
        const unsigned target = targetLink(&s_request, 0);
        if (!target)
            longjmp(s_errorContext, SCOUT_ERROR_TARGET);
        scoutSetTarget(target);
    } else {
        if (placeLink(s_settings->m_target, &link) != 0 || !link) {
            if (placeLinks(s_settings->m_target, &links) != 0 || links.m_count <= 0)
                longjmp(s_errorContext, SCOUT_ERROR_TARGET);
            link = links.m_links[0];
        }
        scoutSetTarget(link);
    }
}

void scoutInitialiseMemory(void)
{
    short i;
    short *block;
    scoutClearMarks();
    scoutResetTraffic();
    s_forwardSteps = 0;
    s_backwardSteps = 0;
    s_freeBlockCount = s_blockCount;
    block = s_freeBlocks;
    for (i = 0; i < s_freeBlockCount; )
        *block++ = i++;
    s_firstAllocation = s_allocations;
}
