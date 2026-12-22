#ifndef DBMMEMORY_H
#define DBMMEMORY_H

#include "navDatabase.h"

struct SMemoryBlock {
    char *m_data;
    char *m_memory;
    int m_size;
    SMemoryBlock *m_previous;
    SMemoryBlock *m_next;
    int m_checksum;
    unsigned char m_state;
    unsigned char m_kind;
    short m_id;
    short m_part;
    short m_30;
};

struct SMemoryArea {
    int m_size;
    SMemoryBlock *m_first;
    SMemoryBlock *m_last;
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
int calcChecksum(int start, const char *data, int size) __asm__("FUN_08e83524");

#endif
