/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: memset=0x0804b7cc __movstrSI12_i4=0x0804d180 */
#include "mmiMost.h"

void *memset(void *target, int value, unsigned size);

typedef struct SMostCandidate {
    int m_0[5];
    int m_20;
    int m_24;
    STmcPosition m_first;
    STmcPosition m_second;
    int m_52;
} SMostCandidate;

typedef struct SMostPointSearch {
    int m_0[4];
    int m_levels;
    int m_limit;
    char m_24[284];
} SMostPointSearch;

typedef struct SMostNearestSearch {
    int m_0;
    int m_4;
    int m_8[2];
    int m_levels;
    int m_limit;
    char m_24[312];
} SMostNearestSearch;

typedef struct SMostAreaSearch {
    int m_kind;
    int m_4[17];
    int m_72[3];
    int m_link;
} SMostAreaSearch;

typedef struct SMostSearchState {
    int m_0;
    int m_4;
    STmcPosition m_8;
    STmcPosition m_20;
    STmcPosition m_32;
    int m_44;
    STmcPosition m_48;
    int m_60[17];
    int m_128;
    int m_132;
    int m_136;
    int m_140;
    int m_144;
    int m_148[20];
    int m_228;
    int m_232;
} SMostSearchState;

typedef struct SMostPositionHolder {
    int m_0[2];
    STmcPosition m_position;
} SMostPositionHolder;

int findFirstLink(int *criteria, int *result, int kind) __asm__("FUN_08272024");
int findNextLink(int *criteria, int *result) __asm__("FUN_08271dbc");
void initPointSearch(SMostPointSearch *search) __asm__("FUN_08ef28d8");
void initNearestSearch(SMostNearestSearch *search) __asm__("FUN_08ef2928");
void setArea(int *first, const STmcPosition *position, int *second, int *third) __asm__("FUN_0820e344");
int runPointSearch(SMostPointSearch *search, int first, int second, int third) __asm__("FUN_08ef3804");
int runNearestSearch(SMostNearestSearch *search, int first, int second, int third) __asm__("FUN_08ef39a0");
int firstPoint(void *iterator, int *way) __asm__("FUN_08ed76f0");
int nextPoint(void *iterator, int *way) __asm__("FUN_08ed775c");
int getPointDistance(void *search, int *way) __asm__("FUN_0938be30");
int getLinkDistance(void *search, int *way, int kind) __asm__("FUN_0938b81c");
int isMatching(void *filter, const int *way) __asm__("FUN_08211c60");

void mostInitCandidate(SMostCandidate *candidate) __asm__("FUN_08ef285c");
int mostFirstLink(SMostAreaSearch *const search, int *link) __asm__("FUN_08ef293c");
int mostNextLink(SMostAreaSearch *const search, int *link) __asm__("FUN_08ef297c");
void mostSetPosition(SMostPositionHolder *holder, const STmcPosition *position) __asm__("FUN_08ef29bc");
void mostInitSearchState(SMostSearchState *state) __asm__("FUN_08ef29e8");
void mostSearchPoint(int first, int second, int third, int level, int limit) __asm__("FUN_08ef3864");
int mostFindPoint(char *search, int *way, int *distance) __asm__("FUN_08ef38c8");
void mostSearchNearest(int first, int second, int third, const STmcPosition *position, int level, int limit)
    __asm__("FUN_08ef39ec");
int mostFindLink(char *search, int *way, int *distance) __asm__("FUN_08ef3a6c");

void mostInitCandidate(SMostCandidate *candidate)
{
    candidate->m_0[0] = 0;
    candidate->m_0[1] = 0;
    candidate->m_0[2] = 0;
    candidate->m_0[3] = 0;
    candidate->m_0[4] = 0;
    candidate->m_20 = -1;
    candidate->m_24 = 0;
    candidate->m_first = tmcNoPosition;
    candidate->m_second = tmcNoPosition;
    candidate->m_52 = 0;
}

int mostFirstLink(SMostAreaSearch *const search, int *link)
{
    if (findFirstLink(search->m_4, search->m_72, search->m_kind)) {
        *link = 0;
        return 0;
    }
    *link = search->m_link;
    return 1;
}

int mostNextLink(SMostAreaSearch *const search, int *link)
{
    if (findNextLink(search->m_4, search->m_72)) {
        *link = 0;
        return 0;
    }
    *link = search->m_link;
    return 1;
}

void mostSetPosition(SMostPositionHolder *holder, const STmcPosition *position)
{
    holder->m_position = *position;
}

void mostInitSearchState(SMostSearchState *state)
{
    state->m_0 = 0;
    state->m_4 = 0;
    state->m_8 = tmcNoPosition;
    state->m_20 = tmcNoPosition;
    state->m_32 = tmcNoPosition;
    state->m_44 = 0;
    state->m_48 = tmcNoPosition;
    memset(state->m_60, 0, sizeof(state->m_60));
    state->m_128 = 0x3ffff;
    state->m_132 = 0x3ffff;
    state->m_136 = 0x7fffffff;
    state->m_140 = 0;
    state->m_144 = 0;
    memset(state->m_148, 0, sizeof(state->m_148));
    state->m_228 = 0;
    state->m_232 = 0;
}

void mostSearchPoint(int first, int second, int third, int level, int limit)
{
    SMostPointSearch search;
    initPointSearch(&search);
    if (level != -1)
        search.m_levels = 1 << level;
    else
        search.m_levels = 0;
    search.m_limit = limit;
    runPointSearch(&search, first, second, third);
}

int mostFindPoint(char *search, int *way, int *distance)
{
    int current = 0;
    int best = 0;
    *distance = 0x7fffffff;
    for (int state = firstPoint(search + 56, &current); state == 1; state = nextPoint(search + 56, &current)) {
        int length = getPointDistance(search, &current);
        if (length < *distance && isMatching(search + 332, &current)) {
            *distance = length;
            best = current;
            if (length <= 0) {
                *way = best;
                return 1;
            }
        }
    }
    if (*distance != 0x7fffffff) {
        *way = best;
        return 1;
    }
    return 0;
}

void mostSearchNearest(int first, int second, int third, const STmcPosition *position, int level, int limit)
{
    SMostNearestSearch search;
    initNearestSearch(&search);
    setArea(&search.m_0, position, &search.m_0, &search.m_4);
    if (level != -1)
        search.m_levels = 1 << level;
    else
        search.m_levels = 0;
    search.m_limit = limit;
    runNearestSearch(&search, first, second, third);
}

int mostFindLink(char *search, int *way, int *distance)
{
    int current = 0;
    int best = 0;
    *distance = 0x7fffffff;
    for (int state = mostFirstLink((SMostAreaSearch *)(search + 236), &current); state == 1;
        state = mostNextLink((SMostAreaSearch *)(search + 236), &current)) {
        int length = getLinkDistance(search, &current, 0);
        if (length < *distance && isMatching(search + 400, &current)) {
            *distance = length;
            best = current;
            if (length <= 0) {
                *way = best;
                return 1;
            }
        }
    }
    if (*distance != 0x7fffffff) {
        *way = best;
        return 1;
    }
    return 0;
}
