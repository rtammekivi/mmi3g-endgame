#ifndef DBMLOADING_H
#define DBMLOADING_H

#include "dbmData.h"

struct SFileInfo {
    char m_unknown0[20];
};

int discNumber() __asm__("FUN_08ead8e4");
int checkDisc(int disc) __asm__("FUN_08eadad4");
void closeDisc() __asm__("FUN_08ead938");
int getFileInfo(const char *file, int disc, SFileInfo *info, int *size, unsigned *crc) __asm__("FUN_08eb2454");
int readSectors(const char *file, const SFileInfo *info, int disc, int sector, int count, char *to)
    __asm__("FUN_08eb1dc0");
char *allocateSectors(SMemoryBlock *block, int count) __asm__("FUN_08ec43f4");
void collectGarbage(const char *reason, int size) __asm__("FUN_08ec441c");
char *allocateAreaSectors(int area, SMemoryBlock *block, int count) __asm__("FUN_08ec4344");
void collectAreaGarbage(const char *reason, int size) __asm__("FUN_08eab3d0");
char *loadFilePart(SMemoryBlock *block, int disc, const char *file, int offset, int size) __asm__("FUN_08ec06d0");
char *loadFile(SMemoryBlock *block, const char *file) __asm__("FUN_08ec0840");
char *loadAreaFile(int area, SMemoryBlock *block, int disc, const char *file, int offset, int size)
    __asm__("FUN_08ec37dc");
int waitForNavDisc(const char *reason) __asm__("FUN_08ec02b8");
int beginLoading(const char *reason) __asm__("FUN_08ec1580");

#endif
