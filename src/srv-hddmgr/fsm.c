#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include "fsm.h"
#include "confparser.h"

#define FSM_ENTER(fsm, s)                                                                                              \
    (fsm)->state = (s);                                                                                                \
    (fsm)->step = 0;                                                                                                   \
    (fsm)->again++

#define FSM_REPORT(fsm, s, n)                                                                                          \
    (fsm)->reportState = (s);                                                                                          \
    (fsm)->reportNext = (n);                                                                                           \
    (fsm)->changes++

int hddMgrFsmInit(void *arg, void *table)
{
    fsm_t *fsm = arg;
    hddmgr_persistency_t *data = table;
    fsm_iface_t *iface;
    smart_info_t *smart;
    int ret;
    unsigned recovery;

    if (fsm == NULL || data == NULL)
        return -1;
    smart = fsm->smart;
    iface = fsm->iface;
    memset(iface, 0, sizeof(*iface));
    memset(fsm, 0, sizeof(*fsm));
    fsm->smart = smart;
    fsm->iface = iface;
    fsm->smart->vendor = DRIVE_UNKNOWN;
    fsm->iface->smart.vendor = DRIVE_UNKNOWN;
    ret = pthread_rwlock_init(&fsm->lock, NULL);
    if (ret != EOK) {
        hddMgrLogError(0, "Can't initialize read/write lock.");
        return ret;
    }
    ret = pthread_rwlock_init(&iface->lock, NULL);
    if (ret != EOK) {
        hddMgrLogError(0, "Can't initialize read/write lock.");
        return ret;
    }
    memset(&fsm->spins, 0, sizeof(fsm->spins));
    if ((unsigned)hddMgrCfg.spinSamples - 1 > HISTORY_MAX - 1)
        fsm->spins.size = HISTORY_MAX;
    else
        fsm->spins.size = hddMgrCfg.spinSamples;
    fsm->spins.values = calloc(1, fsm->spins.size);
    fsm->spins.index = 0;
    fsm->spins.flags = fsm->spins.values != NULL;
    fsm->spins.ratio = 0;
    fsm->spins.sum = 0;
    memset(&fsm->temps, 0, sizeof(fsm->temps));
    if ((unsigned)hddMgrCfg.tempGradFactor - 1 > HISTORY_MAX - 1)
        fsm->temps.size = HISTORY_MAX;
    else
        fsm->temps.size = hddMgrCfg.tempGradFactor;
    fsm->temps.values = calloc(sizeof(int), fsm->temps.size);
    fsm->temps.index = 0;
    fsm->temps.flags = fsm->temps.values != NULL;
    if (hddMgrCfg.slope1Height > hddMgrCfg.minHeight && hddMgrCfg.slope1Height < hddMgrCfg.maxHeight &&
        hddMgrCfg.slope1Temp > hddMgrCfg.minTemp && hddMgrCfg.slope1Temp < hddMgrCfg.maxTemp) {
        hddMgrCfg.slope1Num = hddMgrCfg.slope1Temp - hddMgrCfg.maxTemp;
        hddMgrCfg.slope1Den = hddMgrCfg.maxHeight - hddMgrCfg.slope1Height;
        hddMgrCfg.slope1Offset =
            -hddMgrCfg.slope1Height * hddMgrCfg.slope1Num / hddMgrCfg.slope1Den + hddMgrCfg.maxTemp;
        hddMgrCfg.flags |= 4;
    }
    if (hddMgrCfg.slope1Height > hddMgrCfg.minHeight + hddMgrCfg.marginHeight &&
        hddMgrCfg.slope1Height < hddMgrCfg.maxHeight - hddMgrCfg.marginHeight &&
        hddMgrCfg.slope1Temp > hddMgrCfg.minTemp + hddMgrCfg.marginTemp &&
        hddMgrCfg.slope1Temp < hddMgrCfg.maxTemp - hddMgrCfg.marginTemp) {
        hddMgrCfg.slope2Num = hddMgrCfg.slope1Temp - (hddMgrCfg.maxTemp - hddMgrCfg.marginTemp);
        hddMgrCfg.slope2Den = hddMgrCfg.maxHeight - hddMgrCfg.marginHeight - hddMgrCfg.slope1Height;
        hddMgrCfg.slope2Offset = hddMgrCfg.maxTemp - hddMgrCfg.marginTemp +
                                 -hddMgrCfg.slope1Height * hddMgrCfg.slope2Num / hddMgrCfg.slope2Den;
        hddMgrCfg.flags |= 8;
    }
    fsm->state = FSM_NONE;
    fsm->step = 0;
    fsm->conditions = 0;
    fsm->detachCond = 0;
    fsm->reportState = 0;
    fsm->next = 0;
    fsm->events = 0;
    fsm->timestamp = getTimestamp();
    fsm->reportNext = 0;
    fsm->lastConditions = 0;
    fsm->timeLeft = 0;
    fsm->diagCond = 0;
    fsm->tempCond = 0;
    fsm->tempPending = 0;
    fsm->heightCond = 0;
    fsm->heightPending = 0;
    fsm->tempFiltered = 0;
    fsm->heightFiltered = 0;
    fsm->tempTime = getTimestamp();
    fsm->heightTime = getTimestamp();
    hddMgrLogInfo(0, "Persistency is loaded [ h: %d, t: %d, boot: %s, debug: %s ]", data->height, data->temperature,
                  data->request == 1 ? "w/o HDD" : "Normal", hddMgrFsmStateName(data->debugMode));
    fsm->temp = data->temperature;
    fsm->tempGradient = 0;
    fsm->gradientInterval = hddMgrCfg.tempPollInterval * fsm->temps.size;
    fsm->height = iface->height = data->height;
    fsm->powerMode = iface->powerMode = 0xffff;
    fsm->heightValid = 0;
    fsm->request = 0;
    fsm->requestValid = 0;
    iface->temp = fsm->temp;
    iface->tempGradient = fsm->tempGradient;
    iface->gradientInterval = fsm->gradientInterval;
    iface->lastConditions = fsm->lastConditions;
    iface->nextState = fsm->reportNext;
    iface->state = fsm->reportState;
    iface->conditions = fsm->lastConditions;
    iface->timestamp = fsm->timestamp;
    iface->changed = 0;
    iface->heightValid = fsm->heightValid;
    iface->request = fsm->request;
    iface->requestValid = fsm->requestValid;
    iface->debugEnable = -1;
    iface->debugState = 0;
    fsm->debugMode = 0;
    fsm->debugState = 0;
    fsm->debugDelay = 0;
    if (hddMgrEnable == 0) {
        hddMgrLogWarning(0, "Starting in disabled mode.");
        fsm->debugMode = 1;
        fsm->state = FSM_GO_ATTACHED;
    } else if (data->debugMode != 0) {
        fsm->debugMode = 1;
        fsm->debugState = data->debugMode;
    }
    fsm->conditions |= fsm->debugMode ? COND_DEBUG : 0;
    fsm->holdDetached = data->request == 1;
    ret = fsmConnect(&hddMgrEide, hddMgrCfg.eidePath, &hddMgrServerId, NULL);
    fsm->commCond = ret != EOK ? COND_OPEN_FAILED : 0;
    fsm->reinit = 1;
    fsm->needAttach = 1;
    fsm->needDetach = 0;
    fsm->mounted = 0;
    fsm->pollErrors = 0;
    fsm->retries = 0;
    fsm->checkMask = 0;
    fsm->eepromRead = fsm->debugMode != 0;
    fsm->checksDone = 0;
    recovery = 0;
    memset(&hddMgrCheckCtl, 0, sizeof(hddMgrCheckCtl));
    hddMgrCheckCtl.stop = hddMgrCfg.flags & 0x40 ? 0 : 1;
    hddMgrCheckCtl.state = recovery;
    ret = pthread_mutex_init(&hddMgrCheckCtl.mutex, NULL);
    if (ret != EOK) {
        hddMgrLogError(0, "Can't initialize mutex.");
        return ret;
    }
    fsmTimerSet(fsm, TIMER_TEMPERATURE, 0);
    fsmTimerSet(fsm, TIMER_DIAGNOSTICS, 0);
    fsmTimerSet(fsm, TIMER_HEIGHT, hddMgrCfg.heightLoadTimeout);
    fsmCheckLimits(fsm, 3);
    fsm->tempFiltered = fsm->tempCond;
    fsm->heightFiltered = fsm->heightCond;
    fsm->recovery = recovery;
    fsm->conditions &= 0x1ffffc00;
    fsm->conditions |= fsm->tempFiltered | fsm->heightFiltered | fsm->diagCond;
    fsm->detachCond = fsm->conditions & COND_DETACH;
    fsm->recovery |= fsm->heightFiltered & COND_DETACH ? COND_HEIGHT_LOADED : 0;
    fsm->recovery |= fsm->tempFiltered & COND_DETACH ? COND_TEMP_POLLED : 0;
    fsmPollConditions(10, fsm);
    return EOK;
}

