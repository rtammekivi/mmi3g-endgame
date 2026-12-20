/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN19CSPHPersistenceDataC1ERKS_=0x084442e8 _ZN19CSPHPersistenceDataD1Ev=0x0835cd58 _ZN11CThreadListD1Ev=0x08082274 */
#include "COnOffPresCtrl.h"

void COnOffPresCtrl::requestRebootSystem()
{
    CHBTrace t(&tiRebootSystem);
    t.info(sRebootSystem);
    fsm.trigger(9);
}

void COnOffPresCtrl::requestShutdown()
{
    CHBTrace t(&tiPowerState);
    fsm.shutdown();
}

void COnOffPresCtrl::responseStartNetwork(bool success)
{
    CHBTrace t(&tiStartNetwork);
    if (!success)
        t.error(sStartNetworkFailed);
    else
        t.info(sStartNetworkOk);
}

void COnOffPresCtrl::processNaviEvent(const SOnOffEvent *e)
{
    CHBTrace t(&tiNaviShutdown);
    if (e->type == 0x202 && e->id - 0xc0000000 <= 1)
        fsm.naviShutdownDone();
}

void COnOffPresCtrl::requestStoreProfilePersistency()
{
    CHBTrace t(&tiStoreProfile);
    t.info(sStoreProfile);
    CPersistence *p = &static_cast<CPersistence &>(*this);
    p->storeProfile(CHBString(sOnOffPresCtrl));
}

void COnOffPresCtrl::requestProfileData(const unsigned char &setId, const SVersion &version, const SDataList &data)
{
    CHBTrace t(&tiProfileData);
    if (t.isEnabled(64))
        t.debug(sProfileData, setId, version.major, version.minor, data.size());
}

void COnOffPresCtrl::requestGeneralData(const unsigned char &setId, const SVersion &version, const SDataList &data)
{
    CHBTrace t(&tiGeneralData);
    if (t.isEnabled(64))
        t.debug(sGeneralData, setId, version.major, version.minor, data.size());
}

void COnOffPresCtrl::responseWrite(int result, int id)
{
    CHBTrace t(&tiCountryWritten);
    if (broker->pending() == 0)
        if (result == (int)0x80000002)
            if (id == 0x2032d)
                t.info(sCountryWritten);
}

void COnOffPresCtrl::childProcessDied(int)
{
    CHBTrace t(&tiChildDied);
    hbFprintf(&hbStderr, sChildDiedLine, hbGetPid());
    t.error(sChildDied, hbGetPid());
    stopWorker(worker);
    hbExit(-1);
}

void COnOffPresCtrl::checkNetworkReady()
{
    CHBTrace t(&tiNetworkReady);
    if (networkUp && networkReady) {
        dumpUptime();
        CListener *l = &static_cast<CListener &>(*this);
        l->notify(&currentUptime);
        networkPending = 0;
    } else
        networkPending = 1;
}

void COnOffPresCtrl::processShutdownCallback(const SOnOffEvent *e)
{
    CHBTrace t(&tiShutdownCallback);
    if (e->id == 0x80000000) {
        if (e->type != 0x200)
            t.warning(sShutdownCallbackNok);
        t.info(sFinalShutdown);
        CStarterHandler::getInstance()->startPackage(23);
    }
}

void COnOffPresCtrl::requestSetProductionMode(const int &mode)
{
    CHBTrace t(&tiProductionMode);
    t.info(sProductionMode, mode);
    if (mode)
        fsm.productionModeOn();
    else
        fsm.productionModeOff();
    CListener *l = &static_cast<CListener &>(*this);
    l->setProductionMode(mode);
}

void COnOffPresCtrl::startNetwork()
{
    CHBTrace t(&tiStartNetworkRequest);
    COnOffProxy::request(1, 1);
}

void COnOffPresCtrl::processTimerEvent(const CSGEvent &ev)
{
    CHBTrace t(&tiTimerEvent);
    if (*ev.timer == breakdownTimer) {
        t.info(sBEMBreakdownTimer);
        breakdownTimer.stop();
        sendBreakdownState(7, 0, 0);
        fsm.trigger(29);
        breakdown = 0;
        fsm.setBreakdown(0);
    }
    if (*ev.timer == startupTimer) {
        t.info(sStartupTimer);
        startupTimer.stop();
        startupTimerExpired();
    }
}

void COnOffPresCtrl::responseRead(int result, int id)
{
    CHBTrace t(&tiCountryRead);
    if (broker->pending() == 0)
        if (result == (int)0x80000003)
            if (id == 0x1000) {
                CSPHPersistenceData data(broker->data);
                systemInfo.received(id, data);
            }
}

