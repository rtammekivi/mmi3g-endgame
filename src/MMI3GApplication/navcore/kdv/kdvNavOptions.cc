/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc */
#include "kdvAreas.h"
#include "kdvNavOptions.h"
#include "kdvTrace.h"

extern const char s_file[] __asm__("s_098a0548");

struct SNavConfiguration {
    char m_unknown0[56];
    int m_routeKind;
    int m_streetKind;
};

struct SNavDatabaseConfiguration {
    int m_unknown0;
    int m_ferryKind;
};

struct SAreaMemory {
    unsigned m_magic;
    SAreaList m_areas;
};

extern const SNavConfiguration navConfiguration __asm__("d_098749ac");
extern const SNavDatabaseConfiguration ndlConfig __asm__("d_098749e8");
extern SAreaMemory *s_areaMemory __asm__("d_09a5bf9c");
extern SNavMutex areaMutex __asm__("d_09d2a8f8");
extern SNavMutex optionMutex __asm__("d_09d2a908");
extern int optionChanges __asm__("d_09a5bf98");
extern const char s_noNavOption[] __asm__("s_098a059c");

extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" void *memset(void *to, int value, unsigned size);

SAreaList *openAreaMemory() __asm__("FUN_08ed6468");
int prepareMutex(SNavMutex *mutex) __asm__("FUN_08e88e3c");
void navAssert(int value, const char *file, int line) __asm__("FUN_08e8ba78");
int *optionCounter(int counter) __asm__("FUN_08ed345c");

int hasAvoidedAreas() __asm__("FUN_08ed32c8");
void avoidArea(int area) __asm__("FUN_08ed3338");
void readAvoidedAreas(SAreaList *areas) __asm__("FUN_08ed33bc");
void initOptionCounters(int *counters) __asm__("FUN_08ed3440");

static inline SAreaList *avoidedAreas()
{
    return s_areaMemory ? &s_areaMemory->m_areas : openAreaMemory();
}

int hasAvoidedAreas()
{
    SAreaList *areas = avoidedAreas();
    int result = 0;
    if (areas) {
        prepareMutex(&areaMutex);
        lockMutex(&areaMutex);
        result = hasAreas(areas);
        unlockMutex(&areaMutex);
    }
    return result;
}

void avoidArea(int area)
{
    SAreaList *areas = avoidedAreas();
    if (areas) {
        prepareMutex(&areaMutex);
        lockMutex(&areaMutex);
        if (!containsArea(areas, area))
            addArea(areas, area);
        unlockMutex(&areaMutex);
    }
}

void readAvoidedAreas(SAreaList *to)
{
    if (to) {
        clearAreas(to);
        SAreaList *areas = avoidedAreas();
        if (areas) {
            prepareMutex(&areaMutex);
            lockMutex(&areaMutex);
            copyAreas(to, areas);
            unlockMutex(&areaMutex);
        }
    }
}

void initOptionCounters(int *counters)
{
    for (int i = 0; i < NAV_OPTION_COUNT; i++)
        counters[i] = 1;
}

int writeNavOption(int number, const SKdvNavOption *option)
{
    SKdvNavOption *to = navOptionOf(number);
    if (!to) {
        kdvTrace(&traceKdvError, s_noNavOption, -1, 165, number);
        return -1;
    }
    prepareMutex(&optionMutex);
    lockMutex(&optionMutex);
    *to = *option;
    unlockMutex(&optionMutex);
    optionChanges++;
    ++*optionCounter(optionChanges);
    kdvChanged();
    return 0;
}

int readNavOption(int number, SKdvNavOption *option)
{
    const SKdvNavOption *from = navOptionOf(number);
    if (!from) {
        kdvTrace(&traceKdvError, s_noNavOption, -1, 196, number);
        return -1;
    }
    prepareMutex(&optionMutex);
    lockMutex(&optionMutex);
    *option = *from;
    unlockMutex(&optionMutex);
    return 0;
}

void initNavOption(SKdvNavOption *option)
{
    memset(option, 0, sizeof(*option));
    option->m_unknown0 = 1;
    option->m_unknown1 = 25;
    option->m_unknown2 = 27;
    option->m_unknown3 = 0;
    switch (navConfiguration.m_routeKind) {
    case 1:
        option->m_routeKind = 5;
        break;
    case 2:
        option->m_routeKind = 5;
        break;
    case 3:
        option->m_routeKind = 4;
        break;
    default:
        navAssert(0, s_file, 120);
        break;
    }
    switch (navConfiguration.m_streetKind) {
    case 1:
        option->m_streetKind = 0;
        break;
    case 2:
        option->m_streetKind = 7;
        break;
    case 3:
        option->m_streetKind = 8;
        break;
    default:
        navAssert(0, s_file, 135);
        break;
    }
    switch (ndlConfig.m_ferryKind) {
    case 1:
        option->m_ferryKind = 0;
        break;
    case 2:
        option->m_ferryKind = 1;
        break;
    default:
        navAssert(0, s_file, 147);
        break;
    }
}

