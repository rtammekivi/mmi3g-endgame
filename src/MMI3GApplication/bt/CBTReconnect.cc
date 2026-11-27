/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN21CReconnectListHandlerC1Ev=0x0880f8b4 _ZN17CReconnectElementC1Ev=0x08809d7c _ZTV12CBTReconnect=0x0964bb70 _ZN12CBTReconnectC1EP18CBluetoothPresCtrl=0x0880a254 */
#include "CHBTrace.h"
#include "CBluetoothPresCtrl.h"

enum { RECONNECT_INIT = 0, RECONNECT_RUN = 1, RECONNECT_SUSPEND = 2, RECONNECT_STOP = 3, RECONNECT_STATES = 5 };
enum {
    ST_UNSPECIFIED = 1,
    ST_TELEPHONY_HFP = 2,
    ST_TELEPHONY_SIMAP = 4,
    ST_TELEPHONY_HANDSET = 0x10,
    ST_SPP = 0x20000,
    ST_ALL = 0x1fffff
};
enum { CONNECT_MODE_RECONNECT = 2 };
enum { SC_ERROR_RFCOMM = 3 };

class CHBTraceCommand;

extern const CHBTraceInfo traceHandleBtConnectionLost __asm__("d_09cfbe70");
extern const CHBTraceInfo traceStartNextValidReconnectTask __asm__("d_09cfbe64");
extern const CHBTraceInfo traceUpdateReconnectLists __asm__("d_09cfbe58");
extern const CHBTraceInfo traceStopReconnect __asm__("d_09cfbe4c");
extern const CHBTraceInfo traceReconnectListsRemove __asm__("d_09cfbe40");
extern const CHBTraceInfo traceReconnectListsRestore __asm__("d_09cfbe34");
extern const CHBTraceInfo traceRestartReconnect __asm__("d_09cfbe28");
extern const CHBTraceInfo traceRestartReconnectTimer __asm__("d_09cfbe1c");
extern const CHBTraceInfo tracePostponeReconnect __asm__("d_09cfbe10");
extern const CHBTraceInfo traceStartReconnectTimer __asm__("d_09cfbe04");
extern const CHBTraceInfo traceProcessEventTimer __asm__("d_09cfbdf8");
extern const CHBTraceInfo traceStopReconnectTimer __asm__("d_09cfbdec");
extern const CHBTraceInfo traceAbortPasskeyRequired __asm__("d_09cfbde0");
extern const CHBTraceInfo traceLogAll __asm__("d_09cfbdd4");
extern CHBTraceCommand cmdLogReconnect __asm__("d_09cfbdb8");
extern CBTReconnect *s_reconnect __asm__("d_09a3ba40");

extern const char *const reconnectStateNames[] __asm__("d_0964cbcc");
extern const CEnumName serviceTypeNames[] __asm__("d_0964cbe4");
extern const char strUndefinedState[] __asm__("s_0964bbc8");
extern const char strEmpty[] __asm__("d_0964c780");
extern const char msgStopState[] __asm__("s_0964be2c");
extern const char msgRemove[] __asm__("s_0964be60");
extern const char msgStartEmpty[] __asm__("s_0964be94");
extern const char msgStartFirstFinished[] __asm__("s_0964beec");
extern const char msgStartSimInvalid[] __asm__("s_0964bf3c");
extern const char msgStartTimer1000[] __asm__("s_0964bf94");
extern const char msgStartTimer10000[] __asm__("s_0964bfd4");
extern const char msgRestore[] __asm__("s_0964c014");
extern const char msgRestoreEmpty[] __asm__("s_0964c048");
extern const char msgRestoreState[] __asm__("s_0964c0a4");
extern const char msgPostponeStop[] __asm__("s_0964c198");
extern const char msgPostponeTask[] __asm__("s_0964c1d0");
extern const char msgLost[] __asm__("s_0964c208");
extern const char msgLostIgnored[] __asm__("s_0964c244");
extern const char msgLostEmpty[] __asm__("s_0964c27c");
extern const char msgLostFirstFinished[] __asm__("s_0964c2d8");
extern const char msgLostState[] __asm__("s_0964c328");
extern const char msgNext[] __asm__("s_0964c364");
extern const char msgNextConnected[] __asm__("s_0964c398");
extern const char msgNextSContactOff[] __asm__("s_0964c3fc");
extern const char msgNextStarted[] __asm__("s_0964c460");
extern const char msgNextNotAllowed[] __asm__("s_0964c4a8");
extern const char msgNextNone[] __asm__("s_0964c4fc");
extern const char msgRestartChecking[] __asm__("s_0964c554");
extern const char msgRestartFirstFinished[] __asm__("s_0964c598");
extern const char msgTimerExpired[] __asm__("s_0964c5e4");
extern const char msgAbortPasskey[] __asm__("s_0964c618");
extern const char msgLogState[] __asm__("s_0964c684");
extern const char strRunning[] __asm__("s_0964c6b4");
extern const char strIdle[] __asm__("s_0964c6bc");
extern const char msgLogTimer[] __asm__("s_0964c6c4");
extern const char msgLogTaskID[] __asm__("s_0964c6f0");
extern const char msgLogAddress[] __asm__("s_0964c720");
extern const char msgLogService[] __asm__("s_0964c750");

