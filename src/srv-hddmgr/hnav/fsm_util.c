#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "fsm.h"
#include "confparser.h"

static const char *const spinRatio = "Drive Spinning/PowerOn ratio";

typedef struct state_name {
    int state;
    const char *name;
} state_name_t;

static const state_name_t fsmStateNames[] = {
    { FSM_INIT, "INIT" },
    { FSM_GO_ATTACHED, "GO_ATTACHED" },
    { FSM_ATTACHED, "ATTACHED" },
    { FSM_GO_IDLE, "GO_IDLE" },
    { FSM_IDLE, "IDLE" },
    { FSM_GO_DETACHED, "GO_DETACHED" },
    { FSM_DETACHED, "DETACHED" },
    { FSM_HDD_MALFUNCTION, "HDD_MALFUNCTION" },
    { FSM_GO_HDD_MALFUNCTION, "GO_HDD_MALFUNCTION" },
    { FSM_TERMINATE, "TERMINATE" },
    { FSM_NONE, "UNKNOWN" },
};

int fsmConnectionErrors = 0;
int fsmHeightErrors = 0;
int fsmTempErrors = 0;
int fsmGradientReported = 0;

int fsmConnect(eide_t *eide, const char *path, int *server, int *failed)
{
    char name[256];
    int id;
    int level;
    int changed = 0;
    int ret;

    memset(name, 0, sizeof(name));
    if (path == NULL || server == NULL)
        return EOK;
    id = -1;
    ret = hddMgrFindServer(path, getpid(), name, sizeof(name), &id);
    if (failed != NULL)
        *failed = ret == EOK;
    if (ret == EOK) {
        if (*server != id) {
            *server = id;
            changed = 1;
            ret = eideOpen(eide, name, 3);
        }
    }
    if (ret == EOK) {
        if (fsmConnectionErrors | changed) {
            hddMgrLogWarning(0, "Established connection with <%s> on <%s>.", path, name);
            fsmConnectionErrors = 0;
            ret = eideGetApmLevel(&hddMgrEide, &level);
            if (ret == EOK)
                hddMgrLogError(0, "Device APM Level is: %d", level);
            else
                hddMgrLogError(0, "ERROR <%s> polling Device APM Level", strerror(ret));
        }
        ret = EOK;
    } else if (fsmConnectionErrors == 0) {
        hddMgrLogError(0, "Failed connection establishment with <%s>.", path);
        fsmConnectionErrors++;
    }
    return ret;
}

unsigned fsmTimersTick(fsm_t *fsm)
{
    unsigned expired = 0;
    unsigned i;

    if (fsm == NULL)
        return 0;
    for (i = 0; i < TIMER_COUNT; i++) {
        if (fsm->timers[i] != 0) {
            fsm->timers[i]--;
            if (fsm->timers[i] == 0)
                expired |= 1 << i;
        }
    }
    fsm->expired |= expired;
    return expired;
}

unsigned fsmTimerExpired(fsm_t *fsm, unsigned timer)
{
    unsigned ret = 0;
    if (fsm == NULL)
        return ret;
    ret = 0;
    if (timer < TIMER_COUNT)
        ret = fsm->expired & (1 << timer);
    return ret;
}

unsigned fsmTimerClear(fsm_t *fsm, unsigned timer)
{
    unsigned ret = 0;

    if (fsm == NULL)
        return 0;
    if (timer < TIMER_COUNT) {
        ret = fsm->expired & (1 << timer);
        fsm->expired &= ~(1 << timer);
        fsm->timers[timer] = 0;
    }
    return ret;
}

unsigned fsmTimerSet(fsm_t *fsm, unsigned timer, int value)
{
    unsigned ret = 0;

    if (fsm == NULL)
        return 0;
    if (timer < TIMER_COUNT) {
        ret = fsm->expired & (1 << timer);
        fsm->timers[timer] = value;
        if (value == 0)
            fsm->expired |= 1 << timer;
        else
            fsm->expired &= ~(1 << timer);
    }
    return ret;
}

unsigned fsmTimerGet(fsm_t *fsm, unsigned timer, int *value)
{
    unsigned ret = 0;

    if (fsm == NULL || value == NULL)
        return 0;
    if (timer < TIMER_COUNT) {
        ret = fsm->expired & (1 << timer);
        *value = fsm->timers[timer];
    }
    return ret;
}

