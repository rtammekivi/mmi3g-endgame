/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop -fno-thread-jumps */
/* asmtree-syms: memcpy=0x08049910 */
#include "kdvData.h"
#include "kdvTrace.h"

enum { FIRST_USAGE = 4, USAGE_COUNT = 16 };

struct SNavLock;

extern SNavLock wayLock __asm__("d_09d2976c");
extern const char s_noInfo[] __asm__("s_0989f71c");
extern const char s_invalidInfo[] __asm__("s_0989f754");

extern "C" void *memcpy(void *to, const void *from, unsigned size);

int lockWays(SNavLock *lock, int timeout) __asm__("FUN_08e890c4");
int unlockWays(SNavLock *lock) __asm__("FUN_08e8916c");
int setUsage(int number, unsigned usage) __asm__("FUN_08ecc7f0");
int readUsage(int number, int *usage) __asm__("FUN_08ecc86c");
int writeUnblockInfo(int number, const SKdvUnblockInfo *info) __asm__("FUN_08ecc8d0");
int readUnblockInfo(int number, SKdvUnblockInfo *info) __asm__("FUN_08ecc958");
int setWayOption(int number, int option) __asm__("FUN_08ecc9e0");
int readWayOption(int number, int *option) __asm__("FUN_08ecca38");
int hasFreeWay() __asm__("FUN_08ecca9c");

static inline int isInvalid(int number)
{
    int isBelow = number < FIRST_USAGE;
    int isAbove = number >= FIRST_USAGE + USAGE_COUNT;
    return isBelow | isAbove;
}

static inline int isEither(int first, int second)
{
    return first | second;
}

int setUsage(int number, unsigned usage)
{
    SKdvData *data = kdvData();
    if ((unsigned)(number - FIRST_USAGE) >= USAGE_COUNT)
        return -1;
    switch (usage) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 6:
        data->m_wayUsages[number - FIRST_USAGE] = usage;
        return 0;
    case 4:
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        data->m_wayUsages[number - FIRST_USAGE] = 0;
        return -1;
    default:
        return -1;
    }
}

int readUsage(int number, int *usage)
{
    SKdvData *data = kdvData();
    if (isEither(!data, !usage) || isInvalid(number))
        return -1;
    *usage = data->m_wayUsages[number - FIRST_USAGE];
    return 0;
}

int writeUnblockInfo(int number, const SKdvUnblockInfo *info)
{
    if (!info) {
        kdvTrace(&traceKdvWay, s_noInfo);
        return -1;
    }
    SKdvData *data = kdvData();
    if (isEither(!data, number < FIRST_USAGE) || number >= FIRST_USAGE + USAGE_COUNT)
        return -1;
    data->m_unblockInfos[number - FIRST_USAGE] = *info;
    return 0;
}

int readUnblockInfo(int number, SKdvUnblockInfo *info)
{
    if (!info)
        return -1;
    SKdvData *data = kdvData();
    if (!data || isInvalid(number)) {
        kdvTrace(&traceKdvWay, s_invalidInfo, number, info);
        return -1;
    }
    *info = data->m_unblockInfos[number - FIRST_USAGE];
    return 0;
}

int setWayOption(int number, int option)
{
    SKdvData *data = kdvData();
    if (isEither(!data, number < FIRST_USAGE) || number >= FIRST_USAGE + USAGE_COUNT)
        return -1;
    data->m_wayOptions[number - FIRST_USAGE] = option;
    return 0;
}

int readWayOption(int number, int *option)
{
    SKdvData *data = kdvData();
    if (isEither(!data, !option) || isInvalid(number))
        return -1;
    *option = data->m_wayOptions[number - FIRST_USAGE];
    return 0;
}

int hasFreeWay()
{
    SKdvData *data = kdvData();
    int result = 0;
    lockWays(&wayLock, -1);
    for (int i = FIRST_USAGE; i < FIRST_USAGE + USAGE_COUNT; i++)
        if (data->m_ways[i].m_state == 1 && !data->m_wayOptions[i - FIRST_USAGE] &&
            (data->m_wayUsages[i - FIRST_USAGE] == 1 || data->m_wayUsages[i - FIRST_USAGE] == 2)) {
            result = 1;
            break;
        }
    unlockWays(&wayLock);
    return result;
}
