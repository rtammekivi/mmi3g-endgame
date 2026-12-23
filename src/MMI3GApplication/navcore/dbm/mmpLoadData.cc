/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "dbmLoading.h"
#include "dbmTrace.h"

extern const char s_loadFile[] __asm__("s_09898e6c");
extern const char s_noFileInfo[] __asm__("s_09898ebc");
extern const char s_illegalOffset[] __asm__("s_09898f44");
extern const char s_illegalSize[] __asm__("s_09898fdc");
extern const char s_sectors[] __asm__("s_09899074");
extern const char s_noBlock[] __asm__("s_098990b0");
extern const char s_loadFromDisc[] __asm__("s_0989912c");
extern const char s_loadIntoArea[] __asm__("s_0989913c");
extern const char s_noMemory[] __asm__("s_0989914c");
extern const char s_noMemoryTrace[] __asm__("s_098991e8");
extern const char s_loadCancelled[] __asm__("s_09899220");
extern const char s_loadFailed[] __asm__("s_09899244");

enum { DISC_AREA = 0, LOCAL_AREA = 1, NAV_DISC = 1, WHOLE_FILE = -1 };

char *loadAreaPart(int area, SMemoryBlock *block, const char *file, int offset, int size) __asm__("FUN_08ec3ab4");
char *loadWholeAreaFile(int area, SMemoryBlock *block, const char *file) __asm__("FUN_08ec3b20");

char *loadAreaPart(int area, SMemoryBlock *block, const char *file, int offset, int size)
{
    char *data;
    if (checkDisc(discNumber()))
        data = 0;
    else
        data = loadAreaFile(area, block, NAV_DISC, file, offset, size);
    closeDisc();
    return data;
}

char *loadWholeAreaFile(int area, SMemoryBlock *block, const char *file)
{
    char *data;
    if (checkDisc(discNumber()))
        data = 0;
    else
        data = loadAreaFile(area, block, NAV_DISC, file, 0, WHOLE_FILE);
    closeDisc();
    return data;
}

static inline char *loadFileSectors(int area, SMemoryBlock *block, int disc, const SFileInfo *info, const char *file,
                                    int length, unsigned crc, int offset, int size, int *error)
{
    if (error)
        *error = 0;
    if (isEither(offset < 0, offset > length)) {
        if (error)
            *error = -1;
        dbmTrace(&traceNavError, s_illegalOffset, -1, 237, offset, length, size);
        return 0;
    }
    if (size < 0)
        size = length - offset;
    if (size >= 0 && offset + size > length) {
        if (error)
            *error = -1;
        dbmTrace(&traceNavError, s_illegalSize, -1, 250, size, offset, length);
        return 0;
    }
    int begin = offset / SECTOR_SIZE;
    int end = offset + size;
    int endSector = (end + SECTOR_SIZE - 1) / SECTOR_SIZE;
    int count = endSector - begin;
    dbmTrace(&traceDbm, s_sectors, begin, endSector, count);
    if (!block) {
        if (error)
            *error = -1;
        dbmTrace(&traceNavError, s_noBlock, -1, 269);
        return 0;
    }
    allocateAreaSectors(area, block, count);
    if (!block->m_address) {
        switch (area) {
        case DISC_AREA:
            collectGarbage(s_loadFromDisc, count * SECTOR_SIZE + SECTOR_ALIGNMENT);
            break;
        case LOCAL_AREA:
            collectAreaGarbage(s_loadIntoArea, count * SECTOR_SIZE + SECTOR_ALIGNMENT);
            break;
        }
        allocateAreaSectors(area, block, count);
        if (!block->m_address) {
            if (error)
                *error = -1;
            if (s_dbmData->m_state == INSTALLED)
                dbmTrace(&traceNavError, s_noMemory, -1, 295, count, file, length);
            else
                dbmTrace(&traceDbm, s_noMemoryTrace, count, file, length);
            return 0;
        }
    }
    int result = readSectors(file, info, disc, begin, count, block->m_address);
    if (result) {
        discardBlock(block);
        if (jobError(0) || isPowerDown()) {
            dbmTrace(&traceDbm, s_loadCancelled, file);
            return 0;
        }
        if ((short)result)
            dbmTrace(&traceNavError, s_loadFailed, (short)result, 320, file);
        return 0;
    }
    if (areBoth(offset == 0, size == length)) {
        setBlockSize(block, length);
        checkBlockCrc(block, crc);
        return block->m_address;
    }
    setBlockSize(block, end - begin * SECTOR_SIZE);
    return block->m_address + offset - begin * SECTOR_SIZE;
}

char *loadAreaFile(int area, SMemoryBlock *block, int disc, const char *file, int offset, int size)
{
    SFileInfo info;
    unsigned fileCrc;
    int fileSize;
    dbmTrace(&traceDbm, s_loadFile, file, offset, size);
    int result = getFileInfo(file, disc, &info, &fileSize, &fileCrc);
    if (result) {
        if ((short)result)
            dbmTrace(&traceNavError, s_noFileInfo, (short)result, 184, file, disc);
        return 0;
    }
    return loadFileSectors(area, block, disc, &info, file, fileSize, fileCrc, offset, size, 0);
}
