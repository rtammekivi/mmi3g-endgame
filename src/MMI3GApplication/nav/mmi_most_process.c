/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: memcpy=0x08049910 atomic_set_value=0x0804b36c __sdivsi3_i4=0x08048e3c */
#include "mmiMostJob.h"

typedef struct SMostUpdateEvent {
    int m_0[5];
    char m_name[20];
    int m_id;
} SMostUpdateEvent;

typedef struct SMostInstallState {
    short m_state;
    short m_error;
    int m_4[2];
    short m_part;
    short m_parts;
    int m_done;
    int m_amount;
    int m_partDone;
    int m_partAmount;
    int m_32;
} SMostInstallState;

enum { INSTALL_IDLE, INSTALL_WAITING, INSTALL_ACTIVE, INSTALL_FINISHED };
enum { STATE_FAILED = 3, STATE_INSTALLING, STATE_STARTING = 128, STATE_NO_DISC, STATE_WRONG_DISC };
enum { VERSION_CHECKED = 1, NO_PART = -1, NO_DISC = 10, LIMIT_READY = 2, MAX_WAIT = 5, NAVIGATION_STARTED = 2 };
enum { ALL_VERSIONS = 31 };

extern SMostOwner mostOwner __asm__("d_09d99144");
extern SMostContext mostContext __asm__("d_09d9634c");
extern unsigned systemState __asm__("d_09d11b3c");
extern const SMostUpdateEvent operableEvent __asm__("d_09a1f640");
extern const int mostSizes[] __asm__("d_09a1f548");
extern const int mostHandlers[] __asm__("d_09a5fa88");
extern const int mostScreens[] __asm__("d_09a5fa6c");
extern const char s_defaultConfiguration[] __asm__("s_09a1f66c");
extern const char s_started[] __asm__("s_09a1f6b0");
extern const char s_initFailed[] __asm__("s_09a1f6d8");
extern const char s_updateFinished[] __asm__("s_09a1f6f0");
extern const char s_initMatrix[] __asm__("s_09a1f700");
extern const char s_initLimits[] __asm__("s_09a1f714");
extern const char s_updateWait[] __asm__("s_09a1f724");
extern const char s_powerDown[] __asm__("s_09a1f744");
extern const char s_detected[] __asm__("s_09a1f75c");
extern const char s_ended[] __asm__("s_09a1f768");
extern const char s_sendsEvent[] __asm__("s_09a1f770");
extern const char s_noUpdate[] __asm__("s_09a1f788");
extern const char s_updateError[] __asm__("s_09a1f794");
extern const char s_update[] __asm__("s_09a1f7a4");
extern const char s_limitsNotReady[] __asm__("s_09a1f7ac");
extern const char s_navigationNotReady[] __asm__("s_09a1f7bc");
extern const char s_notAcknowledged[] __asm__("s_09a1f7d4");
extern const char s_progress[] __asm__("s_09a1f808");
extern const char s_unknownState[] __asm__("s_09a1f824");

int atomic_set_value(volatile unsigned *target, unsigned bits);
int isDefaultConfiguration(void) __asm__("FUN_08e84a14");
void saveSystemConfig(void) __asm__("FUN_08e84f40");
void waitForStart(void) __asm__("FUN_08edb4b0");
int mostInit(SMostOwner *owner) __asm__("FUN_08ef1dbc");
const char *mostVersion(void) __asm__("FUN_093927e0");
const char *mostDate(void) __asm__("FUN_093927f4");
void mostRegisterDebug(void) __asm__("FUN_093961f4");
int navQueues_initialize(void) __asm__("FUN_081fc214");
int registerXacInterface(void) __asm__("FUN_0827ce48");
int openDatabase(void) __asm__("FUN_08ec0e3c");
void initJobs(int *queue) __asm__("FUN_093902c4");
void mostInitContext(SMostContext *context) __asm__("FUN_08ef50b8");
void initScreens(SMostOwner *owner, SMostContext *context, int amount, const int *sizes, const int *handlers,
    const int *screens) __asm__("FUN_0938dd90");
void setErrorHandler(SMostOwner *owner, int (*handler)(SMostOwner *owner, SMostEvent *event, int error))
    __asm__("FUN_0938cfa4");