int fsmAttachDelay(fsm_t *fsm, unsigned timer)
{
    if (fsm == NULL)
        return 0;
    return 1;
}

unsigned fsmEvaluate(fsm_t *fsm)
{
    unsigned events = 0;
    int detach;

    if (fsm == NULL)
        return 0;
    if (fsm->reinit)
        events |= EVENT_REINIT;
    if ((fsm->conditions & 0x1b) == 0 || (fsm->conditions & (COND_TEMP_UNAVAILABLE | COND_HEIGHT_UNAVAILABLE)) ==
                                             (COND_TEMP_UNAVAILABLE | COND_HEIGHT_UNAVAILABLE))
        events |= EVENT_ATTACHED;
    if (hddMgrCfg.flags & 1) {
        switch (fsm->state) {
        case FSM_ATTACHED:
        case FSM_IDLE:
            events |= EVENT_IDLE;
        }
    }
    detach = (fsm->conditions & 0x80020004) == 0x20004;
    if (fsm->holdDetached || (fsm->reinit && detach))
        events |= EVENT_DETACHED;
    if ((fsm->conditions & (COND_TEMP_UNAVAILABLE | COND_HEIGHT_UNAVAILABLE)) ==
            (COND_TEMP_UNAVAILABLE | COND_HEIGHT_UNAVAILABLE) ||
        ((events & EVENT_ATTACHED) &&
         (fsm->recovery & ~fsm->conditions & (COND_TEMP_POLLED | COND_HEIGHT_LOADED)) == 0))
        events |= EVENT_RECOVERED;
    if (fsm->commCond & COND_COMM_MASK)
        events |= EVENT_MALFUNCTION;
    return events;
}

