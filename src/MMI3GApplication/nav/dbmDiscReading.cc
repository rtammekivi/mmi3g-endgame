/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "dbmMemory.h"

enum {
    NO_DISC = -101,
    SECTOR_SHIFT = 11,
    POLL_TIME = 25,
    RETRY_TIME = 100,
    SIGNAL_TIME = 10,
    LOADING_LEVEL = 4,
    TASK_INSERTING = 3,
    MODE_DISABLED = 2,
    INSTALL_RUNNING = 3,
    INSERT_WANTED = 1
};

enum { MESSAGE_WAITING = 1, MESSAGE_QUEUED, MESSAGE_RUNNING, MESSAGE_DONE, MESSAGE_FAILED };

struct SFileInfo;

extern int databaseMode __asm__("d_09d2360c");
extern int hasReadSignal __asm__("d_09a5bdfc");
extern int readSignal __asm__("d_09d22cdc");

void initSignal(int *signal) __asm__("FUN_08e85a30");
void clearSignal(int *signal) __asm__("FUN_08e85abc");
void waitForSignal(int time, int *signal) __asm__("FUN_08e85a60");
void wakeReader(int *signal) __asm__("FUN_08e85b10");
int readMessage(int type, const SFileInfo *info, int position, char *data, int size, void (*callback)(int *),
    int *signal) __asm__("FUN_08e8bbd0");
int getMessageState(int type, int *error) __asm__("FUN_08e8bcc0");
void cancelLoading() __asm__("FUN_08eb19e4");
int checkGivingUp(int error) __asm__("FUN_08ebfca0");
int getLoadError(int error) __asm__("FUN_08ebdc9c");
int navSleep(int milliseconds) __asm__("FUN_08e880d8");
int navTime() __asm__("FUN_08e882c4");
int isRouteLoading() __asm__("FUN_08ea9e50");
int isLongJourney() __asm__("FUN_08ea78f4");
int isStandardNavInserted() __asm__("FUN_08eb16e0");
void stopLoadingCorridor(int level) __asm__("FUN_08ea628c");
int isCorridorJobStopped() __asm__("FUN_08ea64d8");
int isCorridorNameStopped() __asm__("FUN_08ea6540");
int getInstallState(int isForced) __asm__("FUN_08eb2664");
void setTaskState(int state) __asm__("FUN_08ea9ba8");
int getRequestedPartNumber() __asm__("FUN_08ead800");
int getMountedPartNumber() __asm__("FUN_08ead7ac");
int getStandardPartNumber() __asm__("FUN_08ead72c");
int mountPartNumber(int number) __asm__("FUN_08eadb20");
void signalMountedDisc() __asm__("FUN_08ec203c");
unsigned int getInsertState() __asm__("FUN_08e8be80");
int isDiscSet() __asm__("FUN_08eb3b9c");
void setNavCd(int part, int state) __asm__("FUN_08eb1664");
void clearNavCd() __asm__("FUN_08eb16a8");
int readSectors(const char *file, const SFileInfo *info, int disc, int sector, int count, char *to)
    __asm__("FUN_08eb1dc0");

extern const char insertNavCdDisabledText[] __asm__("s_0988b768");
extern const char strippedDBDbPartNumberText[] __asm__("s_0988b7b0");
extern const char insertNavCdCanceledText[] __asm__("s_0988b780");
extern const char insertNavCdStoppedText[] __asm__("s_0988b798");
extern const char insertNavCdMountCurrentText[] __asm__("s_0988b7dc");
extern const char insertNavCdMountDbText[] __asm__("s_0988b808");
extern const char dbmLoadSectorsFromCdText[] __asm__("s_0988b6dc");
extern const char dbmLoadSectorsFromCdText2[] __asm__("s_0988b708");
extern const char dbmLoadSectorsFromCdText3[] __asm__("s_0988b830");
extern const char dbmLoadSectorsFromCdText4[] __asm__("s_0988b858");
extern const char dbmLoadSectorsFromCdText5[] __asm__("s_0988b880");
extern const char cdmStartJobReadAlignedText[] __asm__("s_0988b8b0");
extern const char readFromCdFailedNoText[] __asm__("s_0988b8d8");
extern const char cdmStartJobReadAlignedText2[] __asm__("s_0988b8f8");
extern const char readFailedCdmJobStateText[] __asm__("s_0988b980");
extern const char canceledMeanwhileForBlocksKBText[] __asm__("s_0988b9bc");
extern const char loadingReadyForBlocksKBText[] __asm__("s_0988ba38");
extern const char readFailedWithJobErrorText[] __asm__("s_0988ba78");
extern const char readFailedWithJobErrorText2[] __asm__("s_0988bab8");
extern const char readFailedWithCDMERRText[] __asm__("s_0988b734");
extern const char readCDFailedGivingUpText[] __asm__("s_0988bae8");
extern const char loadingFromCDCanceledText[] __asm__("s_0988ba00");
extern const char loadingFromCDStoppedText[] __asm__("s_0988ba1c");
extern const char unexpectedCdJobStateText[] __asm__("s_0988b2d8");

