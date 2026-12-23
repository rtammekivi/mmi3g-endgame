/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "dbmMemory.h"

enum EMountState { MOUNT_IDLE, MOUNT_QUEUED, MOUNT_STARTED, MOUNT_RUNNING, MOUNT_READY, MOUNT_FAILED };

enum { USER_DATABASE = 1, WAIT_TIME = 25 };

void initSignal(int *signal) __asm__("FUN_08e85a30");
void resetSignal(int *signal) __asm__("FUN_08e85abc");
void setSignal(int *signal) __asm__("FUN_08e85b10");
void waitForSignal(int time, int *signal) __asm__("FUN_08e85a60");
int getLoadError(int error) __asm__("FUN_08ebdc9c");
int isCorridorJobStopped() __asm__("FUN_08ea64d8");
int isCorridorNameStopped() __asm__("FUN_08ea6540");
int getMountTime() __asm__("FUN_08e882c4");
int getRequiredMemory() __asm__("FUN_08e8bb50");
char *allocatePool(SMemoryBlock *block, int size) __asm__("FUN_08ec43cc");
void requestRouteMemory(const char *name, int size) __asm__("FUN_08ec4408");
int startMounting(int user, int target, char *buffer, int size, int disc, void (*callback)(int *signal), int *signal)
    __asm__("FUN_08e8bc48");
unsigned int getMountState(int user, int *error) __asm__("FUN_08e8bcc0");
void cancelMounting() __asm__("FUN_08eb19e4");
int mountTargetDisc(int disc, int target, int hasBuffer) __asm__("FUN_08eb1ae8");

extern int isMountSignalReady __asm__("d_09a5bdf8");
extern int mountSignal __asm__("d_09d22cd4");

extern const char dbmMountAsTargetDiscText[] __asm__("s_0988b3c0");
extern const char dbmMountAsTargetDiscText2[] __asm__("s_0988b3f4");
extern const char dbmMountAsTargetDiscText3[] __asm__("s_0988b41c");
extern const char dbmMountAsTargetDiscText4[] __asm__("s_0988b444");
extern const char dbmMountAsTargetDiscText5[] __asm__("s_0988b460");
extern const char cdmStartJobMountCurrentText[] __asm__("s_0988b4f8");
extern const char dbmMountAsTargetDiscText6[] __asm__("s_0988b538");
extern const char mountingReadyUsedSec100TicksText[] __asm__("s_0988b5c8");
extern const char dbmMountAsTargetDiscText7[] __asm__("s_0988b5f0");
extern const char mountingCanceledGetTheFinalText[] __asm__("s_0988b67c");
extern const char mountingStoppedGetTheFinalText[] __asm__("s_0988b6ac");
extern const char unexpectedCdJobStateText[] __asm__("s_0988b2d8");

inline SMemoryBlock *getMountBlock()
{
    return &navDatabase->m_mount;
}

int mountTargetDisc(int disc, int target, int hasBuffer)
{
    SMemoryBlock *block = getMountBlock();
    navTrace(navInfo, dbmMountAsTargetDiscText, target, hasBuffer);
    if (!isMountSignalReady) {
        initSignal(&mountSignal);
        isMountSignalReady = 1;
    }
    resetSignal(&mountSignal);
    if (getLoadError(0)) {
        navTrace(navInfo, dbmMountAsTargetDiscText2);
        return -1;
    }
    if (isCorridorJobStopped()) {
        navTrace(navInfo, dbmMountAsTargetDiscText3);
        return -1;
    }
    char *buffer = 0;
    int size = 0;
    int start = getMountTime();
    if (hasBuffer == 1) {
        unlinkBlock(block);
        size = getRequiredMemory();
        buffer = allocatePool(block, size);
        if (!buffer) {
            requestRouteMemory(dbmMountAsTargetDiscText4, size);
            buffer = allocatePool(block, size);
        }
        if (!buffer) {
            XAC_TRACE(dbmMountAsTargetDiscText5, -1, 1217, size);
            size = 0;
            buffer = 0;
        } else {
            disableMemoryBlock(block);
            resetData(block);
        }
    }
    navTrace(navInfo, cdmStartJobMountCurrentText, USER_DATABASE, target, size);
    int error = startMounting(USER_DATABASE, target, buffer, size, disc, setSignal, &mountSignal);
    if (error) {
        if ((short)error)
            XAC_TRACE(dbmMountAsTargetDiscText6, (short)error, 1239, error);
    } else {
        for (;;) {
            int jobError;
            unsigned int state = getMountState(USER_DATABASE, &jobError);
            switch (state) {
            case MOUNT_READY:
                error = 0;
                navTrace(navInfo, mountingReadyUsedSec100TicksText, getMountTime() - start);
                goto end;
            case MOUNT_FAILED:
                error = jobError;
                if ((short)error)
                    XAC_TRACE(dbmMountAsTargetDiscText7, (short)error, 1264, error);
                goto end;
            case MOUNT_QUEUED:
            case MOUNT_STARTED:
            case MOUNT_RUNNING:
                if (getLoadError(0)) {
                    cancelMounting();
                    navTrace(navInfo, mountingCanceledGetTheFinalText);
                }
                if (isCorridorNameStopped()) {
                    cancelMounting();
                    navTrace(navInfo, mountingStoppedGetTheFinalText);
                }
                waitForSignal(WAIT_TIME, &mountSignal);
                break;
            case MOUNT_IDLE:
                error = -1;
                XAC_TRACE(unexpectedCdJobStateText, -1, 1298, state);
                goto end;
            }
        }
    }
end:
    if (hasBuffer == 1)
        unlinkBlock(block);
    return (short)error;
}