static inline const char *reconnectStateName(unsigned state)
{
    return state < RECONNECT_STATES ? reconnectStateNames[state] : strUndefinedState;
}

void CBTReconnect::stopReconnectTimer(int notify)
{
    CHBTrace trace(&traceStopReconnectTimer);
    mReconnectTimer.stop();
    if (notify)
        m_presCtrl->handleReconnectIndicator(0, 0);
}

void CBTReconnect::stopReconnect(int keep)
{
    CHBTrace trace(&traceStopReconnect);
    stopReconnectTimer(keep ^ 1);
    mReconnectState = RECONNECT_STOP;
    trace.info(msgStopState, reconnectStateName(mReconnectState));
    mLists.deleteAllReconnectTasks();
}

void CBTReconnect::reconnectListsRemove(int mask)
{
    CHBTrace trace(&traceReconnectListsRemove);
    trace.info(msgRemove, mask);
    mLists.reconnectListsRemove(mask);
}

void CBTReconnect::startReconnectTimer(int reason)
{
    CHBTrace trace(&traceStartReconnectTimer);
    unsigned services = indicator();
    m_presCtrl->handleReconnectIndicator(services, reason);
    if ((services & ST_ALL) == 0) {
        trace.info(msgStartEmpty);
        int first = mLists.isFirstReconnectAttempt();
        stopReconnect(0);
        if (first) {
            trace.info(msgStartFirstFinished);
            m_presCtrl->onFirstReconnectAttemptFinished();
        }
    } else if (mLists.isFirstReconnectAttempt() && !m_presCtrl->isSimStateValid()) {
        trace.error(msgStartSimInvalid);
        mReconnectState = RECONNECT_SUSPEND;
    } else {
        mReconnectState = RECONNECT_RUN;
        if (mLists.isFirstReconnectStage()) {
            trace.info(msgStartTimer1000);
            mReconnectTimer.start(1000, 1);
        } else {
            trace.info(msgStartTimer10000);
            mReconnectTimer.start(10000, 1);
        }
    }
}

int CBTReconnect::reconnectListsRestore(int mask)
{
    CHBTrace trace(&traceReconnectListsRestore);
    trace.info(msgRestore, mask);
    mLists.reconnectListsRestore(mask);
    unsigned services = indicator();
    m_presCtrl->handleReconnectIndicator(services, 0);
    if (mReconnectState != RECONNECT_RUN) {
        if ((services & ST_ALL) == 0) {
            trace.info(msgRestoreEmpty);
            m_presCtrl->onFirstReconnectAttemptFinished();
        } else {
            trace.info(msgRestoreState, reconnectStateName(mReconnectState));
            startReconnectTimer(0);
        }
    }
    return services;
}

unsigned CBTReconnect::postponeReconnect()
{
    unsigned taskID = 0;
    CHBTrace trace(&tracePostponeReconnect);
    if (mReconnectState == RECONNECT_RUN) {
        if (mReconnectTimer.isActive()) {
            trace.info(msgPostponeStop);
            mReconnectTimer.stop();
            startReconnectTimer(0);
        } else if (mReconnectionTaskID) {
            trace.info(msgPostponeTask, mReconnectionTaskID);
            taskID = mReconnectionTaskID;
            startReconnectTimer(0);
        }
    }
    return taskID;
}

void CBTReconnect::onSimStateValidChanged()
{
    CHBTrace trace(&traceRestartReconnectTimer);
    if (mReconnectState == RECONNECT_SUSPEND)
        startReconnectTimer(0);
}

void CBTReconnect::handleBtConnectionLost(const CHBString &address, const int &service)
{
    CHBTrace trace(&traceHandleBtConnectionLost);
    trace.info(msgLost, address.c_str(), enumName(serviceTypeNames, service));
    if (service == ST_UNSPECIFIED || address.isEmpty()) {
        trace.error(msgLostIgnored);
        return;
    }
    mLists.addReconnectTask(address, service);
    unsigned services = indicator();
    m_presCtrl->handleReconnectIndicator(services, 0);
    if (mReconnectState != RECONNECT_RUN) {
        if ((services & ST_ALL) == 0) {
            trace.info(msgLostEmpty);
            trace.info(msgLostFirstFinished);
            m_presCtrl->onFirstReconnectAttemptFinished();
        } else {
            mReconnectState = RECONNECT_RUN;
            trace.info(msgLostState, reconnectStateName(mReconnectState));
            startReconnectTimer(0);
        }
    }
}