int hddMgrFsmChanged(void *arg)
{
    fsm_t *fsm = arg;
    fsm_iface_t *iface;
    int changed;

    if (fsm == NULL)
        return -1;
    iface = fsm->iface;
    if (iface == NULL)
        return -1;
    if (pthread_rwlock_wrlock(&iface->lock) != EOK) {
        hddMgrLogError(0, "hddMgrFSMUnblockClientFlag: Can't acquire read lock.");
        return -1;
    }
    changed = iface->changed;
    iface->changed = 0;
    if (pthread_rwlock_unlock(&iface->lock) != EOK)
        return -1;
    return changed;
}

int fsmStateToClient(unsigned state, int transient)
{
    int ret = -1;

    switch (state) {
    case FSM_GO_ATTACHED:
        if (!transient)
            break;
    case FSM_ATTACHED:
        ret = 0;
        break;
    case FSM_GO_DETACHED:
        if (!transient)
            break;
    case FSM_DETACHED:
        ret = 1;
        break;
    case FSM_GO_IDLE:
        if (!transient)
            break;
    case FSM_IDLE:
        ret = 2;
        break;
    case FSM_GO_HDD_MALFUNCTION:
        if (!transient)
            break;
    case FSM_HDD_MALFUNCTION:
        ret = 3;
        break;
    case FSM_INIT:
        ret = 4;
        break;
    }
    return ret;
}

unsigned fsmConditionsToClient(unsigned cond)
{
    unsigned ret = 0;

    if (cond & 4) {
        ret = cond & 1;
        if (cond & 2)
            ret |= 2;
    }
    if (cond & 0x20) {
        if (cond & 8)
            ret |= 4;
        if (cond & 0x10)
            ret |= 8;
    }
    if (cond & COND_TEMP_GRADIENT)
        ret |= 0x10;
    if (cond & COND_SMART_FAILING)
        ret |= 0x80;
    if (cond & COND_SMART_MISSING)
        ret |= 0x20;
    if (cond & COND_SMART_MISSING_MANY)
        ret |= 0x40;
    if (cond & COND_OPEN_FAILED)
        ret |= 0x100;
    if (cond & COND_POLL_FAILED)
        ret |= 0x200;
    if (cond & COND_SMART_FAILED)
        ret |= 0x400;
    if (cond & COND_DETACH_ACTIVE)
        ret |= 0x800;
    if (cond & COND_CHECK_RUNNING)
        ret |= 0x1000;
    if (cond & COND_CHECK_FAILED)
        ret |= 0x2000;
    if (cond & COND_DEBUG)
        ret |= 0x4000;
    return ret;
}

int fsmStateFromClient(unsigned state)
{
    int ret = 0;

    switch (state) {
    case 0:
        ret = FSM_ATTACHED;
        break;
    case 1:
        ret = FSM_DETACHED;
        break;
    case 2:
        ret = FSM_IDLE;
        break;
    case 3:
        ret = FSM_HDD_MALFUNCTION;
        break;
    }
    return ret;
}

const char *hddMgrFsmStateName(int state)
{
    const char *name = NULL;
    int i = 0;

    do {
        if (fsmStateNames[i].state == state) {
            name = fsmStateNames[i].name;
            break;
        }
        i++;
    } while (fsmStateNames[i].state != 0);
    if (fsmStateNames[i].state == 0)
        name = fsmStateNames[i].name;
    return name;
}

int hddMgrFsmStateFromName(const char *name)
{
    int state = 0;
    int i;

    if (name == NULL || *name == 0)
        return 0;
    i = 0;
    do {
        if (strncmp(fsmStateNames[i].name, name, strlen(fsmStateNames[i].name)) == 0) {
            state = fsmStateNames[i].state;
            break;
        }
        i++;
    } while (fsmStateNames[i].state != 0);
    return state;
}