int fsmDefault(fsm_t *fsm)
{
    if (fsm == NULL)
        return EINVAL;
    if (fsm->step != 0) {
        hddMgrLogError(0, "Incorrect state step in state: %s", hddMgrFsmStateName(fsm->state));
        fsm->step = 0;
    }
    if (fsm->events & EVENT_DETACHED) {
        hddMgrLogInfo(0, "Default: Switch to DETACHED.");
        fsm->state = FSM_GO_DETACHED;
    } else if (fsm->events & EVENT_MALFUNCTION) {
        hddMgrLogInfo(0, "Default: Switch to HDD_MALFUNCTION.");
        fsm->state = FSM_GO_HDD_MALFUNCTION;
    } else {
        hddMgrLogInfo(0, "Default: Switch to INIT.");
        fsm->state = FSM_INIT;
    }
    fsm->step = 0;
    fsm->again++;
    FSM_REPORT(fsm, fsm->state, 0);
    return EOK;
}

int fsmStateInit(fsm_t *fsm)
{
    int ret = 0;
    unsigned value;

    if (fsm == NULL)
        return EINVAL;
    switch (fsm->step) {
    default:
        hddMgrLogError(0, "Incorrect state step in state: %s", hddMgrFsmStateName(fsm->state));
        fsm->step = 0;
    case 0:
        fsm->step++;
        FSM_REPORT(fsm, fsm->state, 0);
    case 1:
        fsm->smartUpdated = fsmPollSmart(1, fsm, NULL);
        ret = fsmUpdateConditions(2, fsm, &hddMgrPersistency);
        if (ret != EOK)
            hddMgrLogError(0, "ERROR <%s> writing persistency data to <%s>", strerror(ret), hddMgrCfg.persistencyPath);
        fsm->step++;
    case 2:
        ret = eepromRead(&fsm->checkMask);
        if (ret != EOK) {
            fsm->checkMask = -1;
            hddMgrLogError(0, "ERROR <%s> reading EEPROM data from <%s>.Info not available on hard drive consistency.",
                           strerror(ret), hddMgrCfg.eepromPath);
        }
        fsm->eepromRead = 1;
        if (fsm->checkMask) {
            ret = helperPerformDiskChecks(fsm->checkMask, &hddMgrCheckCtl);
            if (ret != EOK)
                hddMgrLogError(0, "Launching the disk checking thread failed with <%s>", strerror(ret));
            else
                hddMgrLogInfo(0, "Launched the disk checking thread...", strerror(ret));
        } else {
            hddMgrCheckCtl.state = 6;
        }
        fsm->step++;
    case 3:
        value = helperGetDiskChecksState(&hddMgrCheckCtl);
        ret = fsmSetCheckCondition(value, fsm);
        FSM_REPORT(fsm, fsm->state, 0);
        if (value <= 5)
            break;
        fsm->step++;
    case 4:
        fsm->mounted = hddMgrCheckCtl.f40 != 0;
        fsm->checksDone = 1;
        value = helperGetArg(&hddMgrCheckCtl);
        if (value != fsm->checkMask) {
            fsm->checkMask = value;
            ret = eepromWrite(fsm->checkMask);
            if (ret != EOK)
                hddMgrLogError(0,
                               "ERROR <%s> writing EEPROM data to <%s>. Up-to-date info will not be available on hard "
                               "drive consistency.",
                               strerror(ret), hddMgrCfg.eepromPath);
        }
        ret = hddMgrSetAccess(0, 0, 0, 0);
        if (fsm->events & EVENT_MALFUNCTION) {
            hddMgrLogInfo(0, "INIT: Switch to HDD_MALFUNCTION.");
            fsm->state = FSM_GO_HDD_MALFUNCTION;
        } else {
            hddMgrLogInfo(0, "INIT: Switch to ATTACHED.");
            fsm->state = FSM_GO_ATTACHED;
        }
        fsm->step = 0;
        fsm->reinit = 0;
        fsm->again++;
        FSM_REPORT(fsm, fsm->state, 0);
    }
    return ret;
}

