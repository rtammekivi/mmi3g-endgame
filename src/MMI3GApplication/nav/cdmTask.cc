/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: atomic_set_value=0x0804b36c stricmp=0x0804a764 */
#include "CCdmJobManager.h"
#include "cdmDriver.h"
#include "cdmTrace.h"

extern const char cdmWaitForCdChangeText[] __asm__("s_09879934");
extern const char waitForRootHandleText[] __asm__("s_09879960");
extern const char deviceIsNotAccessibleText[] __asm__("s_09879978");
extern const char versionVomProcessStartedText[] __asm__("s_09879994");
extern const char startCDMInitializationText[] __asm__("s_098799b8");
extern const char cDMITText[] __asm__("s_098799d4");
extern const char cDMNAVCText[] __asm__("s_098799dc");
extern const char cDMINFOText[] __asm__("s_098799e4");
extern const char initializedText[] __asm__("s_098799ec");
extern const char cDMDriverInitFailsRetryText[] __asm__("s_098799f8");
extern const char endCDMInitializationText[] __asm__("s_09879a18");
extern const char cDMInitNeeds1100sText[] __asm__("s_09879a30");
extern const char versionFromText[] __asm__("s_09879a4c");
extern const char cDMIsInitializedText[] __asm__("s_09879a64");
extern const char cDMInsertStateText[] __asm__("s_09879a78");
extern const char cDMIsNotInitializedText[] __asm__("s_09879a90");
extern const char emptyText[] __asm__("s_09879aa8");
extern const char versionVomEnterMainloopText[] __asm__("s_0987d008");

extern "C" int stricmp(const char *first, const char *second);

class CCdmMediaState;
class CCdmMediaRecognition {
public:
    virtual void v0();
    virtual void v1();
    virtual int isMediumChanged();
};
struct SCdmInitListener {
    int m_isInitialized;
};
struct SCdmTraceTime;

extern SCdmDriver *cdmUpdateDriver __asm__("d_09a5bbc8");
extern SCdmDriver *cdmReadDriver __asm__("d_09a5bbcc");
extern SCdmDriver *cdmDriver __asm__("d_09a5bbd0");
extern SCdmFileHandle cdmRootHandle __asm__("d_09d17614");
extern const char hasUnlimitedAccess __asm__("d_09874986");
extern SCdmTraceTime *const cdmTraceTime __asm__("d_09874e68");

CCdmMediaState *getMediaState() __asm__("FUN_08e8cce0");
void initMediaState(CCdmMediaState *state) __asm__("FUN_08e8cd14");
void updateMediaState(CCdmMediaState *state) __asm__("FUN_08e8d210");
int isRootHandleValid(const SCdmFileHandle *root) __asm__("FUN_08e99398");
int getInsertState() __asm__("FUN_08e8be80");
const char *getInsertStateName(int state) __asm__("FUN_08e991c0");
CCdmMediaRecognition *getMediaRecognition() __asm__("FUN_08e8ebb0");
int recognizeMedium(CCdmMediaRecognition *recognition, int kind, const SCdmFileHandle *root) __asm__("FUN_08e8ebf4");
void setTaskRunning(int isRunning) __asm__("FUN_08e902d0");
void reportState(int state, const char *text) __asm__("FUN_08e9031c");
void reportInit(SCdmInitListener *listener, int state, const char *text) __asm__("FUN_08e9023c");
int getDeviceState() __asm__("FUN_08e904e8");
void initDatabaseDrivers(int isForced) __asm__("FUN_08e980f0");
void setCdDriver(SCdmDriver *driver) __asm__("FUN_08e98de8");
void setDatabaseDriver(SCdmDriver *driver) __asm__("FUN_08e97af0");
SCdmDriver *createCdmDriver() __asm__("FUN_08e8c2d4");
SCdmDriver *createCdmAccess(int isRead) __asm__("FUN_08e8c364");
int initCommunication() __asm__("FUN_08e913dc");
int initDeviceState() __asm__("FUN_08e8d52c");
int getVersion() __asm__("FUN_08e94f48");
int getVersionDate() __asm__("FUN_08e94f5c");
void traceTime(SCdmTraceTime *trace, const char *text) __asm__("FUN_08e89ac0");
void addCommand(const char *name, const char *(*command)(int *state, const char *name)) __asm__("FUN_08e85280");
const char *showInsertState(int *state, const char *name) __asm__("FUN_08e99f2c");
const char *showDatabaseDriver(int *state, const char *name) __asm__("FUN_08e9a06c");
const char *showInfo(int *state, const char *name) __asm__("FUN_08e9097c");
int checkIdle() __asm__("FUN_08e902e8");

void waitForMediumChange(SCdmInitListener *listener) __asm__("FUN_08e9050c");
void runCdm(SCdmInitListener *listener) __asm__("FUN_08e90594");
void initializeCdm(SCdmInitListener *listener) __asm__("FUN_08e90730");
const char *showCdmInfo(int *state, const char *name) __asm__("FUN_08e908c8");
int isCdmBusy() __asm__("FUN_08e90300");

