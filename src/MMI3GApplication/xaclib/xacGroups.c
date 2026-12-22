/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop */

#include "xacEndian.h"
#include "xacTrace.h"

extern const char s_infoBeginCheck[] __asm__("s_09435ca8");
extern const char s_infoEndCheck[] __asm__("s_09435cd4");
extern const char s_groupBeginCheck[] __asm__("s_09435d58");
extern const char s_groupEndCheck[] __asm__("s_09435d84");
extern const char s_areaBeginCheck[] __asm__("s_09435e60");
extern const char s_areaEndCheck[] __asm__("s_09435e8c");
extern const char s_areaGroupBeginCheck[] __asm__("s_09435f28");
extern const char s_areaGroupEndCheck[] __asm__("s_09435f50");
extern char g_areaInfoMutex[] __asm__("d_0943605c");
extern char g_groupInfoMutex[] __asm__("d_09435fc4");
extern char g_groupOfMutex[] __asm__("d_09435fe8");
extern char g_areaGroupMutex[] __asm__("d_0943600c");

int xacFindGroup(int number) __asm__("FUN_0828091c");
int xacGetAreaGroup(int number) __asm__("FUN_0827e02c");
unsigned xacReadLong(const char *data) __asm__("FUN_08277f0a");
char *xacGetGroupChunk(void) __asm__("FUN_08eb3b5c");
char *xacGetAreaGroupChunk(void) __asm__("FUN_08eb3b24");
int xacGetGroupNumber(int index) __asm__("FUN_0827d9d0");
int xacGetGroupOf(int number) __asm__("FUN_0827daf4");
int xacGetAreaGroupOf(int number) __asm__("FUN_0827dc60");

int xacGetGroupNumber(int index)
{
    short i;
    int number, mark, count;
    char *data;
    xacLock(g_groupInfoMutex);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_infoBeginCheck);
        goto failed;
    }
    data = xacGetGroupChunk();
    if (!data)
        goto failed;
    if ((unsigned short)(XAC_SHORT(data + 20) - 1) > 2)
        goto failed;
    count = XAC_SHORT(data + 26);
    if (index < 0)
        goto failed;
    if (index >= count)
        goto failed;
    data += xacReadLong(data + 22);
    for (i = 0; i < index; i++) {
        if (data[0] != 'G' || data[1] != 'R')
            goto failed;
        data += XAC_SIZE(data + 2);
    }
    number = XAC_SHORT(data + 4);
    if (number < 0)
        goto failed;
    if (mark != xacCheckMark()) {
        xacTrace(s_infoEndCheck);
        goto failed;
    }
    xacUnlock(g_groupInfoMutex, 145);
    return number;
failed:
    xacUnlock(g_groupInfoMutex, 150);
    return -1;
}

int xacGetGroupOf(int number)
{
    short i, j;
    int group = -1, mark, count, members;
    char *data;
    xacLock(g_groupOfMutex);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_groupBeginCheck);
        goto failed;
    }
    data = xacGetGroupChunk();
    if (!data)
        goto failed;
    if ((unsigned short)(XAC_SHORT(data + 20) - 1) > 2)
        goto failed;
    count = XAC_SHORT(data + 26);
    data += xacReadLong(data + 22);
    for (i = 0; i < count; i++) {
        if (data[0] != 'G' || data[1] != 'R')
            goto failed;
        members = XAC_SHORT(data + 6);
        if (members <= 0)
            goto failed;
        for (j = 0; j < members; j++)
            if (number == XAC_SHORT(data + 8 + 2 * j)) {
                group = XAC_SHORT(data + 4);
                if (group < 0)
                    goto failed;
                goto found;
            }
        data += XAC_SIZE(data + 2);
    }
found:
    if (mark != xacCheckMark()) {
        xacTrace(s_groupEndCheck);
        goto failed;
    }
    xacUnlock(g_groupOfMutex, 303);
    return group;
failed:
    xacUnlock(g_groupOfMutex, 308);
    return -1;
}

int xacGetAreaGroupOf(int number)
{
    short i, j;
    int group = -1, mark, count, members;
    char *data;
    xacLock(g_areaGroupMutex);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_areaBeginCheck);
        goto failed;
    }
    data = xacGetAreaGroupChunk();
    if (!data)
        goto failed;
    if ((unsigned short)(XAC_SHORT(data + 20) - 1) > 3)
        goto failed;
    count = XAC_SHORT(data + 26);
    data += xacReadLong(data + 22);
    for (i = 0; i < count; i++) {
        if (data[0] != 'G' || data[1] != 'R')
            goto failed;
        members = XAC_SHORT(data + 6);
        if (members <= 0)
            goto failed;
        for (j = 0; j < members; j++)
            if (number == XAC_SHORT(data + 8 + 2 * j)) {
                group = XAC_SHORT(data + 4);
                if (group < 0)
                    goto failed;
                goto found;
            }
        data += XAC_SIZE(data + 2);
    }
found:
    if (mark != xacCheckMark()) {
        xacTrace(s_areaEndCheck);
        goto failed;
    }
    xacUnlock(g_areaGroupMutex, 539);
    return group;
failed:
    xacUnlock(g_areaGroupMutex, 544);
    return -1;
}

int xacGetAreaGroup(int number)
{
    short i, j, version;
    int group = 0, mark, count, members;
    char *data;
    xacLock(g_areaInfoMutex);
    mark = xacCheckMark();
    if (mark < 0) {
        xacTrace(s_areaGroupBeginCheck);
        goto failed;
    }
    data = xacGetAreaGroupChunk();
    if (!data)
        goto failed;
    version = XAC_SHORT(data + 20);
    if ((unsigned short)(version - 1) <= 1) {
        group = xacFindGroup(number);
        if (group <= 0)
            goto failed;
    } else {
        if ((unsigned short)(version - 3) > 1)
            goto failed;
        count = XAC_SHORT(data + 32);
        data += xacReadLong(data + 28);
        for (i = 0; i < count; i++, data += XAC_SIZE(data + 2)) {
            if (data[0] != 'L' || data[1] != 'D')
                goto failed;
            members = XAC_SHORT(data + 12);
            if (members <= 0)
                goto failed;
            if (number >= XAC_SHORT(data + 14) && number <= XAC_SHORT(data + 12 + 2 * members))
                for (j = 0; j < members; j++)
                    if (number == XAC_SHORT(data + 14 + 2 * j)) {
                        group = XAC_SIZE(data + 4);
                        if (group <= 0)
                            goto failed;
                        goto found;
                    }
        }
    }
found:
    if (mark != xacCheckMark()) {
        xacTrace(s_areaGroupEndCheck);
        goto failed;
    }
    xacUnlock(g_areaInfoMutex, 782);
    return group;
failed:
    xacUnlock(g_areaInfoMutex, 787);
    return 0;
}