int fsmStateGoAttached(fsm_t *fsm)
{
    int ret = 0;
    int err;
    int count;
    unsigned mask = 0;

    if (fsm == NULL)
        return EINVAL;
    switch (fsm->step) {
    default:
        hddMgrLogError(0, "Incorrect state step in state: %s", hddMgrFsmStateName(fsm->state));
        fsm->step = 0;
    case 0:
        fsm->retries = 0;
        fsm->step++;
    case 1:
        if (fsm->mounted == 0) {
            count = -1;
            ret = hddMgrWaitForPartitions(hddMgrCfg.partitionsTimeout, &count);
            if (count == -1)
                hddMgrLogError(0, "Waiting for partitions failed with <%s>", strerror(ret));
            else if (count > 0)
                hddMgrLogError(0, "Waiting for <%d> partitions timed out.", count);
            mask = 0;
            err = hddMgrMountPartitions(0, &count, &mask);
            if (err == EOK) {
                fsm->mounted = 1;
                fsm->needAttach = 1;
                hddMgrLogWarning(0, "Mounted %d partitions ...", count);
            } else {
                hddMgrLogInfo(0, "No partitions were mounted on ATTACHED entering.");
            }
            mask |= fsm->checkMask;
            if (mask != fsm->checkMask) {
                fsm->checkMask = mask;
                err = eepromWrite(fsm->checkMask);
                if (err != EOK)
                    hddMgrLogError(0,
                                   "ERROR <%s> writing EEPROM data to <%s>. up-to-date info will not be available on "
                                   "hard drive consistency.",
                                   strerror(err), hddMgrCfg.eepromPath);
            }
        }
        fsm->step++;
    case 2:
        if (fsm->needAttach) {
            if (hddMgrCountDevs() != 0) {
                hddMgrLogError(0, "FORCED Detaching of paths ...");
                fsm->needDetach = 0;
                if (hddMgrDetachAll() != 0)
                    hddMgrLogError(0, "Errors occured during detaching intercepted paths.");
            }
            fsm->needAttach = 0;
            ret = hddMgrAttachPaths();
            if (ret != -1) {
                if (hddMgrCountDevs() == 0) {
                    fsm->needAttach = 1;
                    hddMgrLogError(0, "ERROR: none of intercepted paths were attached.");
                } else if (ret == 0) {
                    hddMgrLogInfo(0, "All intercepted paths were attached.");
                }
            }
        }
        fsm->step++;
    case 3:
        FSM_REPORT(fsm, FSM_ATTACHED, 0);
        ret = hddMgrSetAccess(0, 0, 0, 0);
        FSM_ENTER(fsm, FSM_ATTACHED);
    }
    return ret;
}

int fsmStateAttached(fsm_t *fsm)
{
    int ret = 0;
    int delay;

    if (fsm == NULL)
        return EINVAL;
    switch (fsm->step) {
    default:
        hddMgrLogError(0, "Incorrect state step in state: %s", hddMgrFsmStateName(fsm->state));
        fsm->step = 0;
    case 0:
        fsm->next = 0;
        fsm->step++;
    case 1:
        if (fsm->events & EVENT_MALFUNCTION) {
            hddMgrLogInfo(0, "ATTACHED: Switch to HDD_MALFUNCTION.");
            FSM_ENTER(fsm, FSM_GO_HDD_MALFUNCTION);
        } else if (fsm->events & EVENT_REINIT) {
            hddMgrLogInfo(0, "ATTACHED: Switch to INIT.");
            FSM_ENTER(fsm, FSM_INIT);
        } else if (fsm->events & EVENT_IDLE) {
            hddMgrLogInfo(0, "ATTACHED: Switch to IDLE posted.");
            if (fsm->idleEntered) {
                delay = hddMgrCfg.idleDelay;
            } else {
                delay = hddMgrCfg.idleInitDelay;
                fsm->idleEntered = 1;
            }
            ret = fsmTimerSet(fsm, TIMER_STATE, delay);
            fsm->next = FSM_GO_IDLE;
            fsm->step++;
            FSM_REPORT(fsm, FSM_ATTACHED, FSM_GO_IDLE);
        }
        break;
    case 2:
        if (fsm->events & EVENT_MALFUNCTION) {
            hddMgrLogInfo(0, "ATTACHED: Switch to HDD_MALFUNCTION posted.");
            FSM_ENTER(fsm, FSM_GO_HDD_MALFUNCTION);
            break;
        }
        if (fsm->requestValid == 1 && fsm->request == FSM_ATTACHED) {
            hddMgrLogInfo(0, "ATTACHED: Switch to ATTACHED (requested).");
            fsm->request = 0;
            fsm->requestValid = 0;
            if (fsm->next == FSM_GO_IDLE) {
                ret = fsmTimerSet(fsm, TIMER_STATE, hddMgrCfg.idleDelay);
                fsm->changes++;
            }
            break;
        }
        if (!fsmTimerExpired(fsm, TIMER_STATE))
            break;
    case 3:
        FSM_ENTER(fsm, fsm->next);
    }
    return ret;
}

int fsmStateGoIdle(fsm_t *fsm)
{
    int ret = 0;

    if (fsm == NULL)
        return EINVAL;
    switch (fsm->step) {
    default:
        hddMgrLogError(0, "Incorrect state step in state: %s", hddMgrFsmStateName(fsm->state));
        fsm->step = 0;
    case 0:
        fsm->retries = 0;
        fsm->step++;
    case 1:
        hddMgrSetAccess(0, hddMgrCfg.advErrSuspended, hddMgrCfg.defErrSuspended, 1);
        fsm->step++;
    case 2:
        ret = hddMgrWaitHandlersIdle(50);
        if (ret == EOK) {
            fsm->step++;
            fsm->retries = 0;
        } else {
            if (++fsm->retries < 3)
                break;
            hddMgrLogWarning(0, "Waiting for handlers being idle failed with <%s>", strerror(ret));
            fsm->retries = 0;
            fsm->step++;
        }
    case 3:
        fsm->powerMode = hddMgrPowerModes[1];
        fsm->step++;
    case 4:
        fsm->state = FSM_IDLE;
        if (fsm->requestValid == 1) {
            fsm->request = 0;
            fsm->requestValid = 0;
        }
        fsm->step = 0;
        fsm->again++;
        FSM_REPORT(fsm, FSM_IDLE, 0);
    }
    return ret;
}