SCdmInitListener *getInitListener() __asm__("FUN_08e9028c");
void startCdmTimers() __asm__("FUN_08e8f6d0");
extern "C" unsigned int atomic_set_value(volatile unsigned int *location, unsigned int value);
void cdmTaskMain() __asm__("FUN_08e990ec");

extern volatile unsigned int isCdmTaskRunning __asm__("d_09d11b3c");

int isCdmBusy()
{
    if (checkIdle())
        return 1;
    return 0;
}

void waitForMediumChange(SCdmInitListener *listener)
{
    unsigned short waited = 0;
    while (waited < 1000 && isRootHandleValid(&cdmRootHandle)) {
        getCdmJobManager()->refusePendingJobs();
        cdmDriver->m_update(cdmDriver);
        sleepTicks(50);
        waited += 50;
        updateMediaState(getMediaState());
    }
    CDM_TRACE(cdmDebug, cdmWaitForCdChangeText);
}

void runCdm(SCdmInitListener *listener)
{
    setTaskRunning(1);
    for (;;) {
        initDatabaseDrivers(0);
        setCdDriver(cdmUpdateDriver);
        for (;;) {
            if (!cdmDriver->m_openRoot(cdmDriver, &cdmRootHandle))
                break;
            cdmDriver->m_update(cdmDriver);
            updateMediaState(getMediaState());
            reportState(getDeviceState(), waitForRootHandleText);
            getCdmJobManager()->refusePendingJobs();
            sleepTicks(50);
        }
        recognizeMedium(getMediaRecognition(), 6, &cdmRootHandle);
        if (getMediaRecognition()->isMediumChanged())
            waitForMediumChange(listener);
        CCdmJobManager *manager = getCdmJobManager();
        int isCheckNeeded = 0;
        manager->m_state = CCdmJobManager::STATE_RUNNING;
        while (manager->isWorkPossible(&cdmRootHandle)) {
            if (hasUnlimitedAccess)
                isCheckNeeded = 1;
            else
                isCheckNeeded = isCheckNeeded || manager->hasActiveUser();
            manager->executeJobs();
            if (isCheckNeeded && manager->isIdleTooLong()) {
                isCheckNeeded = 0;
                manager->m_lastAccess = getTicks();
                cdmDriver->m_update(cdmDriver);
                if (getDeviceState() != 4) {
                    reportState(1, deviceIsNotAccessibleText);
                    break;
                }
            }
            manager->waitForJob();
        }
        manager->m_state = CCdmJobManager::STATE_WAITING;
        sleepTicks(50);
        cdmDriver->m_update(cdmDriver);
        updateMediaState(getMediaState());
    }
}

void initializeCdm(SCdmInitListener *listener)
{
    int start = getTicks();
    int version = getVersion();
    CDM_TRACE(cdmInfo, versionVomProcessStartedText, version, getVersionDate());
    traceTime(cdmTraceTime, startCDMInitializationText);
    initMediaState(getMediaState());
    addCommand(cDMITText, showInsertState);
    addCommand(cDMNAVCText, showDatabaseDriver);
    addCommand(cDMINFOText, showInfo);
    reportInit(listener, 0, initializedText);
    while (!cdmDriver) {
        cdmDriver = createCdmDriver();
        if (!cdmDriver) {
            CDM_TRACE(cdmError, cDMDriverInitFailsRetryText);
            sleepTicks(50);
        }
    }
    cdmReadDriver = createCdmAccess(1);
    cdmUpdateDriver = createCdmAccess(0);
    setDatabaseDriver(cdmDriver);
    initDatabaseDrivers(0);
    setCdDriver(cdmReadDriver);
    initCommunication();
    initDeviceState();
    getMediaState();
    getCdmJobManager();
    traceTime(cdmTraceTime, endCDMInitializationText);
    listener->m_isInitialized = 1;
    CDM_TRACE(cdmInfo, cDMInitNeeds1100sText, getTicks() - start);
}

const char *showCdmInfo(int *state, const char *name)
{
    if (name && stricmp(cDMINFOText, name) == 0) {
        int version = getVersion();
        CDM_TRACE(cdmInfo, versionFromText, version, getVersionDate());
        if (*state == 1) {
            CDM_TRACE(cdmInfo, cDMIsInitializedText);
            CDM_TRACE(cdmInfo, cDMInsertStateText, getInsertStateName(getInsertState()));
        } else {
            CDM_TRACE(cdmInfo, cDMIsNotInitializedText);
        }
        return cDMINFOText;
    }
    return emptyText;
}

void cdmTaskMain()
{
    SCdmInitListener *listener = getInitListener();
    initializeCdm(listener);
    startCdmTimers();
    atomic_set_value(&isCdmTaskRunning, 1);
    int version = getVersion();
    CDM_TRACE(cdmInfo, versionVomEnterMainloopText, version, getVersionDate());
    runCdm(listener);
}