unsigned fsmCheckSmart(int unused, smart_info_t *info, int *failed)
{
    int failing;
    int ret;

    if (info == NULL || failed == NULL)
        return COND_DIAG_UNAVAILABLE;
    *failed = 0;
    ret = smartReadInfo(&hddMgrEide, info);
    if (ret < 0) {
        if (ret < -2)
            *failed = 1;
        return COND_DIAG_UNAVAILABLE;
    }
    ret = smartCheckLimits(info, &failing);
    if (ret == 0)
        ret = 0;
    else if (ret == 1)
        ret = COND_SMART_MISSING;
    else
        ret = COND_SMART_MISSING_MANY;
    if (failing != 0)
        ret |= COND_SMART_FAILING;
    return ret;
}

int fsmPollSmart(unsigned flags, fsm_t *fsm, unsigned *cond)
{
    int ret = 0;
    int failed;
    unsigned c;

    if (fsm == NULL)
        return -1;
    if (fsmTimerExpired(fsm, TIMER_DIAGNOSTICS) || (flags & 1)) {
        c = fsmCheckSmart(flags, fsm->smart, &failed);
        if (failed == 0)
            fsm->commCond &= ~COND_SMART_FAILED;
        else
            fsm->commCond |= COND_SMART_FAILED;
        if (c & COND_DIAG_UNAVAILABLE) {
            fsmTimerSet(fsm, TIMER_DIAGNOSTICS, 2);
            hddMgrLogError(0, "Can't get diagnostics conditions.");
            return -1;
        }
        fsmTimerSet(fsm, TIMER_DIAGNOSTICS, hddMgrCfg.diagPollInterval);
        ret = 1;
        fsm->diagCond = c;
    }
    if (cond != NULL)
        *cond = fsm->diagCond;
    return ret;
}

int hddMgrFsmSetEvent(void *arg, unsigned *ratio)
{
    fsm_t *fsm = arg;
    char buf[8];
    unsigned char spinning;
    unsigned char old;
    unsigned value;
    unsigned i;

    if (fsm == NULL)
        return EINVAL;
    spinning = fsm->powerMode != EIDE_PMODE_STANDBY;
    if (fsm->spins.flags & HISTORY_FILLED) {
        old = fsm->spins.values[fsm->spins.index];
        fsm->spins.values[fsm->spins.index++] = spinning;
        if (fsm->spins.index >= fsm->spins.size)
            fsm->spins.index = 0;
        fsm->spins.sum = fsm->spins.sum - old + spinning;
        if (fsm->spins.index == 1) {
            value = fsm->spins.sum * 1000 / fsm->spins.size;
            fsm->spins.ratio = value;
            if (ratio != NULL)
                *ratio = value;
            if (value >= 1000) {
                hddMgrLogInfo(4, "%s: 1.0", spinRatio);
            } else {
                i = value > 99 ? 0 : value > 9 ? 1 : 2;
                strcpy(buf, "0000");
                sprintf(buf + i, "%u", value);
                hddMgrLogInfo(4, "%s: 0.%s", spinRatio, buf);
            }
        }
    } else if (fsm->spins.flags & HISTORY_VALID) {
        i = fsm->spins.index;
        if (i < fsm->spins.size) {
            fsm->spins.values[i] = spinning;
            i++;
            fsm->spins.sum += spinning;
            if (i >= fsm->spins.size) {
                i = 0;
                fsm->spins.flags |= HISTORY_FILLED;
            }
        } else {
            i = 0;
        }
        fsm->spins.index = i;
    }
    return EOK;
}

unsigned fsmGetTemperature(fsm_t *fsm, int *temp)
{
    int value;

    if (fsm == NULL)
        return -1;
    if (fsm->commCond & COND_POLL_FAILED)
        return COND_TEMP_UNAVAILABLE;
    if (fsm->debugMode) {
        if (hddMgrTraceLevel > 3)
            hddMgrLogInfo(3, "Simulated EIDE temperature: %d [in 0.1C degree].", temp != NULL ? *temp : 0);
        return 0;
    }
    if (eideGetTemperature(&hddMgrEide, &value) != EOK)
        return COND_TEMP_UNAVAILABLE;
    if (hddMgrTraceLevel > 3)
        hddMgrLogInfo(3, "Retrieved EIDE temperature: %d [in 0.1C degree].", value);
    if (value < -500 || value > 1000)
        hddMgrLogWarning(0, "getTemperature : ignored invalid temperature of %d [in 0.1C degree].", value);
    else if (temp != NULL)
        *temp = value;
    return COND_TEMP_POLLED;
}