int CBTReconnect::startNextValidReconnectTask()
{
    CHBTrace trace(&traceStartNextValidReconnectTask);
    CReconnectElement element;
    int found;
    do {
        found = mLists.getNextValidElement(element);
        if (!found)
            break;
        trace.info(msgNext, enumName(serviceTypeNames, element.service), element.address.c_str());
        bool handset = element.service == ST_SPP || element.service == ST_TELEPHONY_HANDSET;
        if (m_presCtrl->isServiceConnected(element.address, element.service) && (mbSContactOn || handset)) {
            trace.info(msgNextConnected);
            mLists.removeFromReconnectLists(element.address, element.service);
        } else if (!mbSContactOn && !handset) {
            trace.error(msgNextSContactOff, element.address.c_str(), enumName(serviceTypeNames, element.service));
            startReconnectTimer(0);
            break;
        } else {
            m_address = element.address;
            m_service = element.service;
            mReconnectionTaskID = m_presCtrl->buildBTConnection(element.address, element.service, CONNECT_MODE_RECONNECT);
            if (mReconnectionTaskID) {
                trace.info(msgNextStarted, mReconnectionTaskID);
                break;
            }
            trace.info(msgNextNotAllowed);
            mLists.deleteElement(element.address, element.service);
        }
    } while (found);
    if (!found) {
        trace.info(msgNextNone);
        stopReconnect(0);
    }
    return found;
}

void CBTReconnect::restartReconnect()
{
    CHBTrace trace(&traceRestartReconnect);
    int first = mLists.isFirstReconnectAttempt();
    trace.info(msgRestartChecking);
    startNextValidReconnectTask();
    if (first && (!mLists.isFirstReconnectAttempt() || mReconnectState == RECONNECT_STOP)) {
        trace.info(msgRestartFirstFinished);
        m_presCtrl->onFirstReconnectAttemptFinished();
    }
}

void CBTReconnect::processTimerEvent(const CSGEvent &event)
{
    CHBTrace trace(&traceProcessEventTimer);
    if (*event.timer == mReconnectTimer) {
        trace.info(msgTimerExpired);
        mReconnectTimer.stop();
        restartReconnect();
    }
}

int CBTReconnect::isReconnectTask(unsigned task)
{
    CHBTrace trace(&traceAbortPasskeyRequired);
    if (task && task == mReconnectionTaskID) {
        trace.info(msgAbortPasskey);
        mLists.deleteElement(m_address, m_service);
        return 1;
    }
    return 0;
}

void CBTReconnect::logAll()
{
    CHBTrace trace(&traceLogAll);
    trace.info(msgLogState, reconnectStateName(mReconnectState));
    trace.info(msgLogTimer, mReconnectTimer.isActive() ? strRunning : strIdle);
    trace.info(msgLogTaskID, mReconnectionTaskID);
    trace.info(msgLogAddress, m_address.c_str());
    trace.info(msgLogService, enumName(serviceTypeNames, m_service));
    mLists.logAll();
}

CBTReconnect::CBTReconnect(CBluetoothPresCtrl *presCtrl)
    : mReconnectState(RECONNECT_INIT), mReconnectionTaskID(0), m_address(strEmpty), m_service(ST_UNSPECIFIED),
      mReconnectTimer(this), m_presCtrl(presCtrl)
{
    s_reconnect = this;
}

typedef int (*CommandHandler)();

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void commandInit(CHBTraceCommand *cmd, CommandHandler handler, const char *name, const char *help) __asm__("FUN_0807c028");
void commandFini(CHBTraceCommand *cmd) __asm__("FUN_0807c174");
int cmdLogReconnectHandler() __asm__("FUN_0880a18c");

