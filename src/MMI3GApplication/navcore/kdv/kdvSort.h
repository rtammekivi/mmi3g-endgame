#ifndef KDVSORT_H
#define KDVSORT_H

#include "kdvTargets.h"
#include "kdvTrace.h"

enum { SORT_DEFAULT_COUNT = 256, SORT_OPEN = 1, SORT_REDUCED = 2, SORT_CLOSED = 3 };
enum { SORT_BY_DISTANCE = 0, SORT_BY_LEVEL = 1, SORT_BY_RANK_DISTANCE = 2, SORT_BY_RANK_LEVEL = 3 };

struct SSortedTwid {
    unsigned m_twid;
    int m_distance;
    unsigned char m_level;
    unsigned char m_rank;
};

typedef int (*SSortCompare)(const SSortedTwid *first, const SSortedTwid *second);
typedef int (*SSortCallback)(void *context, unsigned twid);

struct STwidSort {
    char m_isInitialized;
    int m_capacity;
    int m_count;
    SKdvPoint m_position;
    int m_state;
    int m_order;
    SSortCompare m_compare;
    SSortedTwid m_entries[1];
};

void setSortPosition(STwidSort *sort, const SKdvPoint *position) __asm__("FUN_08ed3718");
int nearestDistance(const STwidSort *sort, int level) __asm__("FUN_08ed37ba");
void setSortState(STwidSort *sort, int state) __asm__("FUN_08ed3818");
void reduceSort(STwidSort *sort, int distance, int level, int limit, int nearCount) __asm__("FUN_08ed38ac");
void reduceToNearest(STwidSort *sort, int distance, int level) __asm__("FUN_08ed39ac");
void closeSort(STwidSort *sort) __asm__("FUN_08ed39d4");
int finishSort(STwidSort *sort, SSortCallback callback, void *context) __asm__("FUN_08ed3a7c");
void initSort(STwidSort *sort, const SKdvPoint *position, int capacity) __asm__("FUN_08ed3d58");
void addSortedTwid(STwidSort *sort, unsigned twid, int level, int distance, int rank)
    __asm__("FUN_08ed3df8");
int compareLevel(const SSortedTwid *first, const SSortedTwid *second) __asm__("FUN_08ed4aa4");
int compareDistance(const SSortedTwid *first, const SSortedTwid *second) __asm__("FUN_08ed4ade");
int compareRankLevel(const SSortedTwid *first, const SSortedTwid *second) __asm__("FUN_08ed4b14");
int compareRankDistance(const SSortedTwid *first, const SSortedTwid *second) __asm__("FUN_08ed4b4c");
void setSortOrder(STwidSort *sort, int order) __asm__("FUN_08ed4b84");

#endif