unsigned fsmUpdateGradient(fsm_t *fsm, int temp, int *gradient)
{
    unsigned ret;
    int old;
    unsigned i;

    if (fsm == NULL)
        return COND_TEMP_UNAVAILABLE;
    ret = 0;
    if (fsm->temps.flags & HISTORY_FILLED) {
        old = fsm->temps.values[fsm->temps.index];
        fsm->temps.values[fsm->temps.index++] = temp;
        if (fsm->temps.index >= fsm->temps.size)
            fsm->temps.index = 0;
        temp -= old;
        fsm->temps.gradient = temp;
        if (gradient != NULL)
            *gradient = temp;
        temp = abs(temp);
        if (temp > hddMgrCfg.tempGradThreshold)
            ret = COND_TEMP_GRADIENT;
    } else if (fsm->temps.flags & HISTORY_VALID) {
        if (fsm->conditions & COND_TEMP_POLLED) {
            for (i = 0; i < fsm->temps.size; i++)
                fsm->temps.values[i] = temp;
            fsm->temps.gradient = temp;
            fsm->temps.flags |= HISTORY_FILLED;
        }
    }
    return ret;
}

unsigned fsmGetHeight(fsm_t *fsm, int *height, int *loaded)
{
    unsigned ret = 0;
    int isLoaded = 0;
    int left;

    if (fsm == NULL)
        return -1;
    switch (fsm->heightValid) {
    default:
        if (fsmTimerExpired(fsm, TIMER_HEIGHT)) {
            fsmTimerSet(fsm, TIMER_HEIGHT, hddMgrCfg.heightLoadTimeout);
            hddMgrLogError(0, "Height loading interval timed out.");
            fsm->heightValid = 2;
            ret = COND_HEIGHT_UNAVAILABLE;
        } else {
            fsmTimerGet(fsm, TIMER_HEIGHT, &left);
            if (left == 0)
                fsmTimerSet(fsm, TIMER_HEIGHT, hddMgrCfg.heightLoadTimeout);
        }
        break;
    case 1:
        fsmTimerSet(fsm, TIMER_HEIGHT, hddMgrCfg.heightLoadTimeout);
        if (height != NULL) {
            isLoaded = 1;
            if (fsm->loadedHeight < -1000 || fsm->loadedHeight > 6000)
                hddMgrLogWarning(0, "getHeight : ignored invalid height of %d m", fsm->loadedHeight);
            else
                *height = fsm->loadedHeight;
            fsm->heightValid = 0;
        }
        ret = COND_HEIGHT_LOADED;
        break;
    case 2:
        if (fsmTimerExpired(fsm, TIMER_HEIGHT)) {
            fsmTimerSet(fsm, TIMER_HEIGHT, hddMgrCfg.heightLoadTimeout);
            hddMgrLogError(0, "Height loading interval timed out.");
        }
        ret = COND_HEIGHT_UNAVAILABLE;
        break;
    }
    if (loaded != NULL)
        *loaded = isLoaded;
    return ret;
}