static inline void insertNavCd(int disc)
{
    if (isRouteLoading())
        return;
    if (isLongJourney()) {
        if (!isStandardNavInserted()) {
            stopLoadingCorridor(LOADING_LEVEL);
            isCorridorJobStopped();
        }
        return;
    }
    if (databaseMode == MODE_DISABLED && getInstallState(0) == INSTALL_RUNNING) {
        navTrace(*(const CNavTraceChannel *)0, insertNavCdDisabledText);
        return;
    }
    setTaskState(TASK_INSERTING);
    int part = getRequestedPartNumber();
    if (!part)
        navTrace(*(const CNavTraceChannel *)0, strippedDBDbPartNumberText, part);
    for (;;) {
        unsigned int state = getInsertState();
        if (getLoadError(0)) {
            navTrace(*(const CNavTraceChannel *)0, insertNavCdCanceledText);
            clearNavCd();
            return;
        }
        if (isCorridorJobStopped()) {
            navTrace(*(const CNavTraceChannel *)0, insertNavCdStoppedText);
            clearNavCd();
            return;
        }
        switch (state) {
        case 6:
            if (part) {
                if (getMountedPartNumber() == part) {
                    clearNavCd();
                    return;
                }
                setNavCd(part, state);
                break;
            }
            clearNavCd();
            return;
        case 0:
        case 2:
        case 4:
            clearNavCd();
            break;
        case 12:
            clearNavCd();
            break;
        case 1:
        case 3:
        case 5:
            setNavCd(part, state);
            break;
        case 11:
            setNavCd(part, state);
            break;
        case 9:
        case 10:
            setNavCd(part, state);
            break;
        case 13:
            if (disc == INSERT_WANTED) {
                if (!isDiscSet()) {
                    setNavCd(0, state);
                } else if (!part) {
                    navTrace(navInfo, insertNavCdMountCurrentText);
                    clearNavCd();
                    mountPartNumber(0);
                    signalMountedDisc();
                } else if (getStandardPartNumber() == part) {
                    navTrace(navInfo, insertNavCdMountDbText, part);
                    clearNavCd();
                    mountPartNumber(part);
                    signalMountedDisc();
                } else {
                    setNavCd(part, state);
                }
                break;
            }
            clearNavCd();
            return;
        case 7:
        case 8:
            if (disc == INSERT_WANTED) {
                setNavCd(part, state);
                break;
            }
            clearNavCd();
            return;
        }
        navSleep(POLL_TIME);
    }
}

int readSectors(const char *file, const SFileInfo *info, int disc, int sector, int count, char *to)
{
    navTrace(navInfo, dbmLoadSectorsFromCdText, file, sector, count);
    if (count <= 0) {
        navTrace(navInfo, dbmLoadSectorsFromCdText2);
        return 0;
    }
    int isStarted = 0;
    int start;
    int result;
    int error;
    if (!hasReadSignal) {
        initSignal(&readSignal);
        hasReadSignal = 1;
    }
retry:
    insertNavCd(disc);
    if (getLoadError(0)) {
        if (isStarted)
            cancelLoading();
        navTrace(navInfo, dbmLoadSectorsFromCdText3, file);
        return -1;
    }
    if (isCorridorJobStopped()) {
        if (isStarted)
            cancelLoading();
        navTrace(navInfo, dbmLoadSectorsFromCdText4, file);
        return -1;
    }
    if (!to) {
        navTrace(navInfo, dbmLoadSectorsFromCdText5);
        return 0;
    }
    start = navTime();
    clearSignal(&readSignal);
    result = readMessage(1, info, sector << SECTOR_SHIFT, to, count << SECTOR_SHIFT, wakeReader, &readSignal);
    isStarted = 1;
    if (result) {
        if (checkGivingUp(result)) {
            navTrace(*(const CNavTraceChannel *)0, cdmStartJobReadAlignedText);
        } else if (result == NO_DISC) {
            navTrace(*(const CNavTraceChannel *)0, readFromCdFailedNoText);
            goto retry;
        } else if ((short)result) {
            navTrace(xacTraceChannel, cdmStartJobReadAlignedText2, (short)result, 241);
        }
        return result;
    }
    for (;;) {
        int state = getMessageState(1, &error);
        switch (state) {
        case MESSAGE_DONE:
            if (error) {
                navTrace(navInfo, readFailedCdmJobStateText, state, error);
                return -1;
            }
            if (getLoadError(0)) {
                navTrace(navInfo, canceledMeanwhileForBlocksKBText, count, count * 2, navTime() - start);
                return -1;
            }
            navTrace(navInfo, loadingReadyForBlocksKBText, count, count * 2, navTime() - start);
            return 0;
        case MESSAGE_FAILED:
            if (!error) {
                navTrace(navInfo, readFailedWithJobErrorText, 0, -1);
                error = -1;
            }
            if (checkGivingUp(error)) {
                navTrace(navInfo, readFailedWithJobErrorText2, error);
            } else if (error == NO_DISC) {
                navTrace(navInfo, readFailedWithCDMERRText);
                navSleep(RETRY_TIME);
                goto retry;
            } else if ((short)error) {
                navTrace(xacTraceChannel, readCDFailedGivingUpText, (short)error, 300);
            }
            return error;
        case MESSAGE_WAITING:
        case MESSAGE_QUEUED:
        case MESSAGE_RUNNING:
            if (getLoadError(0)) {
                cancelLoading();
                navTrace(navInfo, loadingFromCDCanceledText);
                return -1;
            }
            if (isCorridorNameStopped()) {
                cancelLoading();
                navTrace(navInfo, loadingFromCDStoppedText);
                return -1;
            }
            waitForSignal(SIGNAL_TIME, &readSignal);
            break;
        default:
            navTrace(xacTraceChannel, unexpectedCdJobStateText, -1, 330, state);
            navSleep(RETRY_TIME);
            goto retry;
        }
    }
}