int mostHandleError(SMostOwner *owner, SMostEvent *event, int error) __asm__("FUN_09392b80");
void mostSendStart(SMostOwner *owner) __asm__("FUN_08ef5f90");
int mostInitMatrix(void) __asm__("FUN_08ef1e30");
void mostInitLimits(void) __asm__("FUN_08ef9f30");
int isPowerDownRequested(void) __asm__("FUN_08ec965c");
int mostReadOrder(SMostOwner *owner, const SMostOrder *order, SMostUpdateEvent *event) __asm__("FUN_0939df7c");
int mostReadOrderEvent(SMostOwner *owner, SMostOrder *request, SMostUpdateEvent *event) __asm__("FUN_0939e16c");
int handleEvent(SMostOwner *owner, SMostUpdateEvent *event) __asm__("FUN_0938d6f0");
void mostRemoveRequest(SMostOwner *owner, const SMostUpdateEvent *event) __asm__("FUN_09392b20");
int mostCheckDisk(SMostOwner *owner, SMostEvent *event, int isAnswer) __asm__("FUN_09392850");
int updateCdStatus(void) __asm__("FUN_08e8bf60");
int getInsertedCdInfo(int *isAsynchronous, int *part, int *navCd) __asm__("FUN_08ebcb6c");
int getLimitState(void) __asm__("FUN_08ef9f84");
int getInstallState(SMostInstallState *state) __asm__("FUN_08eb2664");
int mostSendDiskInfo(SMostOwner *owner, SMostEvent *event, int isAnswer) __asm__("FUN_09394b08");
int sleepTicks(unsigned short ticks) __asm__("FUN_08e880d8");
int startServices(void) __asm__("FUN_08ecac34");
void mostSendCharSet(SMostOwner *owner) __asm__("FUN_08ef26e4");
int handleJobs(int *queue) __asm__("FUN_093904a4");
int handleFileJobs(void) __asm__("FUN_09390f74");
int limitWait(SMostOwner *owner, int ticks) __asm__("FUN_0938dd34");
int updateLimits(void) __asm__("FUN_08ef9f4c");

void mostProcess(void) __asm__("FUN_09392c30");

static inline int fitsPrevious(unsigned flags)
{
    return (flags >> 1) & 1;
}

static inline int fitsNext(unsigned flags)
{
    return (flags >> 2) & 1;
}

static inline int isFollowing(unsigned flags)
{
    return (flags & VERSION_CHECKED) && fitsPrevious(flags);
}

static inline int isLeading(unsigned flags)
{
    return (flags & VERSION_CHECKED) && fitsNext(flags);
}

static inline int updatePowerDown(int *isPowerDown)
{
    int isRequested = isPowerDownRequested();
    if (isRequested) {
        if (!*isPowerDown) {
            navTrace(&mostNotice, s_powerDown, s_detected);
            *isPowerDown = 1;
        }
    } else if (*isPowerDown) {
        navTrace(&mostNotice, s_powerDown, s_ended);
        *isPowerDown = 0;
    }
    return *isPowerDown;
}

static inline void sendState(int isInstalling, int progress)
{
    if (isInstalling)
        mostSetState(&mostOwner, 0, STATE_INSTALLING, progress);
    else
        mostSetState(&mostOwner, 0, STATE_STARTING, 0);
}