extern const char nameHandleBtConnectionLost[] __asm__("s_0964c798");
extern const char nameStartNextValidReconnectTask[] __asm__("s_0964c7e0");
extern const char nameUpdateReconnectLists[] __asm__("s_0964c82c");
extern const char nameStopReconnect[] __asm__("s_0964c874");
extern const char nameReconnectListsRemove[] __asm__("s_0964c8b4");
extern const char nameReconnectListsRestore[] __asm__("s_0964c8fc");
extern const char nameRestartReconnect[] __asm__("s_0964c944");
extern const char nameRestartReconnectTimer[] __asm__("s_0964c988");
extern const char namePostponeReconnect[] __asm__("s_0964c9d0");
extern const char nameStartReconnectTimer[] __asm__("s_0964ca14");
extern const char nameProcessEventTimer[] __asm__("s_0964ca58");
extern const char nameStopReconnectTimer[] __asm__("s_0964ca9c");
extern const char nameAbortPasskeyRequired[] __asm__("s_0964cae0");
extern const char nameLogAll[] __asm__("s_0964cb28");
extern const char cmdNameLogReconnect[] __asm__("s_0964cb60");
extern const char cmdHelpLogReconnect[] __asm__("s_0964cb90");
void staticInit(int initialize, int priority) __asm__("FUN_0880a338");

void staticInit(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceHandleBtConnectionLost, nameHandleBtConnectionLost);
    if (int c = g)
        traceInfoInit(&traceStartNextValidReconnectTask, nameStartNextValidReconnectTask);
    if (int c = g)
        traceInfoInit(&traceUpdateReconnectLists, nameUpdateReconnectLists);
    if (int c = g)
        traceInfoInit(&traceStopReconnect, nameStopReconnect);
    if (int c = g)
        traceInfoInit(&traceReconnectListsRemove, nameReconnectListsRemove);
    if (int c = g)
        traceInfoInit(&traceReconnectListsRestore, nameReconnectListsRestore);
    if (int c = g)
        traceInfoInit(&traceRestartReconnect, nameRestartReconnect);
    if (int c = g)
        traceInfoInit(&traceRestartReconnectTimer, nameRestartReconnectTimer);
    if (int c = g)
        traceInfoInit(&tracePostponeReconnect, namePostponeReconnect);
    if (int c = g)
        traceInfoInit(&traceStartReconnectTimer, nameStartReconnectTimer);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceProcessEventTimer, nameProcessEventTimer);
    if (int c = g)
        traceInfoInit(&traceStopReconnectTimer, nameStopReconnectTimer);
    if (int c = g)
        traceInfoInit(&traceAbortPasskeyRequired, nameAbortPasskeyRequired);
    if (int c = g)
        traceInfoInit(&traceLogAll, nameLogAll);
    if (int c = g)
        commandInit(&cmdLogReconnect, (CommandHandler)cmdLogReconnectHandler, cmdNameLogReconnect, cmdHelpLogReconnect);
    g = priority == k && initialize == 0;
    if (int c = g)
        commandFini(&cmdLogReconnect);
    if (int c = g)
        traceInfoFini(&traceLogAll);
    if (int c = g)
        traceInfoFini(&traceAbortPasskeyRequired);
    if (int c = g)
        traceInfoFini(&traceStopReconnectTimer);
    if (int c = g)
        traceInfoFini(&traceProcessEventTimer);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceStartReconnectTimer);
    if (int c = g)
        traceInfoFini(&tracePostponeReconnect);
    if (int c = g)
        traceInfoFini(&traceRestartReconnectTimer);
    if (int c = g)
        traceInfoFini(&traceRestartReconnect);
    if (int c = g)
        traceInfoFini(&traceReconnectListsRestore);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceReconnectListsRemove);
    if (int c = g)
        traceInfoFini(&traceStopReconnect);
    if (int c = g)
        traceInfoFini(&traceUpdateReconnectLists);
    if (int c = g)
        traceInfoFini(&traceStartNextValidReconnectTask);
    if (int c = g)
        traceInfoFini(&traceHandleBtConnectionLost);
}

extern const CEnumName serviceErrorNames[] __asm__("d_0964ccac");
extern const char msgUpdate[] __asm__("s_0964c0e0");
extern const char msgUpdateRfcomm[] __asm__("s_0964c12c");

void CBTReconnect::updateReconnectLists(const CHBString &address, const int &service, unsigned taskID, int success,
                                        const int result)
{
    int error = result;
    CHBTrace trace(&traceUpdateReconnectLists);
    trace.info(msgUpdate, enumName(serviceTypeNames, service), address.c_str(), success, enumName(serviceErrorNames, error), taskID);
    int reason = 0;
    if (success) {
        reason = service == ST_TELEPHONY_HFP || service == ST_TELEPHONY_SIMAP;
        mLists.removeFromReconnectLists(address, service);
    }
    if (taskID && taskID == mReconnectionTaskID) {
        if (error == SC_ERROR_RFCOMM) {
            trace.error(msgUpdateRfcomm, address.c_str());
            mLists.deleteElement(address, ST_ALL);
        }
        mReconnectionTaskID = 0;
        startReconnectTimer(reason);
    }
}
