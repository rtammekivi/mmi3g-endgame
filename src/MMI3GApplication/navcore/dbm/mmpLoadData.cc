/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "dbmLoading.h"
#include "dbmTrace.h"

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