void mostProcess(void)
{
    short wait = MAX_WAIT;
    SMostUpdateEvent event = operableEvent;
    int isPowerDown;
    int part;
    int disc;
    int lastPart;
    int lastProgress;
    int isInstalling;
    unsigned ticks;
    int lastStatus;
    int progress;
    if (isDefaultConfiguration()) {
        navTrace(&mostInfo, s_defaultConfiguration);
        saveSystemConfig();
    }
    waitForStart();
    mostInit(&mostOwner);
    navTrace(&mostInfo, s_started, mostVersion(), mostDate());
    mostRegisterDebug();
    if (navQueues_initialize() != 1) {
        navTrace(&mostError, s_initFailed);
        return;
    }
    registerXacInterface();
    openDatabase();
    atomic_set_value(&systemState, NAVIGATION_STARTED);
    initJobs(jobQueue);
    mostInitContext(&mostContext);
    initScreens(&mostOwner, &mostContext, 1, mostSizes, mostHandlers, mostScreens);
    setErrorHandler(&mostOwner, mostHandleError);
    mostSendStart(&mostOwner);
    navTrace(&mostInfo, s_initMatrix);
    mostInitMatrix();
    navTrace(&mostInfo, s_initLimits);
    mostInitLimits();
    mostSetState(&mostOwner, 0, STATE_STARTING, 0);
    navTrace(&mostInfo, s_updateWait);
    part = NO_PART;
    lastPart = NO_PART;
    lastProgress = -1;
    progress = 0;
    isInstalling = 0;
    isPowerDown = 0;
    lastStatus = 0;
    ticks = 0;
    for (;;) {
        SMostUpdateEvent order;
        if (!updatePowerDown(&isPowerDown)) {
            if (!mostReadOrder(&mostOwner, 0, &order)) {
                if (handleEvent(&mostOwner, &order))
                    navTrace(&mostInfo, s_sendsEvent);
                mostRemoveRequest(&mostOwner, &order);
            }
            if (!(ticks & 3))
                mostCheckDisk(&mostOwner, 0, 0);
            int status = updateCdStatus();
            if (status) {
                if (!lastStatus) {
                    mostSetState(&mostOwner, 0, STATE_NO_DISC, 0);
                    lastStatus = status;
                }
            } else {
                if (lastStatus) {
                    if (part >= 0)
                        mostSetState(&mostOwner, 0, STATE_WRONG_DISC, part);
                    else
                        sendState(isInstalling, progress);
                }
                lastStatus = 0;
                if (!getInsertedCdInfo(0, &part, &disc))
                    part = NO_PART;
                if (disc == NO_DISC)
                    part = NO_PART;
                int limits = getLimitState();
                if (part < 0 && limits == STATE_WRONG_DISC)
                    part = 0;
                if (part >= 0) {
                    if (lastPart != part) {
                        mostSetState(&mostOwner, 0, STATE_WRONG_DISC, part);
                        lastPart = part;
                    }
                } else {
                    SMostInstallState state;
                    if (lastPart >= 0)
                        sendState(isInstalling, progress);
                    lastPart = NO_PART;
                    getInstallState(&state);
                    if (state.m_state == INSTALL_IDLE) {
                        navTrace(&mostInfo, s_noUpdate);
                    } else if (state.m_error) {
                        navTrace(&mostWarning, s_updateError);
                        mostSetState(&mostOwner, 0, STATE_FAILED, 0);
                        mostSendDiskInfo(&mostOwner, 0, 0);
                        sleepTicks(480);
                    } else if (state.m_state == INSTALL_WAITING) {
                        navTrace(&mostInfo, s_update);
                    } else if (state.m_state == INSTALL_FINISHED) {
                        SMostOwner *owner = &mostOwner;
                        unsigned navigation = 0;
                        unsigned map = 0;
                        if (owner->m_context->m_9380 == 1) {
                            navTrace(&mostInfo, s_limitsNotReady);
                        } else if (limits != LIMIT_READY) {
                            navTrace(&mostInfo, s_navigationNotReady);
                        } else {
                            if (isInstalling)
                                mostSetState(owner, 0, STATE_INSTALLING, 100);
                            if (owner->m_context->m_versions.m_map.m_flags & VERSION_CHECKED)
                                map = owner->m_context->m_versions.m_map.m_flags;
                            if (isFollowing(owner->m_context->m_versions.m_navigation.m_flags))
                                map |= 5;
                            if (isFollowing(owner->m_context->m_versions.m_unit.m_flags))
                                map |= 9;
                            if (isFollowing(owner->m_context->m_versions.m_modem.m_flags))
                                map |= 17;
                            if (owner->m_context->m_versions.m_navigation.m_flags & VERSION_CHECKED)
                                navigation = owner->m_context->m_versions.m_navigation.m_flags;
                            if (isLeading(owner->m_context->m_versions.m_map.m_flags))
                                navigation |= 3;
                            if (isLeading(owner->m_context->m_versions.m_unit.m_flags))
                                navigation |= 9;
                            if (isLeading(owner->m_context->m_versions.m_modem.m_flags))
                                navigation |= 17;
                            if ((map & navigation & ALL_VERSIONS) == ALL_VERSIONS)
                                navTrace(&mostInfo, s_updateFinished);
                            else
                                navTrace(&mostInfo, s_notAcknowledged);
                            break;
                        }
                    } else if (state.m_state == INSTALL_ACTIVE) {
                        if (state.m_amount > 0)
                            progress = state.m_done * 100 / state.m_amount;
                        if (state.m_partAmount)
                            progress |= (state.m_partDone * 100 / state.m_partAmount & 255) << 8;
                        progress |= (state.m_part & 255) << 16;
                        progress |= state.m_parts << 24;
                        if (progress != lastProgress) {
                            isInstalling = 1;
                            mostSetState(&mostOwner, 0, STATE_INSTALLING, progress);
                        }
                        lastProgress = progress;
                        navTrace(&mostInfo, s_progress, progress & 255);
                    } else {
                        navTrace(&mostError, s_unknownState, state.m_state);
                    }
                }
            }
        }
        sleepTicks(20);
        ticks++;
    }
    startServices();
    mostSendCharSet(&mostOwner);
    handleEvent(&mostOwner, &event);
    for (;;) {
        if (mostOwner.m_context->m_state != STATE_STARTING && !mostReadOrderEvent(&mostOwner, 0, &event)) {
            if (handleEvent(&mostOwner, &event))
                wait = 0;
            mostRemoveRequest(&mostOwner, &event);
        }
        handleJobs(jobQueue);
        handleFileJobs();
        short limit = limitWait(&mostOwner, wait);
        if (limit < wait)
            wait = limit;
        if (!updateLimits())
            wait = 0;
        else if (wait > 0)
            sleepTicks(wait);
        if (wait < MAX_WAIT)
            wait++;
    }
}
