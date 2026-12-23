/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fdefer-pop */
#include "dbmLoading.h"
#include "dbmTrace.h"

enum { NAV_DISC = 1, EXTERNAL_DISC = 0, WHOLE_FILE = -1 };

extern const char s_waitForDisc[] __asm__("s_098962bc");
extern const char s_wrongDisc[] __asm__("s_098962e0");
extern const char s_noDisc[] __asm__("s_09896300");
extern const char s_noFileInfo[] __asm__("s_098961b0");
extern const char s_loadFile[] __asm__("s_098967d4");
extern const char s_noExternalDisc[] __asm__("s_09896878");

int insertedDisc() __asm__("FUN_08ead800");
int requestedDisc() __asm__("FUN_08ead768");
int waitForDisc(const char *reason) __asm__("FUN_08eb235c");
int printText(char *to, int size, const char *format, ...) __asm__("FUN_08e85840");
int isExternalNavDisc() __asm__("FUN_08eb1710");
int readFile(const char *file, int disc, char *to, int offset, int size) __asm__("FUN_08ebfd80");
char *loadSectors(SMemoryBlock *block, int disc, const SFileInfo *info, const char *file, int fileSize, unsigned crc,
                  int offset, int size, int *error) __asm__("FUN_08ec034c");
int readNavFile(const char *file, char *to, int offset, int size) __asm__("FUN_08ec0050");
char *loadNavFilePart(SMemoryBlock *block, const char *file, int offset, int size) __asm__("FUN_08ec0780");
char *loadExternalFile(SMemoryBlock *block, const char *file) __asm__("FUN_08ec07e8");

int readNavFile(const char *file, char *to, int offset, int size)
{
    int result;
    if (checkDisc(discNumber()))
        result = -1;
    else
        result = readFile(file, NAV_DISC, to, offset, size);
    closeDisc();
    return result;
}

int waitForNavDisc(const char *reason)
{
    dbmTrace(&traceDbm, s_waitForDisc, reason);
    int inserted = insertedDisc();
    int requested = requestedDisc();
    if (areBoth(inserted != 0, inserted != requested)) {
        char text[32];
        printText(text, 30, s_wrongDisc, requested, inserted);
        return waitForDisc(text);
    }
    if (!isExternalDiscInserted())
        return waitForDisc(s_noDisc);
    return 0;
}

char *loadFilePart(SMemoryBlock *block, int disc, const char *file, int offset, int size)
{
    SFileInfo info;
    int fileSize;
    unsigned crc;
    dbmTrace(&traceDbm, s_loadFile, file, offset, size);
    int result = getFileInfo(file, disc, &info, &fileSize, &crc);
    if (result) {
        if ((short)result)
            dbmTrace(&traceNavError, s_noFileInfo, (short)result, 1025, file, disc);
        return 0;
    }
    return loadSectors(block, disc, &info, file, fileSize, crc, offset, size, 0);
}

char *loadNavFilePart(SMemoryBlock *block, const char *file, int offset, int size)
{
    char *data;
    if (checkDisc(discNumber()))
        data = 0;
    else
        data = loadFilePart(block, NAV_DISC, file, offset, size);
    closeDisc();
    return data;
}

char *loadExternalFile(SMemoryBlock *block, const char *file)
{
    if (!isExternalNavDisc()) {
        dbmTrace(&traceDbm, s_noExternalDisc);
        return 0;
    }
    return loadFilePart(block, EXTERNAL_DISC, file, 0, WHOLE_FILE);
}

char *loadFile(SMemoryBlock *block, const char *file)
{
    char *data;
    if (checkDisc(discNumber()))
        data = 0;
    else
        data = loadFilePart(block, NAV_DISC, file, 0, WHOLE_FILE);
    closeDisc();
    return data;
}