int fsmStateIdle(fsm_t *fsm)
{
    int ret = 0;

    if (fsm == NULL)
        return EINVAL;
    switch (fsm->step) {
    default:
        hddMgrLogError(0, "Incorrect state step in state: %s", hddMgrFsmStateName(fsm->state));
        fsm->step = 0;
    case 0:
        fsm->next = 0;
        fsm->step++;
    case 1:
        if (fsm->events & EVENT_MALFUNCTION) {
            hddMgrLogInfo(0, "IDLE: Switch to HDD_MALFUNCTION.");
            FSM_ENTER(fsm, FSM_GO_HDD_MALFUNCTION);
        } else if (fsm->requestValid == 1 && fsm->request == FSM_ATTACHED) {
            hddMgrLogInfo(0, "IDLE: Switch to ATTACHED (requested).");
            fsm->request = 0;
            fsm->requestValid = 0;
            ret = fsmTimerClear(fsm, TIMER_STATE);
            FSM_ENTER(fsm, FSM_GO_ATTACHED);
        } else {
            hddMgrLogInfo(0, "IDLE: Switch to ATTACHED posted.");
            ret = fsmTimerSet(fsm, TIMER_STATE, hddMgrCfg.activeDelay);
            fsm->next = FSM_GO_ATTACHED;
            fsm->step++;
            FSM_REPORT(fsm, FSM_IDLE, FSM_GO_ATTACHED);
        }
        break;
    case 2:
        if (fsm->events & EVENT_MALFUNCTION) {
            hddMgrLogInfo(0, "IDLE: Switch to HDD_MALFUNCTION posted.");
            FSM_ENTER(fsm, FSM_GO_HDD_MALFUNCTION);
            break;
        }
        if (fsm->requestValid == 1 && fsm->request == FSM_ATTACHED) {
            hddMgrLogInfo(0, "IDLE: Switch to ATTACHED (requested).");
            fsm->request = 0;
            fsm->requestValid = 0;
            ret = fsmTimerClear(fsm, TIMER_STATE);
            FSM_ENTER(fsm, FSM_GO_ATTACHED);
            break;
        }
        if (!fsmTimerExpired(fsm, TIMER_STATE))
            break;
    case 3:
        FSM_ENTER(fsm, fsm->next);
    }
    return ret;
}

int fsmStateGoDetached(fsm_t *fsm)
{
    int ret = 0;

    if (fsm == NULL)
        return EINVAL;
    switch (fsm->step) {
    default:
        hddMgrLogError(0, "Incorrect state step in state: %s", hddMgrFsmStateName(fsm->state));
        fsm->step = 0;
    case 0:
        fsm->retries = 0;
        hddMgrSetAccess(0, hddMgrCfg.advErrDetached, hddMgrCfg.defErrDetached, 0);
        fsm->step++;
    case 1:
        ret = eideSetPowerMode(&hddMgrEide, 2);
        if (ret != EOK)
            hddMgrLogInfo(0, "Failed putting drive to STANDBY mode, error <%s>", strerror(ret));
        fsm->powerMode = hddMgrPowerModes[2];
        fsm->step++;
    case 2:
        FSM_ENTER(fsm, FSM_DETACHED);
        FSM_REPORT(fsm, FSM_DETACHED, 0);
    }
    return ret;
}

int fsmStateDetached(fsm_t *fsm)
{
    int ret = 0;

    if (fsm == NULL)
        return EINVAL;
    switch (fsm->step) {
    default:
        hddMgrLogError(0, "Incorrect state step in state: %s", hddMgrFsmStateName(fsm->state));
        fsm->step = 0;
    case 0:
        fsm->next = 0;
        fsm->step++;
        fsm->holdDetached = 0;
    case 1:
        if ((fsm->events & EVENT_MALFUNCTION) && (fsm->events & EVENT_RECOVERED)) {
            hddMgrLogInfo(0, "DETACHED: Switch to HDD_MALFUNCTION.");
            fsm->next = FSM_GO_HDD_MALFUNCTION;
            fsm->step = 3;
            fsm->again++;
        } else if ((fsm->events & EVENT_REINIT) && (fsm->events & EVENT_RECOVERED)) {
            hddMgrLogInfo(0, "DETACHED: Switch to INIT.");
            fsm->next = FSM_INIT;
            fsm->step = 3;
            fsm->again++;
        } else if (fsm->events & EVENT_RECOVERED) {
            hddMgrLogInfo(0, "DETACHED: Switch to ATTACHED.");
            ret = fsmTimerSet(fsm, TIMER_STATE, fsmAttachDelay(fsm, 0));
            fsm->next = FSM_GO_ATTACHED;
            fsm->step++;
        } else {
            break;
        }
        FSM_REPORT(fsm, FSM_DETACHED, fsm->next);
    case 2:
        if ((fsm->events & EVENT_MALFUNCTION) && (fsm->events & EVENT_RECOVERED)) {
            hddMgrLogInfo(0, "DETACHED: Switch to HDD_MALFUNCTION posted.");
            fsm->next = FSM_GO_HDD_MALFUNCTION;
            fsm->step = 3;
            fsm->again++;
            break;
        }
        if (!fsmTimerExpired(fsm, TIMER_STATE))
            break;
    case 3:
        FSM_ENTER(fsm, fsm->next);
    }
    return ret;
}

