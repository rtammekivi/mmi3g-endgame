/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fdefer-pop */
/* asmtree-syms: memmove=0x0804929c */
#include "dbmLoading.h"
#include "dbmTrace.h"

extern const char s_illegalOffset[] __asm__("s_09896310");
extern const char s_illegalSize[] __asm__("s_098963a4");
extern const char s_sectors[] __asm__("s_09896438");
extern const char s_noBlock[] __asm__("s_09896474");
extern const char s_loadFromDisc[] __asm__("s_098964ec");
extern const char s_noMemory[] __asm__("s_098964fc");
extern const char s_noMemoryTrace[] __asm__("s_09896594");
extern const char s_loadCancelled[] __asm__("s_098965cc");
extern const char s_loadFailed[] __asm__("s_098965f0");

extern "C" void *memmove(void *to, const void *from, unsigned size);

char *loadSectors(SMemoryBlock *block, int disc, const SFileInfo *info, const char *file, int fileSize, unsigned crc,
                  int offset, int size, int *error) __asm__("FUN_08ec034c");

char *loadSectors(SMemoryBlock *block, int disc, const SFileInfo *info, const char *file, int fileSize, unsigned crc,
                  int offset, int size, int *error)
{
    if (error)
        *error = 0;
    char *data;
    if (isEither(offset < 0, offset > fileSize)) {
        if (error)
            *error = -1;
        dbmTrace(&traceNavError, s_illegalOffset, -1, 1068, offset, fileSize, size);
        data = 0;
    } else {
        if (size < 0)
            size = fileSize - offset;
        if (size >= 0 && offset + size > fileSize) {
            if (error)
                *error = -1;
            dbmTrace(&traceNavError, s_illegalSize, -1, 1081, size, offset, fileSize);
            data = 0;
        } else {
            int begin = offset / SECTOR_SIZE;
            int end = offset + size;
            int endSector = (end + SECTOR_SIZE - 1) / SECTOR_SIZE;
            int count = endSector - begin;
            dbmTrace(&traceDbm, s_sectors, begin, endSector, count);
            if (!block) {
                if (error)
                    *error = -1;
                dbmTrace(&traceNavError, s_noBlock, -1, 1100);
                return 0;
            }
            allocateSectors(block, count);
            if (!block->m_address) {
                collectGarbage(s_loadFromDisc, count * SECTOR_SIZE + SECTOR_ALIGNMENT);
                allocateSectors(block, count);
                if (!block->m_address) {
                    if (s_dbmData->m_state == INSTALLED)
                        dbmTrace(&traceNavError, s_noMemory, -1, 1112, count, file, fileSize);
                    else
                        dbmTrace(&traceDbm, s_noMemoryTrace, count, file, fileSize);
                    if (error)
                        *error = -1;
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
                    dbmTrace(&traceNavError, s_loadFailed, (short)result, 1137, file);
                return 0;
            }
            if (areBoth(offset == 0, size == fileSize)) {
                setBlockSize(block, fileSize);
                checkBlockCrc(block, crc);
                data = block->m_address;
            } else {
                setBlockSize(block, end - begin * SECTOR_SIZE);
                data = block->m_address + offset - begin * SECTOR_SIZE;
            }
        }
    }
    return data;
}
