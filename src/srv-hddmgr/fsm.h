#ifndef FSM_H
#define FSM_H

#include <pthread.h>
#include "hddmgr.h"
#include "eide.h"
#include "smart.h"

enum {
    FSM_NONE,
    FSM_INIT,
    FSM_GO_ATTACHED,
    FSM_ATTACHED,
    FSM_GO_IDLE,
    FSM_IDLE,
    FSM_GO_DETACHED,
    FSM_DETACHED,
    FSM_GO_HDD_MALFUNCTION,
    FSM_HDD_MALFUNCTION,
    FSM_TERMINATE
};

enum {
    TIMER_STATE,
    TIMER_TEMPERATURE,
    TIMER_HEIGHT,
    TIMER_DIAGNOSTICS,
    TIMER_COUNT
};

#define HISTORY_VALID 1
#define HISTORY_FILLED 2
#define HISTORY_MAX 256

#define EVENT_ATTACHED 1
#define EVENT_IDLE 2
#define EVENT_DETACHED 4
#define EVENT_MALFUNCTION 8
#define EVENT_RECOVERED 0x10
#define EVENT_REINIT 0x20

#define COND_TEMP_MASK 7
#define COND_HEIGHT_MASK 0x38
#define COND_TEMP_GRADIENT 0x40
#define COND_DETACH 0x24
#define COND_SMART_MISSING 0x80
#define COND_SMART_MISSING_MANY 0x100
#define COND_SMART_FAILING 0x200
#define COND_OPEN_FAILED 0x400
#define COND_POLL_FAILED 0x800
#define COND_SMART_FAILED 0x1000
#define COND_COMM_MASK 0x1c00
#define COND_DETACH_ACTIVE 0x2000
#define COND_CHECK_RUNNING 0x4000
#define COND_CHECK_FAILED 0x8000
#define COND_DEBUG 0x10000
#define COND_TEMP_POLLED 0x20000
#define COND_HEIGHT_LOADED 0x40000
#define COND_DIAG_UNAVAILABLE 0x20000000
#define COND_HEIGHT_UNAVAILABLE 0x40000000
#define COND_TEMP_UNAVAILABLE 0x80000000

typedef struct fsm_iface {
    pthread_rwlock_t lock;
    smart_info_t smart;
    int state;
    unsigned conditions;
    unsigned timestamp;
    int nextState;
    unsigned lastConditions;
    int timeLeft;
    unsigned powerMode;
    int temp;
    int tempGradient;
    int gradientInterval;
    int height;
    int request;
    int requestValid;
    int loadedHeight;
    int heightValid;
    int debugEnable;
    int debugState;
    int debugDelay;
    int debugTemp;
    int debugTempValid;
    unsigned char changed;
} fsm_iface_t;

typedef struct temp_history {
    unsigned flags;
    unsigned size;
    unsigned index;
    int *values;
    int gradient;
} temp_history_t;

typedef struct spin_history {
    unsigned flags;
    unsigned size;
    unsigned index;
    unsigned char *values;
    int sum;
    unsigned ratio;
} spin_history_t;

typedef struct fsm {
    fsm_iface_t *iface;
    smart_info_t *smart;
    pthread_rwlock_t lock;
    temp_history_t temps;
    spin_history_t spins;
    unsigned state;
    unsigned step;
    int next;
    unsigned events;
    int again;
    int smartUpdated;
    int changes;
    int idleEntered;
    unsigned timestamp;
    unsigned powerMode;
    int temp;
    int tempGradient;
    int gradientInterval;
    int height;
    unsigned tempCond;
    unsigned heightCond;
    unsigned tempPending;
    unsigned heightPending;
    unsigned tempTime;
    unsigned heightTime;
    unsigned tempFiltered;
    unsigned heightFiltered;
    unsigned diagCond;
    unsigned recovery;
    unsigned conditions;
    unsigned detachCond;
    int reportState;
    int reportNext;
    unsigned lastConditions;
    int timeLeft;
    unsigned retries;
    int pollErrors;
    unsigned commCond;
    int reinit;
    int needAttach;
    int needDetach;
    int mounted;
    int holdDetached;
    unsigned expired;
    int timers[TIMER_COUNT];
    int request;
    int requestValid;
    int loadedHeight;
    int heightValid;
    int debugMode;
    int debugState;
    int debugDelay;
    unsigned checkMask;
    int eepromRead;
    int checksDone;
} fsm_t;

extern fsm_t hddMgrFsmState __asm__("d_0805691c");
extern fsm_iface_t hddMgrFsmIface __asm__("d_08057e08");
extern smart_info_t hddMgrSmart __asm__("d_08057db8");
extern eide_t hddMgrEide __asm__("d_08057edc");
extern hddmgr_ctl_t hddMgrCheckCtl __asm__("d_08057d80");
extern int hddMgrServerId __asm__("d_08056a54");
extern int hddMgrPulseCount __asm__("d_08056a58");
extern int fsmConnectionErrors __asm__("d_08056a5c");
extern int fsmHeightErrors __asm__("d_08056a60");
extern int fsmTempErrors __asm__("d_08056a64");
extern int fsmGradientReported __asm__("d_08056a68");