int fsmStateTerminate(fsm_t *fsm)
{
    int ret = 0;
    unsigned mask = 0;

    if (fsm == NULL)
        return EINVAL;
    switch (fsm->step) {
    default:
        hddMgrLogError(0, "Incorrect state step in state: %s", hddMgrFsmStateName(fsm->state));
        fsm->step = 0;
    case 0:
        hddMgrLogInfo(0, "TERMINATE: in progress ...");
        hddMgrSetAccess(5, 5, 5, 0);
        fsm->retries = 0;
        fsm->step++;
    case 1:
        ret = fsmUpdateConditions(6, fsm, &hddMgrPersistency);
        if (ret != EOK)
            hddMgrLogError(0, "ERROR <%s> writing persistency data to <%s>", strerror(ret), hddMgrCfg.persistencyPath);
        fsm->step++;
    case 2:
        ret = hddMgrWaitQueueIdle(150);
        if (ret != EOK)
            hddMgrLogWarning(0, "Waiting for input queue being empty failed with <%s>", strerror(ret));
        fsm->step++;
    case 3:
        ret = hddMgrWaitHandlersIdle(50);
        if (ret == EOK) {
            fsm->step++;
            fsm->retries = 0;
        } else {
            if (++fsm->retries < 3)
                break;
            hddMgrLogWarning(0, "Waiting for handlers being idle failed with <%s>", strerror(ret));
            fsm->retries = 0;
            fsm->step++;
        }
    case 4:
        if (hddMgrCountDevs() != 0) {
            if (hddMgrDetachAll() != 0)
                hddMgrLogError(0, "Errors occured during detaching intercepted paths");
        }
        fsm->step++;
    case 5:
        mask = 0;
        ret = hddMgrUnmountPartitions(NULL, &mask);
        fsm->mounted = 0;
        mask = ~mask & fsm->checkMask;
        if (mask != fsm->checkMask) {
            fsm->checkMask = mask;
            if (eepromWrite(fsm->checkMask) != EOK)
                hddMgrLogError(0,
                               "ERROR <%s> writing EEPROM data to <%s>. up-to-date info will not be available on hard "
                               "drive consistency.",
                               strerror(ret), hddMgrCfg.eepromPath);
        }
        fsm->step++;
    case 6:
        if (hddMgrDaemon) {
            mask = 3;
            if (eideSetPowerMode(&hddMgrEide, mask) != EOK)
                hddMgrLogInfo(0, "TERMINATE: failed drive parking");
            else
                hddMgrLogInfo(0, "TERMINATE: parked the drive by %s mode.", eidePowerModeName(mask));
        }
        ret = eideClose(&hddMgrEide);
        hddMgrLogInfo(0, "TERMINATE: finished.");
        hddMgrEndProcess(0);
    }
    return ret;
}

int fsmStateGoMalfunction(fsm_t *fsm)
{
    int ret = 0;

    if (fsm == NULL)
        return EINVAL;
    switch (fsm->step) {
    default:
        hddMgrLogError(0, "Incorrect state step in state: %s", hddMgrFsmStateName(fsm->state));
        fsm->step = 0;
    case 0:
        fsm->retries = 0;
        fsm->step++;
    case 1:
        hddMgrSetAccess(2, 2, 2, 0);
        fsm->step++;
    case 2:
        ret = hddMgrWaitQueueIdle(50);
        if (ret != EOK)
            hddMgrLogWarning(0, "Waiting for input queue being empty failed with <%s>", strerror(ret));
        fsm->step++;
    case 3:
        ret = hddMgrWaitHandlersIdle(50);
        if (ret == EOK) {
            fsm->step++;
            fsm->retries = 0;
        } else {
            if (++fsm->retries < 3)
                break;
            hddMgrLogWarning(0, "Waiting for handlers being idle failed with <%s>", strerror(ret));
            fsm->retries = 0;
            fsm->step++;
        }
    case 4:
        if (hddMgrCountDevs() != 0) {
            if (fsm->needDetach) {
                fsm->needDetach = 0;
                fsm->needAttach = 1;
                ret = hddMgrDetachAll();
                if (ret != EOK)
                    hddMgrLogError(0, "Errors occured during detaching intercepted paths");
            }
        }
        fsm->step++;
    case 5:
        FSM_ENTER(fsm, FSM_HDD_MALFUNCTION);
        FSM_REPORT(fsm, FSM_HDD_MALFUNCTION, 0);
    }
    return ret;
}

