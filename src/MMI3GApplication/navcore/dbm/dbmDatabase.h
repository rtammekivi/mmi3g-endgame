#ifndef DBMDATABASE_H
#define DBMDATABASE_H

#include "dbmLoading.h"

struct SBlockIterator {
    short m_kind;
    short m_index;
    short m_unknown4;
    short m_unknown6;
    short m_unknown8;
    SMemoryBlock *m_first;
    SMemoryBlock *m_current;
    SMemoryBlock *m_last;
};

extern SDbmState *volatile s_currentState __asm__("d_09a5be9c");
extern SDbmState s_noState __asm__("d_09a5bea0");
extern void *s_loadedLayers __asm__("d_09a5beac");

void initBlockIterator(SBlockIterator *iterator, int kind, SMemoryBlock *first,
                       SMemoryBlock *last) __asm__("FUN_08ec7ae8");
SMemoryBlock *nextBlock(SBlockIterator *iterator) __asm__("FUN_08ec7b68");
void stopListeners() __asm__("FUN_08ea9aa8");
void lockDatabase(const char *name) __asm__("FUN_08ea3cac");
void unlockDatabase(const char *name, int line) __asm__("FUN_08ea3d14");
void validateDatabase(int isValid) __asm__("FUN_08ec08a0");
void signalInvalidArea() __asm__("FUN_08ec2084");
void signalLoadedArea() __asm__("FUN_08ec20a0");
void setUnknown10(int value) __asm__("FUN_08eaa744");
void resetWatch() __asm__("FUN_08ebe030");
int checkMemory(int mode, int repair) __asm__("FUN_08ebe448");
void initDatabase() __asm__("FUN_08ec0b44");
void updateCrcs() __asm__("FUN_08ec0a40");

#endif