int fsmCheckLimits(fsm_t *fsm, unsigned flags)
{
    unsigned cond;
    int temp;
    int height;
    int limit;

    if (fsm == NULL)
        return 0;
    cond = 0;
    if (flags & 2) {
        height = fsm->height;
        if (height > hddMgrCfg.maxHeight)
            cond = 0x30;
        else if (height > hddMgrCfg.maxHeight - hddMgrCfg.marginHeight)
            cond = 0x10;
        if (height < hddMgrCfg.minHeight)
            cond |= 0x28;
        else if (height < hddMgrCfg.minHeight + hddMgrCfg.marginHeight)
            cond |= 8;
        fsm->heightCond &= ~COND_HEIGHT_MASK;
        fsm->heightCond |= cond;
    }
    cond = 0;
    if (flags & 1) {
        temp = fsm->temp / 10;
        if (temp > hddMgrCfg.maxTemp)
            cond = 6;
        else if (temp > hddMgrCfg.maxTemp - hddMgrCfg.marginTemp)
            cond = 2;
        if (temp < hddMgrCfg.minTemp)
            cond |= 5;
        else if (temp < hddMgrCfg.minTemp + hddMgrCfg.marginTemp)
            cond |= 1;
        fsm->tempCond &= ~(COND_TEMP_MASK | COND_TEMP_GRADIENT);
        cond += fsmUpdateGradient(fsm, fsm->temp, &fsm->tempGradient);
        fsm->tempCond |= cond;
    }
    if (flags & 3) {
        if (hddMgrCfg.flags & 4) {
            height = fsm->height;
            if (height >= hddMgrCfg.slope1Height && height <= hddMgrCfg.maxHeight) {
                limit = hddMgrCfg.slope1Num * height / hddMgrCfg.slope1Den + hddMgrCfg.slope1Offset;
                if (fsm->temp / 10 > limit) {
                    fsm->heightCond |= 0x30;
                    fsm->tempCond |= 6;
                }
            }
        }
        if (hddMgrCfg.flags & 8) {
            if (fsm->height >= hddMgrCfg.slope1Height && fsm->height <= hddMgrCfg.maxHeight - hddMgrCfg.marginHeight) {
                limit = hddMgrCfg.slope2Num * fsm->height / hddMgrCfg.slope2Den + hddMgrCfg.slope2Offset;
                if (fsm->temp / 10 > limit) {
                    fsm->heightCond |= 0x10;
                    fsm->tempCond |= 2;
                }
            }
        }
    }
    fsm->heightFiltered = (fsm->heightFiltered & COND_HEIGHT_MASK) | (fsm->heightCond & ~COND_HEIGHT_MASK);
    fsm->tempFiltered = (fsm->tempFiltered & COND_TEMP_MASK) | (fsm->tempCond & ~COND_TEMP_MASK);
    cond = fsm->heightCond & COND_HEIGHT_MASK;
    if (cond != (fsm->heightFiltered & COND_HEIGHT_MASK)) {
        if (cond != fsm->heightPending) {
            fsm->heightTime = getTimestamp();
            fsm->heightPending = cond;
        } else if (getTimestamp() - fsm->heightTime >= hddMgrCfg.heightDetachDelay) {
            fsm->heightFiltered = (fsm->heightFiltered & ~COND_HEIGHT_MASK) | cond;
        }
    }
    cond = fsm->tempCond & COND_TEMP_MASK;
    if (flags & 8) {
        fsm->tempFiltered = (fsm->tempFiltered & ~COND_TEMP_MASK) | cond;
        fsm->tempTime = getTimestamp();
        fsm->tempPending = cond;
    } else if (cond != (fsm->tempFiltered & COND_TEMP_MASK)) {
        if (cond != fsm->tempPending) {
            fsm->tempTime = getTimestamp();
            fsm->tempPending = cond;
        } else if (getTimestamp() - fsm->tempTime >= hddMgrCfg.tempDetachDelay) {
            fsm->tempFiltered = (fsm->tempFiltered & ~COND_TEMP_MASK) | cond;
        }
    }
    return 1;
}

unsigned fsmPollConditions(unsigned flags, fsm_t *fsm)
{
    unsigned ret = 0;
    unsigned cond;
    int loaded;

    if (fsm == NULL)
        return -1;
    cond = fsmGetHeight(fsm, &fsm->height, &loaded);
    fsm->heightCond &= ~COND_HEIGHT_UNAVAILABLE;
    fsm->heightCond |= cond;
    if ((flags & 2) || loaded)
        ret = 2;
    if (cond & COND_HEIGHT_UNAVAILABLE) {
        if (fsmHeightErrors == 0) {
            hddMgrLogError(0, "Can't get Height conditions.");
            fsmHeightErrors++;
        }
    } else if (loaded) {
        ret |= 2;
        if (fsmHeightErrors) {
            hddMgrLogError(0, "Height conditions renewed.");
            fsmHeightErrors = 0;
        }
    }
    if (fsmTimerExpired(fsm, TIMER_TEMPERATURE) || (flags & 2)) {
        ret |= 1 | (flags & 8);
        cond = fsmGetTemperature(fsm, &fsm->temp);
        fsm->tempCond &= ~COND_TEMP_UNAVAILABLE;
        fsm->tempCond |= cond;
        if (cond & COND_TEMP_UNAVAILABLE) {
            fsmTimerSet(fsm, TIMER_TEMPERATURE, 1);
            if (fsmTempErrors == 0) {
                hddMgrLogError(0, "Can't get Temperature conditions.");
                fsmTempErrors++;
            }
        } else {
            if (fsmTempErrors) {
                hddMgrLogError(0, "Temperature conditions renewed.");
                fsmTempErrors = 0;
            }
            fsmTimerSet(fsm, TIMER_TEMPERATURE, hddMgrCfg.tempPollInterval);
        }
    }
    loaded = fsmCheckLimits(fsm, ret);
    return ret;
}