int fsmStateMalfunction(fsm_t *fsm)
{
    int ret = 0;

    if (fsm == NULL)
        return EINVAL;
    switch (fsm->step) {
    default:
        hddMgrLogError(0, "Incorrect state step in state: %s", hddMgrFsmStateName(fsm->state));
        fsm->step = 0;
    case 0:
        fsm->next = 0;
        fsm->step++;
    case 1:
        if (fsm->events & EVENT_MALFUNCTION)
            break;
        if (fsm->events & EVENT_DETACHED) {
            hddMgrLogInfo(0, "HDD_MALFUNCTION: Switch to DETACHED.");
            fsm->state = FSM_GO_DETACHED;
        } else if ((fsm->events & EVENT_REINIT) && (fsm->events & EVENT_ATTACHED)) {
            hddMgrLogInfo(0, "HDD_MALFUNCTION: Switch to INIT.");
            fsm->state = FSM_INIT;
        } else if (fsm->events & EVENT_ATTACHED) {
            hddMgrLogInfo(0, "HDD_MALFUNCTION: Switch to ATTACHED.");
            fsm->state = FSM_GO_ATTACHED;
        } else {
            break;
        }
        fsm->step = 0;
        fsm->again++;
        FSM_REPORT(fsm, fsm->state, 0);
    }
    return ret;
}

int fsmStateDebug(fsm_t *fsm)
{
    int ret = 0;
    int next;

    if (fsm == NULL)
        return EINVAL;
    if (fsm->debugState) {
        next = fsm->debugState;
        fsm->debugState = 0;
        switch (next) {
        case FSM_ATTACHED:
            next = FSM_GO_ATTACHED;
            break;
        case FSM_DETACHED:
            next = FSM_GO_DETACHED;
            break;
        case FSM_IDLE:
            next = FSM_GO_IDLE;
            break;
        case FSM_HDD_MALFUNCTION:
            next = FSM_GO_HDD_MALFUNCTION;
            break;
        default:
            next = FSM_GO_ATTACHED;
        }
        if (fsm->debugDelay == 0) {
            fsm->state = next;
            fsm->step = 0;
            fsm->next = 0;
            ret = fsmTimerClear(fsm, TIMER_STATE);
            fsm->again++;
        } else {
            fsm->next = next;
            ret = fsmTimerSet(fsm, TIMER_STATE, fsm->debugDelay);
        }
    } else if (fsmTimerExpired(fsm, TIMER_STATE)) {
        fsm->state = fsm->next;
        fsm->step = 0;
        fsm->next = 0;
        ret = fsmTimerClear(fsm, TIMER_STATE);
        fsm->again++;
    }
    FSM_REPORT(fsm, fsm->state, fsm->next);
    return ret;
}

