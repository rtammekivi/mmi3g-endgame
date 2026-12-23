/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-omit-frame-pointer -fno-defer-pop */
#include "dbmLoading.h"
#include "dbmTrace.h"

enum { READ_SIZE = 2560 };

typedef int (*FScanBlock)(void *context, SMemoryBlock *block);

extern STraceChannel traceDbmWarning __asm__("d_09a5be58");
extern const char s_scanFile[] __asm__("s_09895ea4");
extern const char s_noFileInfo[] __asm__("s_09895ec0");
extern const char s_noBlock[] __asm__("s_09895f40");
extern const char s_noScan[] __asm__("s_09895fc0");
extern const char s_reason[] __asm__("s_09896044");
extern const char s_init[] __asm__("s_09896054");
extern const char s_panic[] __asm__("s_09896068");
extern const char s_panicReached[] __asm__("s_09896080");
extern const char s_file[] __asm__("s_09895dc4");

void assertionFailed(int condition, const char *file, int line) __asm__("FUN_08e8ba78");
char *allocateMemory(SMemoryBlock *block, int size, int wanted) __asm__("FUN_08eba268");
char *shrinkBlock(SMemoryBlock *block, int size) __asm__("FUN_08eae910");
char *resizeBlock(SMemoryBlock *block, int minimum, int maximum) __asm__("FUN_08eba41c");
void alignForCd(SMemoryBlock *block, int offset) __asm__("FUN_08ebfbb8");
short countPanic(const char *text, int count) __asm__("FUN_08ebfd24");
void resetPanic() __asm__("FUN_08ebfd68");
void dumpMemory(const char *text) __asm__("FUN_08eb8650");
int scanFile(SMemoryBlock *block, int disc, const char *file, FScanBlock scan, void *context) __asm__("FUN_08ebfd80");

int scanFile(SMemoryBlock *block, int disc, const char *file, FScanBlock scan, void *context)
{
    SFileInfo info;
    int fileSize;
    dbmTrace(&traceDbm, s_scanFile, file);
    int result = getFileInfo(file, disc, &info, &fileSize, 0);
    if (result) {
        if ((short)result)
            dbmTrace(&traceNavError, s_noFileInfo, (short)result, 361, file);
        return -1;
    }
    int scanned;
    int sector = 0;
    int sectorCount = (fileSize + SECTOR_SIZE - 1) / SECTOR_SIZE;
    if (!block) {
        dbmTrace(&traceNavError, s_noBlock, -1, 371);
        return -1;
    }
    if (!scan) {
        dbmTrace(&traceNavError, s_noScan, -1, 377);
        return -1;
    }
    discardBlock(block);
    if (!sectorCount)
        return 0;
    scanned = 0;
    while (sector < sectorCount) {
        int used = block->m_address ? block->m_size : 0;
        int count = sectorCount - sector;
        int size = count * SECTOR_SIZE + SECTOR_ALIGNMENT;
        if (!used) {
            if (!allocateMemory(block, READ_SIZE, size)) {
                collectGarbage(s_reason, READ_SIZE);
                if (!allocateMemory(block, READ_SIZE, size))
                    return -1;
            }
            alignForCd(block, 0);
        } else {
            if (!resizeBlock(block, used + READ_SIZE, used + size)) {
                countPanic(s_init, 0);
                collectGarbage(s_reason, READ_SIZE);
                if (!resizeBlock(block, used + READ_SIZE, used + size)) {
                    if (countPanic(s_panic, 2)) {
                        dbmTrace(&traceDbmWarning, s_panicReached);
                        dumpMemory(s_panicReached);
                    }
                    resetPanic();
                    return -1;
                }
                resetPanic();
            }
            alignForCd(block, used);
        }
        int free = (block->m_size - used) / SECTOR_SIZE;
        if (free > count)
            free = count;
        if (free <= 0)
            assertionFailed(0, s_file, 444);
        if (readSectors(file, &info, 0, sector, free, block->m_address + used)) {
            discardBlock(block);
            return -1;
        }
        int filled = used + free * SECTOR_SIZE;
        if (fileSize - scanned < filled)
            filled = fileSize - scanned;
        if (block->m_size > filled)
            shrinkBlock(block, filled);
        sector += free;
        used = block->m_size;
        if (used > 0) {
            int state = scan(context, block);
            if (state < 0)
                return (short)state;
            scanned += used;
            if (block->m_address)
                scanned -= block->m_size;
            if (state == 0 && scanned == fileSize)
                return 0;
        }
    }
    return -1;
}
