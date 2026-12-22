/* cflags: -gcc=3.4 -O3 -fdelayed-branch -fno-strict-aliasing -falign-functions=2 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -fno-gcse */

enum { SYSTEM_TIME_VERSION = 1, ERROR_IO = 5 };

typedef struct {
    short version;
    short offset;
    int base;
} SSystemTime;

extern volatile SSystemTime *systemTime __asm__("d_09ce0108");

int *errorNumber(void) __asm__("FUN_0804acc0");
int unmapMemory(void *address, unsigned size) __asm__("FUN_08049344");
int currentTime(int *time) __asm__("FUN_0804ba6c");

void closeSystemTime(void) __asm__("FUN_08555a28");
int checkSystemTime(void) __asm__("FUN_08555a60");
int openSystemTime(void) __asm__("FUN_08555a98");
int clockTime(int clock, int *time) __asm__("FUN_08048c28");
int hbTime(int *time) __asm__("FUN_08555b8c");
int hbClockGetTime(int *time) __asm__("FUN_08555bec");

void closeSystemTime(void)
{
    if (systemTime) {
        unmapMemory((void *)systemTime, 4);
        systemTime = 0;
    }
}

static inline int isMapped(void)
{
    int result = 0;
    if (!systemTime || systemTime->version != SYSTEM_TIME_VERSION || systemTime->offset < 0)
        result = -1;
    return result;
}

int checkSystemTime(void)
{
    return isMapped();
}

int hbTime(int *time)
{
    int base = 0;
    *errorNumber() = 0;
    if (!openSystemTime() && systemTime)
        base = systemTime->base;
    else
        *errorNumber() = ERROR_IO;
    int now = currentTime(0) + base;
    if (time)
        *time = now;
    return now;
}

int hbClockGetTime(int *time)
{
    int result = -1;
    *errorNumber() = 0;
    openSystemTime();
    if (time) {
        result = clockTime(0, time);
        if (result != 0) {
            result = -1;
        } else if (openSystemTime() == 0) {
            *time += systemTime->base;
            goto done;
        }
        *errorNumber() = ERROR_IO;
        result = -1;
    }
done:
    return result;
}
