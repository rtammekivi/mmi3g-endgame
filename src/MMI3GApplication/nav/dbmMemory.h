#ifndef DBMMEMORY_H
#define DBMMEMORY_H

#include "navDatabase.h"

struct SMemoryArea {
    SMemoryBlock *m_block;
    SMemoryBlock *m_first;
    SMemoryBlock *m_last;
};

enum { MAX_TABLES = 100 };

struct STableMemory {
    int m_firstMagic;
    int m_version;
    int m_8;
    SMemoryBlock m_tail;
    SMemoryBlock m_locations[MAX_TABLES];
    SMemoryBlock m_positions[MAX_TABLES];
    SMemoryBlock m_borders[MAX_TABLES];
    int m_lastMagic;
};

struct SMemoryCursor {
    SMemoryBlock *m_first;
    SMemoryBlock *m_block;
    SMemoryBlock *m_last;
    int m_count;
    int m_limit;
};

enum EMemoryState { MEMORY_UNUSED, MEMORY_CHANGED, MEMORY_CHECKED, MEMORY_DISABLED };

void initMemoryBlock(SMemoryBlock *block, unsigned char kind) __asm__("FUN_08eae40c");
void initMemoryBlock(SMemoryBlock *block, unsigned char kind, short id) __asm__("FUN_08eae460");
void initMemoryBlock(SMemoryBlock *block, unsigned char kind, short id, short part) __asm__("FUN_08eae4b4");
void disableMemoryBlock(SMemoryBlock *block) __asm__("FUN_08eae588");
void dropChecksum(SMemoryBlock *block) __asm__("FUN_08eae600");
void restoreChecksum(SMemoryBlock *block) __asm__("FUN_08eae668");
void resetData(SMemoryBlock *block) __asm__("FUN_08eae854");
int getMemoryArea(unsigned int id, SMemoryArea *area) __asm__("FUN_08eadee0");
int setMemoryArea(unsigned int id, SMemoryArea area) __asm__("FUN_08eae028");
int roundMemorySize(int size) __asm__("FUN_08ebdee4");
void calcBlockChecksum(SMemoryBlock *block) __asm__("FUN_08eae6cc");
int releaseBlock(SMemoryBlock *block) __asm__("FUN_08eae890");
int unlinkBlock(SMemoryBlock *block) __asm__("FUN_08eae978");
void dumpMemoryBlock(const char *text, const SMemoryBlock *block) __asm__("FUN_08eaeaf0");
void updateBlockChecksum(SMemoryBlock *block) __asm__("FUN_08eaefa0");
int calcChecksum(int start, const char *data, int size) __asm__("FUN_08e83524");

#endif
