/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c */
#include "dbmMemory.h"

struct SInstallProgress {
    short m_phase;
    short m_2;
    unsigned int m_flags;
    int m_remaining;
    short m_step;
    int m_reached;
    int m_total;
    int m_done;
    int m_count;
    int m_32;
};

int traceLevel(int module) __asm__("FUN_08e854cc");
int navSleep(int milliseconds) __asm__("FUN_08e880d8");
int mountMajorRoads(int number) __asm__("FUN_08eadbf0");
void disableAllocator() __asm__("FUN_08ea9b0c");
int isAllocatorIdle() __asm__("FUN_08ea9b74");
void traceAllocator() __asm__("FUN_08ea9aa8");
void enableAllocator() __asm__("FUN_08ea9b40");
int closeDatabase(int mode) __asm__("FUN_08ec0c44");
void printMemoryStatus(const char *text) __asm__("FUN_08eb7dbc");
void finishUpdate() __asm__("FUN_08eb3074");
const char *getInstallPhaseName(int phase) __asm__("FUN_08eb2598");
void initInstallProgress() __asm__("FUN_08eb260c");
void setInstallProgress(int done, int count) __asm__("FUN_08eb26b0");
void addInstallFlags(unsigned int flags) __asm__("FUN_08eb2734");
void keepOnRestart(int isKept) __asm__("FUN_08eb2764");
short executeSystemUpdate(const char *version) __asm__("FUN_08eb308c");

extern short isInstallStarted __asm__("d_09a5be00");
extern SInstallProgress installProgress __asm__("d_09d22ce4");
extern int installWeights[] __asm__("d_09d22d08");
extern int installOffsets[] __asm__("d_09d22d28");

extern const char pHASENegText[] __asm__("s_0988be10");
extern const char pHASEOPENCDText[] __asm__("s_0988be1c");
extern const char pHASERESOURCEText[] __asm__("s_0988be2c");
extern const char pHASEZFSPEECHText[] __asm__("s_0988be3c");
extern const char pHASEOPENDBText[] __asm__("s_0988be4c");
extern const char pHASEKDVJOBText[] __asm__("s_0988be5c");
extern const char pHASETLTTABLESText[] __asm__("s_0988be6c");
extern const char pHASELOCALAREAText[] __asm__("s_0988be80");
extern const char aNZPHASENText[] __asm__("s_0988be90");
extern const char pHASEUnknownText[] __asm__("s_0988be9c");
extern const char dbmNobssOnRestartText[] __asm__("s_0988beac");
extern const char nULLPointerText[] __asm__("s_0988bec8");
extern const char dbmMemblkOnRestartCrcText[] __asm__("s_0988bf38");
extern const char acdbmExecuteDataUpdateText[] __asm__("s_0988c8a0");
extern const char databaseAllocatorEnabledText[] __asm__("s_0988c8c0");
extern const char mountingOfCurrentCDFailedText[] __asm__("s_0988c8dc");
extern const char acdbmCloseDatabase2DoneText[] __asm__("s_0988c910");
extern const char acdbmExecuteSystemUpdateToText[] __asm__("s_0988c874");

const char *getInstallPhaseName(int phase)
{
    return phase < 0 ? pHASENegText
        : phase == 0 ? pHASEOPENCDText
        : phase == 3 ? pHASERESOURCEText
        : phase == 4 ? pHASEZFSPEECHText
        : phase == 1 ? pHASEOPENDBText
        : phase == 5 ? pHASEKDVJOBText
        : phase == 2 ? pHASETLTTABLESText
        : phase == 6 ? pHASELOCALAREAText
        : phase == 7 ? aNZPHASENText
        : pHASEUnknownText;
}

void initInstallProgress()
{
    if (isInstallStarted)
        return;
    navCoreLock();
    if (!isInstallStarted) {
        installProgress.m_phase = 0;
        installProgress.m_2 = 0;
        installProgress.m_flags = 0;
        installProgress.m_32 = 0;
        isInstallStarted = 1;
    }
    navCoreUnlock();
}

void setInstallProgress(int done, int count)
{
    if (count <= 0)
        count = 1;
    if (done < 0)
        done = 0;
    if (done > count)
        done = count;
    navCoreLock();
    installProgress.m_done = done;
    installProgress.m_count = count;
    installProgress.m_reached = installOffsets[installProgress.m_step]
        + installWeights[installProgress.m_step] * done / count;
    installProgress.m_remaining = installProgress.m_total - installProgress.m_reached;
    navCoreUnlock();
}

void addInstallFlags(unsigned int flags)
{
    navCoreLock();
    installProgress.m_flags |= flags;
    navCoreUnlock();
}

void keepOnRestart(int isKept)
{
    navTrace(navInfo, dbmNobssOnRestartText, isKept);
    SMemoryBlock *block = &navDatabase->m_restart;
    if (!block) {
        navTrace(xacTraceChannel, nULLPointerText, -1, 1654);
        return;
    }
    if (isKept) {
        updateBlockChecksum(block);
        return;
    }
    if (block->m_state == MEMORY_DISABLED) {
        navTrace(xacTraceChannel, dbmMemblkOnRestartCrcText, -1, 1668);
        return;
    }
    block->m_checksum = 0xdeadbeef;
    block->m_state = MEMORY_CHECKED;
}

inline int executeDataUpdate(const char *version)
{
    navTrace(navInfo, acdbmExecuteDataUpdateText, version);
    navTrace(navInfo, databaseAllocatorEnabledText);
    disableAllocator();
    int count = 0;
    while (!isAllocatorIdle()) {
        navSleep(100);
        if (count++ > 10)
            traceAllocator();
    }
    keepOnRestart(0);
    int error = mountMajorRoads(0);
    if (error) {
        navTrace(navInfo, mountingOfCurrentCDFailedText, error);
        keepOnRestart(1);
        enableAllocator();
        return -1;
    }
    closeDatabase(2);
    keepOnRestart(1);
    if (traceLevel(6) > 2)
        printMemoryStatus(acdbmCloseDatabase2DoneText);
    finishUpdate();
    return 0;
}

short executeSystemUpdate(const char *version)
{
    navTrace(navInfo, acdbmExecuteSystemUpdateToText, version);
    return executeDataUpdate(version);
}