void fsmReportDetach(unsigned cond, int temp, int height)
{
    char none[4];
    const char *tempText;
    const char *heightText;

    none[0] = 0;
    heightText = tempText = none;
    if (cond & 4)
        tempText = cond & 1 ? "UnderTemperature" : "OverTemperature";
    if (cond & 0x20)
        heightText = cond & 8 ? "UnderHeight" : "OverHeight";
    hddMgrLogWarning(
        0, "DETACHED recommended due to: %s %s condition(s). temp: %d [in 0.1C degrees], height: %d [in meters].",
        tempText, heightText, temp, height);
}

int fsmStorePersistency(fsm_t *fsm, hddmgr_persistency_t *data)
{
    int ret = EOK;

    if (fsm == NULL || data == NULL)
        return EINVAL;
    data->height = fsm->height;
    data->temperature = fsm->temp;
    data->timestamp = fsm->timestamp;
    data->request = fsm->detachCond != 0;
    if (fsm->debugMode == 0)
        data->debugMode = 0;
    ret = persistencyStore(hddMgrCfg.persistencyPath, data);
    hddMgrLogInfo(0, "Persistency is stored [ h: %d, t: %d, boot: %s, debug: %s ] with: <%s> ", data->height,
                  data->temperature, data->request == 1 ? "w/o HDD" : "Normal", hddMgrFsmStateName(data->debugMode),
                  strerror(ret));
    data->dirty &= ~1;
    return ret;
}

int fsmUpdateConditions(unsigned flags, fsm_t *fsm, hddmgr_persistency_t *data)
{
    int ret;
    unsigned detach;
    unsigned cond;

    if (fsm == NULL || data == NULL)
        return EINVAL;
    fsmPollConditions(flags, fsm);
    fsm->conditions &= 0x1ffffc00;
    fsm->conditions |= fsm->tempFiltered | fsm->heightFiltered | fsm->diagCond;
    if (fsm->conditions & COND_TEMP_GRADIENT) {
        if (fsmGradientReported == 0) {
            fsmGradientReported = 1;
            hddMgrLogError(0, "HDD Temperature Gradient violation occured!");
        }
    } else {
        fsmGradientReported = 0;
    }
    detach = fsm->conditions & COND_DETACH;
    fsm->conditions &= ~COND_DETACH_ACTIVE;
    cond = fsm->conditions;
    if (detach)
        cond |= COND_DETACH_ACTIVE;
    fsm->conditions = cond;
    ret = EOK;
    if (detach != fsm->detachCond && detach != 0)
        fsmReportDetach(cond, fsm->temp, fsm->height);
    if (detach != fsm->detachCond || (flags & 4) || (data->dirty & 1)) {
        fsm->detachCond = detach;
        ret = fsmStorePersistency(fsm, data);
    }
    return ret;
}

void fsmSetPersistentState(hddmgr_persistency_t *data, int state)
{
    if (data != NULL) {
        data->debugMode = state;
        data->dirty |= 1;
    }
}

unsigned fsmSetCheckCondition(unsigned state, fsm_t *fsm)
{
    if (fsm == NULL)
        return -1;
    fsm->conditions &= ~(COND_CHECK_RUNNING | COND_CHECK_FAILED);
    switch (state) {
    case 2:
    case 3:
    case 4:
    case 5:
        fsm->conditions |= COND_CHECK_RUNNING;
        break;
    case 7:
        fsm->conditions |= COND_CHECK_FAILED;
        break;
    }
    return fsm->conditions;
}
