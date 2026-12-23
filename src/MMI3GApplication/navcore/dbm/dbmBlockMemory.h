#ifndef DBMBLOCKMEMORY_H
#define DBMBLOCKMEMORY_H

struct SMemoryBlock {
    char *m_data;
    char *m_address;
    int m_size;
    SMemoryBlock *m_previous;
    SMemoryBlock *m_next;
    int m_unknown20;
    char m_isLocked;
    unsigned char m_type;
    short m_area;
    short m_unknown28;
    char m_unknown30[2];
};

struct SMemoryChain {
    int m_unknown0;
    SMemoryBlock *m_first;
    SMemoryBlock *m_last;
};

enum { SECTOR_SIZE = 2048, SECTOR_ALIGNMENT = 512 };

void setBlockSize(SMemoryBlock *block, int size) __asm__("FUN_08eae910");
void checkBlockCrc(SMemoryBlock *block, unsigned crc) __asm__("FUN_08eae5c0");
int discardBlock(SMemoryBlock *block) __asm__("FUN_08eae978");
int freeBlock(SMemoryBlock *block) __asm__("FUN_08eae890");
void traceBlock(const char *text, const SMemoryBlock *block) __asm__("FUN_08eaeaf0");
void updateBlockCrc(SMemoryBlock *block) __asm__("FUN_08eaefa0");

#endif