void COnOffPresCtrl::processPersistenceEvent(const SOnOffEvent *e)
{
    CHBTrace t(&tiPersistenceEvent);
    if (e->type == 0x200) {
        switch (e->id) {
        case 0x80000003:
            persistenceStored();
            break;
        case 0x80000005:
            persistenceRestored();
            break;
        default:
            t.warning(sUnexpectedEvent, e->getId());
        }
    } else
        t.warning(sPersistenceNok);
}

void COnOffPresCtrl::processPersistencyAdminEvent(const SOnOffEvent *e)
{
    CHBTrace t(&tiPersistencyAdmin);
    if (e->id == 0x80000008) {
        SPersistencyAdmin *a = persistencyAdmin;
        int state = a->state;
        int operable = a->operable;
        if (state == 2) {
            if (operable)
                t.info(sFullyOperableTrue);
            else
                t.warning(sFullyOperableFalse);
        } else
            t.warning(sFullyOperableWrong, state);
    }
}

void COnOffPresCtrl::processNaviSubSystemEvent(const SOnOffEvent *e)
{
    CHBTrace t(&tiNaviEvent);
    if (e->id == 0xc0000000) {
        int status = naviStatus->shutdownStatus();
        if (status == 3) {
            t.info(sNavShutdownOk);
            handlePersistenceDone(1);
        } else if (status == 2) {
            t.warning(sNavShutdownTimeout);
            handlePersistenceDone(1);
        }
    }
    CNaviSubSystem::processEvent(e);
}

void COnOffPresCtrl::handlePersistenceDone(int count)
{
    CHBTrace t(&tiPersistenceDone);
    pendingPersistence -= count;
    if (pendingPersistence == 0) {
        t.info(sStorePersistency);
        CPersistence *p = &static_cast<CPersistence &>(*this);
        p->storeProfile(CHBString(sOnOffPresCtrl));
        p->storeGeneral(CHBString(sOnOffPresCtrl));
    } else
        t.info(sPersistenceCount, pendingPersistence);
}

inline void registerHMIAttribute(COnOffPresCtrl *self, unsigned id)
{
    CAttributeListener *l = self;
    registerAttribute(self->notifier, id, l);
}

void requestSetHMIReady(COnOffPresCtrl *self) __asm__("FUN_088d9af4");
void requestSetHMIReady(COnOffPresCtrl *self)
{
    CHBTrace t(&tiHMIReady);
    t.info(sHMIReady);
    registerHMIAttribute(self, 0xc000000d);
    registerHMIAttribute(self, 0x80000000);
    registerHMIAttribute(self, 0xc000000e);
    registerHMIAttribute(self, 0x80000002);
}

int COnOffPresCtrl::killThread(const char *name)
{
    CHBTrace t(&tiKill);
    unsigned count;
    const char **names = hbThreadNames(&count);
    int len = hbStrlen(name);
    for (unsigned i = 0; i < count; i++) {
        if (hbMemcmp(*names++, name, len) == 0) {
            t.info(sKill, name);
            return hbKillThread(i);
        }
    }
    return 0;
}

void COnOffPresCtrl::requestSetPowerState(const int &state)
{
    CHBTrace t(&tiPowerState);
    switch (state) {
    case 0:
        fsm.shutdown();
        break;
    case 1:
        fsm.powerOn();
        break;
    case 2:
        fsm.productionModeOn();
        break;
    case 3:
        fsm.productionModeOff();
        break;
    }
}

void COnOffPresCtrl::storeUptime()
{
    CHBTrace t(&tiStoreUptime);
    broker->requestWriteData(0, 0x2044a, currentUptime.toData());
    broker->requestWriteInt(3, 0x130000, networkMode);
}

void COnOffPresCtrl::traceVersion(int release)
{
    CHBTrace t(&tiVersion);
    if (!release)
        t.info(sTrainName, systemInfo.trainName().c_str());
    else
        t.info(sReleaseVersion, systemInfo.releaseName().c_str(), systemInfo.majorVersion(), systemInfo.minorVersion(),
               systemInfo.buildNumber());
}

int COnOffPresCtrl::getPackageState(int package)
{
    CHBTrace t(&tiPackageState);
    int state = 0;
    switch (package) {
    case 23:
        t.info(sParkHdd, parkHddState);
        state = parkHddState;
        break;
    case 20:
        t.info(sMemIfs, memIfsState);
        state = memIfsState;
        break;
    case 25:
        t.info(sStopEject, stopEjectState);
        state = stopEjectState;
        break;
    case 24:
        t.info(sStartEject, startEjectState);
        state = startEjectState;
        break;
    }
    return state;
}

