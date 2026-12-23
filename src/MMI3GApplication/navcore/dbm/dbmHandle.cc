/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "dbmLoading.h"
#include "dbmTrace.h"

struct SFileHandle;

struct SHandleInfo {
    char m_name[24];
};

extern const char s_loadHandle[] __asm__("s_09896674");
extern const char s_mapError[] __asm__("s_098966c0");
extern const char s_noHandleInfo[] __asm__("s_098966e8");
extern const char s_handleType[] __asm__("s_09896760");

int getHandleInfo(const SFileHandle *handle, int *type, SHandleInfo *info, int size, int *fileSize, unsigned *crc)
    __asm__("FUN_08eb19a8");
int isLegalHandle(int type) __asm__("FUN_08eb19bc");
char *loadHandleSectors(SMemoryBlock *block, int disc, const SFileHandle *handle, const SHandleInfo *info, int fileSize,
                        unsigned crc, int offset, int size, int *error) __asm__("FUN_08ec034c");
char *loadHandlePart(SMemoryBlock *block, const SFileHandle *handle, int offset, int size, int *error)
    __asm__("FUN_08ec05c8");

char *loadHandlePart(SMemoryBlock *block, const SFileHandle *handle, int offset, int size, int *error)
{
    dbmTrace(&traceDbm, s_loadHandle, offset, size);
    if (error)
        *error = 0;
    int type;
    SHandleInfo info;
    int fileSize;
    unsigned crc;
    int result = getHandleInfo(handle, &type, &info, 24, &fileSize, &crc);
    if (result) {
        if (error) {
            *error = result == DBM_DISC_ERROR ? DBM_DISC_ERROR : -1;
            dbmTrace(&traceDbm, s_mapError, result, *error);
        }
        if ((short)result)
            dbmTrace(&traceNavError, s_noHandleInfo, (short)result, 987);
        return 0;
    }
    if (!isLegalHandle(type)) {
        dbmTrace(&traceNavError, s_handleType, -1, 993, type);
        if (error)
            *error = -1;
        return 0;
    }
    return loadHandleSectors(block, 0, handle, &info, fileSize, crc, offset, size, error);
}