int hddMgrFsmRun(void *arg)
{
    fsm_t *fsm = arg;
    fsm_iface_t *iface;
    int connected;
    int ret;
    int enable;

    if (fsm == NULL)
        return EINVAL;
    do {
        fsm->again = 0;
        fsm->smartUpdated = 0;
        fsm->changes = 0;
        if (fsm == NULL)
            return -1;
        ret = pthread_rwlock_wrlock(&fsm->lock);
        if (ret != EOK) {
            hddMgrLogError(0, "Can't acquire write lock.");
            return ret;
        }
        iface = fsm->iface;
        ret = pthread_rwlock_rdlock(&iface->lock);
        if (ret != EOK) {
            pthread_rwlock_unlock(&fsm->lock);
            hddMgrLogError(0, "Can't acquire interface read lock.");
            return ret;
        }
        if (iface->heightValid) {
            fsm->loadedHeight = iface->loadedHeight;
            fsm->heightValid = 1;
            iface->heightValid = 0;
        }
        if (iface->requestValid) {
            fsm->request = iface->request;
            fsm->requestValid = 1;
            iface->requestValid = 0;
        }
        if (iface->debugEnable != -1) {
            enable = iface->debugEnable != 0;
            iface->debugEnable = -1;
            if (enable == 0) {
                fsm->debugState = 0;
                fsm->debugDelay = 0;
                iface->debugTempValid = 0;
                fsmSetPersistentState(&hddMgrPersistency, 0);
            } else {
                fsmSetPersistentState(&hddMgrPersistency, fsm->state);
            }
            if (fsm->debugMode != enable) {
                fsm->debugMode = enable;
                fsmTimerClear(fsm, TIMER_STATE);
                fsm->next = 0;
                hddMgrLogWarning(0, "Debug mode: %sabled", enable ? "En" : "Dis");
            }
        }
        if (fsm->debugMode && iface->debugState) {
            fsm->debugState = iface->debugState;
            iface->debugState = 0;
            fsm->debugDelay = iface->debugDelay;
            hddMgrLogWarning(0, "Debug mode: requested switch to <%s> in %dseconds",
                             hddMgrFsmStateName(fsm->debugState), fsm->debugDelay);
            fsmSetPersistentState(&hddMgrPersistency, fsm->debugState);
        }
        if (fsm->debugMode && iface->debugTempValid) {
            fsm->temp = iface->debugTemp;
            iface->debugTempValid = 0;
            hddMgrLogWarning(0, "Debug mode: loaded temperature %d in [0.1 C degrees]", fsm->temp);
        }
        fsm->conditions &= ~COND_DEBUG;
        fsm->conditions |= fsm->debugMode ? COND_DEBUG : 0;
        pthread_rwlock_unlock(&iface->lock);
        fsmTimersTick(fsm);
        ret = eideGetPowerMode(&hddMgrEide, &fsm->powerMode);
        if (ret == EOK) {
            fsm->pollErrors = 0;
            fsm->commCond &= ~(COND_OPEN_FAILED | COND_POLL_FAILED);
            if (fsm->powerMode <= 1)
                fsm->smartUpdated =
                    fsmPollSmart(hddMgrPulseCount != 0 && fsm->state != FSM_TERMINATE, fsm, &fsm->diagCond);
        } else {
            ret = fsmConnect(&hddMgrEide, hddMgrCfg.eidePath, &hddMgrServerId, &connected);
            if (ret == EOK)
                fsm->commCond &= ~COND_OPEN_FAILED;
            else
                fsm->commCond |= COND_OPEN_FAILED;
            ret = eideGetPowerMode(&hddMgrEide, &fsm->powerMode);
            if (ret != EOK) {
                if (++fsm->pollErrors)
                    fsm->commCond |= COND_POLL_FAILED;
            } else {
                fsm->commCond &= ~COND_POLL_FAILED;
            }
            if (connected == 0) {
                fsm->mounted = 0;
                hddMgrClearPartitions();
                fsm->needAttach = 1;
                fsm->needDetach = 1;
            }
        }
        fsm->conditions &= ~COND_COMM_MASK;
        fsm->conditions |= fsm->commCond;
        ret = fsmUpdateConditions(0, fsm, &hddMgrPersistency);
        if (ret != EOK)
            hddMgrLogError(0, "ERROR <%s> writing persistency data to <%s>", strerror(ret), hddMgrCfg.persistencyPath);
        if (hddMgrPulseCount != 0 && fsm->state != FSM_TERMINATE) {
            fsm->state = FSM_TERMINATE;
            fsm->step = 0;
            fsm->changes++;
            fsm->again++;
        }
        fsm->events = fsmEvaluate(fsm);
        switch (fsm->state) {
        default:
            if (fsm->debugMode == 0)
                fsmDefault(fsm);
            else
                fsmStateDebug(fsm);
            break;
        case FSM_INIT:
            fsmStateInit(fsm);
            break;
        case FSM_GO_ATTACHED:
            fsmStateGoAttached(fsm);
            break;
        case FSM_ATTACHED:
            if (fsm->debugMode == 0)
                fsmStateAttached(fsm);
            else
                fsmStateDebug(fsm);
            break;
        case FSM_GO_IDLE:
            fsmStateGoIdle(fsm);
            break;
        case FSM_IDLE:
            if (fsm->debugMode == 0)
                fsmStateIdle(fsm);
            else
                fsmStateDebug(fsm);
            break;
        case FSM_GO_DETACHED:
            fsmStateGoDetached(fsm);
            break;
        case FSM_DETACHED:
            if (fsm->debugMode == 0)
                fsmStateDetached(fsm);
            else
                fsmStateDebug(fsm);
            break;
        case FSM_TERMINATE:
            fsmStateTerminate(fsm);
            break;
        case FSM_GO_HDD_MALFUNCTION:
            fsmStateGoMalfunction(fsm);
            break;
        case FSM_HDD_MALFUNCTION:
            if (fsm->debugMode == 0)
                fsmStateMalfunction(fsm);
            else
                fsmStateDebug(fsm);
            break;
        }
        fsmTimerGet(fsm, TIMER_STATE, &fsm->timeLeft);
        fsm->lastConditions = fsm->conditions;
        ret = pthread_rwlock_wrlock(&iface->lock);
        if (ret != EOK) {
            pthread_rwlock_unlock(&fsm->lock);
            hddMgrLogError(0, "Can't acquire write lock.");
            return ret;
        }
        iface->powerMode = fsm->powerMode;
        iface->temp = fsm->temp;
        iface->height = fsm->height;
        iface->tempGradient = fsm->tempGradient;
        iface->gradientInterval = fsm->gradientInterval;
        iface->timeLeft = fsm->timeLeft;
        iface->state = fsm->reportState;
        iface->conditions = fsm->lastConditions;
        iface->timestamp = fsm->timestamp;
        iface->nextState = fsm->reportNext;
        iface->lastConditions = fsm->lastConditions;
        fsm->changes = 0;
        iface->changed = 1;
        if (fsm->smartUpdated) {
            memcpy(&iface->smart, fsm->smart, sizeof(iface->smart));
            fsm->smartUpdated = 0;
        }
        pthread_rwlock_unlock(&iface->lock);
        pthread_rwlock_unlock(&fsm->lock);
    } while (fsm->again);
    return EOK;
}