void COnOffPresCtrl::processBtShutdown(const SOnOffEvent *e)
{
    CHBTrace t(&tiBtShutdown);
    if (e->id == 0x80000007 && btShutdownDone == 0) {
        btShutdownDone = 1;
        if (e->type != 0x200)
            t.warning(sBtShutdownNok);
        else if (btShutdown->failed == 0)
            t.info(sBtShutdownOk);
        else
            t.info(sBtShutdownFailed);
        t.info(sFinalShutdownBt);
        CStarterHandler::getInstance()->startPackage(23);
    }
}

void writeDbDeleteFlag(COnOffPresCtrl *self) __asm__("FUN_088d9824");
void writeDbDeleteFlag(COnOffPresCtrl *self)
{
    CHBTrace t(&tiDbDeleteFlag);
    if (self->player || (self->player = findPresCtrl(sMMEPlayerPresCtrl)) != 0) {
        t.warning(sWritingDbDeleteFlag);
        int fd = hbOpen(sDbDeleteFlagPath, 0x101);
        if (fd != -1)
            hbClose(fd);
        else
            t.error(sDbDeleteFlagFailed);
        CPlayerListener *l = self;
        addPlayerListener(self->player, l);
    } else
        self->handlePersistenceDone(1);
}

void requestFinalSystemShutdown(COnOffPresCtrl *self) __asm__("FUN_088d9ef4");
void requestFinalSystemShutdown(COnOffPresCtrl *self)
{
    CHBTrace t(&tiFinalShutdown);
    hbTouch(sProperShutdownPath);
    if (self->btPresent) {
        self->btShutdownDone = 0;
        CBtListener *l = self;
        self->btShutdown->registerAttribute(0x80000007, l);
        t.info(sStartingBtShutdown);
        CBtListener *l2 = self;
        self->btShutdown->requestShutdown(l2);
    } else {
        t.info(sNoBtComponent);
        CStarterHandler::getInstance()->startPackage(23);
    }
}

void COnOffPresCtrl::watchdogWarning(int tid)
{
    CHBTrace t(&tiWatchdogWarning);
    int i = 0;
    const char *processName = 0;
    int osThread = 0;
    const char *name = 0;
    int pid = 0;
    CThreadList list = hbThreadList();
    for (i = 0; i < list.count(); i++) {
        SThreadInfo *e = list.at(i);
        if (tid == e->tid) {
            osThread = e->osThread;
            name = e->name;
            pid = e->pid;
            processName = e->processName;
            break;
        }
    }
    hbFprintf(&hbStderr, sWatchdogWarningLine, pid, processName, tid, osThread, name);
    t.error(sWatchdogWarning, pid, processName, tid, osThread, name);
    hbErrorLog(0, 5, sWatchdogWarning, pid, processName, tid, osThread, name);
    hbSystem(sWatchdogWarnDump);
}

void COnOffPresCtrl::threadTerminated(int tid)
{
    CHBTrace t(&tiThreadTerminated);
    int i = 0;
    int pid = 0;
    const char *processName = 0;
    int osThread = 0;
    const char *name = 0;
    CThreadList list = hbThreadList();
    for (i = 0; i < list.count(); i++) {
        SThreadInfo *e = list.at(i);
        if (tid == e->tid) {
            osThread = e->osThread;
            name = e->name;
            pid = e->pid;
            processName = e->processName;
            break;
        }
    }
    hbFprintf(&hbStderr, sThreadTerminatedLine, pid, processName, tid, osThread, name);
    t.error(sThreadTerminated, pid, processName, tid, osThread, name);
    hbSystem(sWatchdogTimeoutDump);
    stopWorker(worker);
    hbExit(-1);
}

void COnOffPresCtrl::processSoundEvent(const SOnOffEvent *e)
{
    CHBTrace t(&tiSoundEvent);
    if (e->type == 0x202 && e->id == 0xc0000014) {
        int state = soundStatus->state;
        int event = soundStatus->event;
        if (state == 2) {
            t.info(sSoundEvent, event);
            if (event) {
                if (fsm.isSoundActive())
                    fsm.setSound(1, 1);
                else {
                    fsm.setSound(1, 1);
                    fsm.trigger(22);
                }
            } else if (fsm.isSoundActive()) {
                fsm.setSound(0, 1);
                if (!fsm.isSoundActive())
                    fsm.trigger(21);
            }
        } else
            t.info(sSoundEventState, state);
    }
}

void COnOffPresCtrl::dumpUptime()
{
    CHBTrace t(&tiDumpUptime);
    CUptime &current = currentUptime;
    int start = current.start;
    current.elapsed = uptimeElapsed(&start);
    current.update(&time, &date);
    t.info(sCurrentUptime);
    if (t.isEnabled(64))
        t.debug(sUptimeLine, current.toString().c_str());
    t.info(sLastUptime);
    if (t.isEnabled(64))
        t.debug(sUptimeLine, lastUptime.toString().c_str());
}