int hddMgrCountDevs(void) __asm__("FUN_08044270");
int hddMgrDetachAll(void) __asm__("FUN_08044464");
int hddMgrFindServer(const char *name, pid_t pid, char *buf, unsigned size, pid_t *server) __asm__("FUN_080455c4");
int hddMgrAttachPaths(void) __asm__("FUN_08045a5c");
int hddMgrWaitForPartitions(int timeout, int *pending) __asm__("FUN_08045b14");
int hddMgrMountPartitions(int mode, int *mounted, unsigned *mask) __asm__("FUN_08045cd8");
int hddMgrClearPartitions(void) __asm__("FUN_08045e60");
int hddMgrUnmountPartitions(int *unmounted, unsigned *mask) __asm__("FUN_08045e9c");
int hddMgrWaitQueueIdle(int tries) __asm__("FUN_0804698c");
int hddMgrWaitHandlersIdle(int tries) __asm__("FUN_080469e8");
int hddMgrSetAccess(int sup, int adv, int def, int unblock) __asm__("FUN_08046c38");
int helperPerformDiskChecks(unsigned mask, hddmgr_ctl_t *ctl) __asm__("FUN_08048db4");
int helperGetDiskChecksState(hddmgr_ctl_t *ctl) __asm__("FUN_08048e90");
unsigned helperGetArg(hddmgr_ctl_t *ctl) __asm__("FUN_08048f10");

int fsmAttachDelay(fsm_t *fsm, unsigned timer) __asm__("FUN_0804b450");
unsigned fsmEvaluate(fsm_t *fsm) __asm__("FUN_0804b464");
int fsmDefault(fsm_t *fsm) __asm__("FUN_0804b534");
int fsmStateInit(fsm_t *fsm) __asm__("FUN_0804b5e4");
int fsmStateGoAttached(fsm_t *fsm) __asm__("FUN_0804b840");
int fsmStateAttached(fsm_t *fsm) __asm__("FUN_0804ba68");
int fsmStateGoIdle(fsm_t *fsm) __asm__("FUN_0804bc14");
int fsmStateIdle(fsm_t *fsm) __asm__("FUN_0804bd50");
int fsmStateGoDetached(fsm_t *fsm) __asm__("FUN_0804bef0");
int fsmStateDetached(fsm_t *fsm) __asm__("FUN_0804bfe0");
int fsmStateTerminate(fsm_t *fsm) __asm__("FUN_0804c164");
int fsmStateGoMalfunction(fsm_t *fsm) __asm__("FUN_0804c3d8");
int fsmStateMalfunction(fsm_t *fsm) __asm__("FUN_0804c558");
int fsmStateDebug(fsm_t *fsm) __asm__("FUN_0804c638");
int fsmConnect(eide_t *eide, const char *path, int *server, int *failed) __asm__("FUN_0804cc38");
unsigned fsmTimersTick(fsm_t *fsm) __asm__("FUN_0804cd78");
unsigned fsmTimerExpired(fsm_t *fsm, unsigned timer) __asm__("FUN_0804cdc2");
unsigned fsmTimerClear(fsm_t *fsm, unsigned timer) __asm__("FUN_0804cdf0");
unsigned fsmTimerSet(fsm_t *fsm, unsigned timer, int value) __asm__("FUN_0804ce2e");
unsigned fsmTimerGet(fsm_t *fsm, unsigned timer, int *value) __asm__("FUN_0804ce7a");
int fsmStateToClient(unsigned state, int transient) __asm__("FUN_0804cf20");
unsigned fsmConditionsToClient(unsigned cond) __asm__("FUN_0804cf70");
int fsmStateFromClient(unsigned state) __asm__("FUN_0804d07c");
unsigned fsmCheckSmart(int unused, smart_info_t *info, int *failed) __asm__("FUN_0804d14c");
int fsmPollSmart(unsigned flags, fsm_t *fsm, unsigned *cond) __asm__("FUN_0804d1d0");
unsigned fsmGetTemperature(fsm_t *fsm, int *temp) __asm__("FUN_0804d3c4");
unsigned fsmUpdateGradient(fsm_t *fsm, int temp, int *gradient) __asm__("FUN_0804d490");
unsigned fsmGetHeight(fsm_t *fsm, int *height, int *loaded) __asm__("FUN_0804d548");
int fsmCheckLimits(fsm_t *fsm, unsigned flags) __asm__("FUN_0804d660");
unsigned fsmPollConditions(unsigned flags, fsm_t *fsm) __asm__("FUN_0804d8d4");
void fsmReportDetach(unsigned cond, int temp, int height) __asm__("FUN_0804da44");
int fsmStorePersistency(fsm_t *fsm, hddmgr_persistency_t *data) __asm__("FUN_0804dab4");
int fsmUpdateConditions(unsigned flags, fsm_t *fsm, hddmgr_persistency_t *data) __asm__("FUN_0804db78");
void fsmSetPersistentState(hddmgr_persistency_t *data, int state) __asm__("FUN_0804dc7c");
unsigned fsmSetCheckCondition(unsigned state, fsm_t *fsm) __asm__("FUN_0804dc98");

#endif
