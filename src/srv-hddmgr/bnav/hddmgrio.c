#include <atomic.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include "hddmgr.h"
#include "fsm.h"
#include "dcmd.h"

int hddMgrAttach(void) __asm__("FUN_080438a8");
int hddMgrRun(const int *signals) __asm__("FUN_080448a4");

int hddMgrLock(pthread_mutex_t *mutex)
{
    int ret;

    if ((ret = pthread_mutex_lock(mutex)) != EOK)
        hddMgrLogError(0, "Error locking mutex: %s", strerror(ret));
    return ret;
}

int hddMgrUnlock(pthread_mutex_t *mutex)
{
    int ret;

    if ((ret = pthread_mutex_unlock(mutex)) != EOK)
        hddMgrLogError(0, "Error unlocking mutex: %s", strerror(ret));
    return ret;
}

int hddMgrIoInit(hddmgr_t *mgr)
{
    int ret;

    if (mgr == NULL)
        return EFAULT;
    memset(mgr, 0, sizeof(*mgr));
    atomic_clr(&hddMgrFlags, ~0);
    mgr->ocbFuncs.nfuncs = _IOFUNC_NFUNCS;
    mgr->ocbFuncs.ocb_calloc = hddMgrOcbCalloc;
    mgr->ocbFuncs.ocb_free = hddMgrOcbFree;
    mgr->mount.funcs = &mgr->ocbFuncs;
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &mgr->connectFuncs, _RESMGR_IO_NFUNCS, &mgr->ioFuncs);
    mgr->connectFuncs.nfuncs = _RESMGR_CONNECT_NFUNCS;
    mgr->connectFuncs.open = hddMgrOpen;
    mgr->ioFuncs.nfuncs = _RESMGR_IO_NFUNCS;
    mgr->ioFuncs.read = hddMgrRead;
    mgr->ioFuncs.write = hddMgrWrite;
    mgr->ioFuncs.close_ocb = hddMgrCloseOcb;
    mgr->ioFuncs.notify = hddMgrNotify;
    mgr->ioFuncs.stat = hddMgrStat;
    mgr->ioFuncs.devctl = hddMgrDevctl;
    mgr->f4a8[0].paths = NULL;
    mgr->f4a8[0].procs = NULL;
    mgr->f4a8[0].devs = NULL;
    mgr->f4a8[0].f0 = -1;
    mgr->prefixes = NULL;
    mgr->prefixCount = 0;
    if ((ret = pthread_mutex_init(&mgr->mountptMutex, NULL)) != EOK)
        return ret;
    mgr->threadBuffKey = 0;
    mgr->threadKey2 = 0;
    memset(&mgr->resmgrAttr, 0, sizeof(mgr->resmgrAttr));
    mgr->resmgrAttr.nparts_max = 1;
    mgr->resmgrAttr.msg_max_size = 0x82c;
    if ((mgr->dpp = dispatch_create()) == NULL)
        return errno;
    if ((ret = pthread_attr_init(&mgr->threadAttr)) != EOK)
        return errno;
    if ((ret = pthread_attr_setdetachstate(&mgr->threadAttr, PTHREAD_CREATE_DETACHED)) != EOK)
        return errno;
    if ((ret = pthread_attr_setstacksize(&mgr->threadAttr, 0x10000)) != EOK)
        return errno;
    if ((ret = pthread_attr_setguardsize(&mgr->threadAttr, 0x1000)) != EOK)
        return errno;
    mgr->poolAttr.handle = mgr->dpp;
    mgr->poolAttr.context_alloc = hddMgrContextAlloc;
    mgr->poolAttr.context_free = hddMgrContextFree;
    mgr->poolAttr.block_func = hddMgrBlock;
    mgr->poolAttr.unblock_func = dispatch_unblock;
    mgr->poolAttr.handler_func = hddMgrHandler;
    mgr->poolAttr.lo_water = 1;
    mgr->poolAttr.hi_water = 2;
    mgr->poolAttr.increment = 2;
    mgr->poolAttr.maximum = 5;
    mgr->poolAttr.attr = &mgr->threadAttr;
    if ((mgr->ioPool = thread_pool_create(&mgr->poolAttr, POOL_FLAG_USE_SELF)) == NULL)
        return errno;
    mgr->accessSup = 0;
    mgr->accessAdv = 0;
    mgr->accessDef = 0;
    return EOK;
}

int hddMgrInit(void)
{
    return hddMgrIoInit(&hddMgr);
}

int hddMgrAttach(void)
{
    int ret;
    hddmgr_cfg_t *cfg = &hddMgrCfg;
    hddmgr_t *mgr = &hddMgr;
    struct itimerspec its;
    int fd;

    if ((fd = open(hddMgrCfg.path, O_RDWR)) != -1) {
        hddMgrLogError(0, "Unable to attach resmgr's own mountpoint: already exists.");
        close(fd);
        return -1;
    }
    memset(&mgr->timerEvent, 0, sizeof(mgr->timerEvent));
    if ((mgr->timerEvent.sigev_code = pulse_attach(mgr->dpp, MSG_FLAG_ALLOC_PULSE, 0, hddMgrTimerPulse, NULL)) == -1) {
        hddMgrLogError(0, "Unable to attach timer pulse.");
        return errno;
    }
    if ((mgr->timerEvent.sigev_coid = message_connect(mgr->dpp, MSG_FLAG_SIDE_CHANNEL)) == -1) {
        hddMgrLogError(0, "Unable to attach to channel.");
        return errno;
    }
    mgr->timerEvent.sigev_notify = SIGEV_PULSE;
    mgr->timerEvent.sigev_value.sival_int = 0;
    mgr->timerEvent.sigev_priority = -1;
    if ((ret = timer_create(CLOCK_REALTIME, &hddMgr.timerEvent, &mgr->timerId)) != 0) {
        hddMgrLogError(0, "Unable to create timer.");
        return errno;
    }
    its.it_value.tv_sec = 1;
    its.it_value.tv_nsec = 500000000;
    its.it_interval.tv_sec = 1;
    its.it_interval.tv_nsec = 0;
    if ((ret = timer_settime(mgr->timerId, 0, &its, NULL)) != 0) {
        hddMgrLogError(0, "Unable to set time.");
        return errno;
    }
    iofunc_attr_init(&mgr->attr.attr, S_IFNAM | 0666, NULL, NULL);
    mgr->attr.attr.mount = &mgr->mount;
    *(void **)&mgr->attr.ocbList = NULL;
    mgr->attr.path[0] = '\0';
    mgr->attr.attached = 1;
    mgr->attr.f164[0] = '\0';
    mgr->attr.id = resmgr_attach(mgr->dpp, &mgr->resmgrAttr, hddMgrCfg.path, _FTYPE_ANY,
                                                 _RESMGR_FLAG_BEFORE, &hddMgr.connectFuncs, &mgr->ioFuncs, mgr);
    mgr->resmgrId = mgr->attr.id;
    if (mgr->resmgrId == -1) {
        hddMgrLogError(0, "Unable to attach resmgr's own mountpoint. Error <%s>.", strerror(errno));
        return errno;
    }
    if ((mgr->mountId = resmgr_attach(mgr->dpp, &hddMgr.resmgrAttr, NULL, _FTYPE_MOUNT,
                                 _RESMGR_FLAG_DIR | _RESMGR_FLAG_FTYPEONLY, &hddMgr.mountConnectFuncs, NULL, mgr)) == -1) {
        hddMgrLogError(0, "Unable to attach resmgr's _FTYPE_MOUNT mountpoint. Error <%s>.", strerror(errno));
        return errno;
    }
    hddMgrFsmIface.gradientInterval = hddMgrCfg.tempPollInterval * hddMgrCfg.tempGradFactor;
    return thread_pool_start(hddMgr.ioPool);
}

void hddMgrNop(void)
{
}

int hddMgrReturnZero(void)
{
    return 0;
}

int hddMgrReturnOne(void)
{
    return 1;
}

int hddMgrRun(const int *sigs)
{
    siginfo_t info;
    struct sigaction act;
    sigset_t set;
    int ret;
    int i;

    if (sigs == NULL)
        return EINVAL;
    sigfillset(&set);
    if ((ret = pthread_sigmask(SIG_SETMASK, &set, NULL)) != EOK) {
        hddMgrLogError(0, "Error setting thread's signal mask <%s> (tid: %u).", strerror(ret), pthread_self());
        return ret;
    }
    act.sa_handler = (void (*)(int))hddMgrNop;
    i = 0;
    act.sa_flags = SA_SIGINFO;
    sigemptyset(&act.sa_mask);
    for (; *sigs != 0; sigs++, i++) {
        if (sigaction(*sigs, &act, NULL) != 0)
            hddMgrLogError(0, "Could not attach signal %d (entry %d) errno %d <%s>", *sigs, i, errno,
                           strerror(errno));
    }
    sigfillset(&set);
    ret = 0;
    do {
        while (SignalWaitinfo(&set, &info) == -1)
            ;
        switch (info.si_signo) {
        case SIGALRM:
            i = hddMgrReturnZero();
            break;
        case SIGINT:
        case SIGQUIT:
        case SIGTERM:
            i = hddMgrReturnOne();
            break;
        default:
            slogf(HB_SLOG_CODE(8), _SLOG_INFO, "Got Signal (%d)", info.si_signo);
            ret = 1;
            goto out;
        }
    } while (i == 0);
out:
    return ret;
}

THREAD_POOL_PARAM_T *hddMgrContextAlloc(THREAD_POOL_HANDLE_T *handle)
{
    sigset_t set;
    int ret;

    sigfillset(&set);
    if ((ret = pthread_sigmask(SIG_BLOCK, &set, NULL)) != EOK) {
        hddMgrLogError(0, "Error blocking signal set <%s> for thread: %u.", strerror(ret), pthread_self());
        return NULL;
    }
    return dispatch_context_alloc(handle);
}

void hddMgrContextFree(THREAD_POOL_PARAM_T *ctp)
{
    if (ctp != NULL)
        dispatch_context_free(ctp);
}

THREAD_POOL_PARAM_T *hddMgrBlock(THREAD_POOL_PARAM_T *ctp)
{
    dispatch_context_t *c;
    int done = 0;
    int err;

    if (ctp == NULL)
        return NULL;
    do {
        if ((c = dispatch_block(ctp)) == NULL) {
            if ((err = errno) != EINTR) {
                done++;
                hddMgrLogError(0, "Blocking error <%s>.", strerror(err));
            }
        } else {
            done++;
            ctp = c;
        }
    } while (!done);
    return ctp;
}

int hddMgrHandler(THREAD_POOL_PARAM_T *ctp)
{
    if (ctp != NULL)
        return dispatch_handler(ctp);
    return 0;
}

int hddMgrTimerPulse(message_context_t *ctp, int code, unsigned flags, void *handle)
{
    hddMgrFsmIface.timestamp = loadTimestamp();
    iofunc_notify_trigger(hddMgr.notify, 1, IOFUNC_NOTIFY_OBAND);
    return 0;
}

IOFUNC_OCB_T *hddMgrOcbCalloc(resmgr_context_t *ctp, IOFUNC_ATTR_T *attr)
{
    hddmgr_t *mgr;
    IOFUNC_OCB_T *ocb = NULL;

    if (attr == NULL || ctp == NULL) {
        errno = EINVAL;
        return NULL;
    }
    mgr = (hddmgr_t *)attr->attr.mount;
    if ((ocb = calloc(1, sizeof(*ocb))) != NULL) {
        ocb->hdr.attr = attr;
        ocb->f20 = NULL;
        ocb->name = NULL;
        ocb->fd = -1;
        ocb->flags = ctp->id == mgr->resmgrId;
    } else {
        errno = ENFILE;
    }
    return ocb;
}

void hddMgrOcbFree(IOFUNC_OCB_T *ocb)
{
    if (ocb == NULL) {
        errno = EINVAL;
        return;
    }
    if (ocb->fd != -1)
        close(ocb->fd);
    free(ocb->f20);
    free(ocb->name);
    free(ocb);
}

#include "io_default.c"

int hddMgrDevctlHandler(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
    dcmd_data_t *data;
    int size;
    int ret;

    if (ctp == NULL || msg == NULL || ocb == NULL)
        return ENOSYS;
    data = _DEVCTL_DATA(msg->i);
    size = 0;
    ret = ENOSYS;
    switch ((unsigned)msg->i.dcmd) {
    case DCMD_HB_HDDMGR_GETSTATE:
        if (msg->i.nbytes == sizeof(data->state)) {
            if ((ret = pthread_rwlock_rdlock(&hddMgrFsmIface.lock)) != EOK) {
                ret = ENOSYS;
                break;
            }
            memset(data, 0, sizeof(data->state));
            data->state.state = 0;
            data->state.timestamp = hddMgrFsmIface.timestamp;
            data->state.conditions = 0;
            size = sizeof(data->state);
            pthread_rwlock_unlock(&hddMgrFsmIface.lock);
        }
        break;
    case DCMD_HB_HDDMGR_GETSTATE_EXT:
        if (msg->i.nbytes == sizeof(data->stateExt)) {
            if ((ret = pthread_rwlock_rdlock(&hddMgrFsmIface.lock)) != EOK) {
                ret = ENOSYS;
                break;
            }
            memset(data, 0, sizeof(data->stateExt));
            data->stateExt.state = 0;
            data->stateExt.conditions = 0;
            data->stateExt.timestamp = hddMgrFsmIface.timestamp;
            data->stateExt.timeLeft = 0;
            data->stateExt.nextState = -1;
            data->stateExt.lastConditions = 0;
            size = sizeof(data->stateExt);
            pthread_rwlock_unlock(&hddMgrFsmIface.lock);
        }
        break;
    case DCMD_HB_HDDMGR_GETTEMP:
        if (msg->i.nbytes == sizeof(data->temp)) {
            if ((ret = pthread_rwlock_rdlock(&hddMgrFsmIface.lock)) != EOK) {
                ret = ENOSYS;
                break;
            }
            memset(data, 0, sizeof(data->temp));
            data->temp.temp = hddMgrFsmIface.temp;
            data->temp.gradient = hddMgrFsmIface.tempGradient;
            data->temp.interval = hddMgrFsmIface.gradientInterval;
            data->temp.max = hddMgrCfg.maxTemp;
            data->temp.min = hddMgrCfg.minTemp;
            data->temp.margin = hddMgrCfg.marginTemp;
            data->temp.gradientThreshold = hddMgrCfg.tempGradThreshold;
            data->temp.gradientInterval = hddMgrFsmIface.gradientInterval;
            size = sizeof(data->temp);
            pthread_rwlock_unlock(&hddMgrFsmIface.lock);
        }
        break;
    case DCMD_HB_HDDMGR_GETHEIGHT:
        if (msg->i.nbytes == sizeof(data->height)) {
            if ((ret = pthread_rwlock_rdlock(&hddMgrFsmIface.lock)) != EOK) {
                ret = ENOSYS;
                break;
            }
            memset(data, 0, sizeof(data->height));
            data->height.height = hddMgrFsmIface.height;
            data->height.max = hddMgrCfg.maxHeight;
            data->height.min = hddMgrCfg.minHeight;
            data->height.margin = hddMgrCfg.marginHeight;
            size = sizeof(data->height);
            pthread_rwlock_unlock(&hddMgrFsmIface.lock);
        }
        break;
    case DCMD_HB_HDDMGR_GETSTRATEGY:
        if (msg->i.nbytes == sizeof(data->strategy)) {
            memset(data, 0, sizeof(data->strategy));
            data->strategy.value = STRATEGY_ADVISORY;
            size = sizeof(data->strategy);
            ret = EOK;
        }
        break;
    case DCMD_HB_HDDMGR_GETDRVSTATUS:
        if (msg->i.nbytes == sizeof(data->driveStatus)) {
            if ((ret = pthread_rwlock_rdlock(&hddMgrFsmIface.lock)) != EOK) {
                ret = ENOSYS;
                break;
            }
            memset(data, 0, sizeof(data->driveStatus));
            data->driveStatus.failing = 0;
            data->driveStatus.alarms = 0;
            data->driveStatus.timestamp = hddMgrFsmIface.timestamp;
            size = sizeof(data->driveStatus);
            pthread_rwlock_unlock(&hddMgrFsmIface.lock);
        }
        break;
    case DCMD_HB_HDDMGR_GETDRVPARAMS:
        if (msg->i.nbytes == sizeof(data->driveParams)) {
            if ((ret = pthread_rwlock_rdlock(&hddMgrFsmIface.lock)) != EOK) {
                ret = ENOSYS;
                break;
            }
            memset(data, 0, sizeof(data->driveParams));
            data->driveParams.timestamp = hddMgrFsmIface.timestamp;
            size = sizeof(data->driveParams);
            pthread_rwlock_unlock(&hddMgrFsmIface.lock);
        }
        break;
    case DCMD_HB_HDDMGR_GETDRVSETTINGS:
        if (msg->i.nbytes == sizeof(data->driveSettings)) {
            memset(data, 0, sizeof(data->driveSettings));
            data->driveSettings.mask = 0xd80;
            size = sizeof(data->driveSettings);
            ret = EOK;
        }
        break;
    case DCMD_HB_HDDMGR_SETHEIGHT:
        if (msg->i.nbytes == sizeof(data->setHeight)) {
            if ((ret = pthread_rwlock_wrlock(&hddMgrFsmIface.lock)) != EOK) {
                ret = ENOSYS;
                break;
            }
            hddMgrFsmIface.height = data->setHeight.value;
            pthread_rwlock_unlock(&hddMgrFsmIface.lock);
        }
        break;
    case DCMD_HB_HDDMGR_GETENVIRONMENT:
        if (msg->i.nbytes == sizeof(data->environment)) {
            if ((ret = pthread_rwlock_rdlock(&hddMgrFsmIface.lock)) != EOK) {
                ret = ENOSYS;
                break;
            }
            memset(data, 0, sizeof(data->environment));
            data->environment.temp = hddMgrFsmIface.temp;
            data->environment.gradient = hddMgrFsmIface.tempGradient;
            data->environment.interval = hddMgrFsmIface.gradientInterval;
            data->environment.height = hddMgrFsmIface.height;
            size = sizeof(data->environment);
            pthread_rwlock_unlock(&hddMgrFsmIface.lock);
        }
        break;
    case DCMD_HB_HDDMGR_GETPATHSTRATEGY:
        if (msg->i.nbytes == sizeof(data->path)) {
            data->path.value = STRATEGY_ADVISORY;
            size = sizeof(data->path);
            ret = EOK;
        }
        break;
    case DCMD_HB_HDDMGR_SETPATHSTRATEGY:
        if (msg->i.nbytes == sizeof(data->path)) {
            size = sizeof(data->path);
            ret = EOK;
        }
        break;
    case DCMD_HB_HDDMGR_GETDRIVEIDENTITY:
        if (msg->i.nbytes == sizeof(data->identity)) {
            memset(data, 0, sizeof(data->identity));
            strncpy(data->identity.model, "none", 41);
            strncpy(data->identity.serial, "none", 21);
            strncpy(data->identity.firmware, "none", 9);
            size = sizeof(data->identity);
            ret = EOK;
        }
        break;
    case DCMD_HB_HDDMGR_GETTIMINGSETTINGS:
        if (msg->i.nbytes == sizeof(data->timing)) {
            memset(data, 0, sizeof(data->timing));
            data->timing.tempDetachDelay = hddMgrCfg.tempDetachDelay;
            data->timing.heightDetachDelay = hddMgrCfg.heightDetachDelay;
            data->timing.diagDetachDelay = hddMgrCfg.diagDetachDelay;
            data->timing.idleInitDelay = hddMgrCfg.idleInitDelay;
            data->timing.idleDelay = hddMgrCfg.idleDelay;
            data->timing.activeDelay = hddMgrCfg.activeDelay;
            size = sizeof(data->timing);
            ret = EOK;
        }
        break;
    case DCMD_HB_HDDMGR_SETSTATE:
        if (msg->i.nbytes == sizeof(data->setState)) {
            ret = EOK;
        }
        break;
    case DCMD_HB_HDDMGR_GETPATHINSCOPE:
        if (msg->i.nbytes == sizeof(data->path)) {
            data->path.value = 0;
            size = sizeof(data->path);
            ret = EOK;
        }
        break;
    case DCMD_HB_HDDMGR_GETDRIVESTATUS:
        if (msg->i.nbytes == sizeof(data->powerMode)) {
            memset(data, 0, sizeof(data->powerMode));
            data->powerMode.value = 0;
            size = sizeof(data->powerMode);
            ret = EOK;
        }
        break;
    case DCMD_HB_HDDMGR_GETDRIVEREADY:
        if (msg->i.nbytes == sizeof(data->ready)) {
            memset(data, 0, sizeof(data->ready));
            data->ready.value = 0;
            size = sizeof(data->ready);
            ret = EOK;
        }
        break;
    case DCMD_HB_HDDMGR_GETSMARTTHRESHOLDS:
        if (msg->i.nbytes == sizeof(data->sector)) {
            memset(data, 0, sizeof(data->sector));
            ret = EIO;
        }
        break;
    case DCMD_HB_HDDMGR_GETSMARTDATA:
        if (msg->i.nbytes == sizeof(data->sector)) {
            memset(data, 0, sizeof(data->sector));
            ret = EIO;
        }
        break;
    case DCMD_HB_HDDMGR_GETSMARTLOG:
        if (msg->i.nbytes == sizeof(data->smartLog)) {
            memset(data, 0, sizeof(data->smartLog));
            ret = EIO;
        }
        break;
    case DCMD_HB_HDDMGR_EXECUTEDIAGNOSTICS:
        if (msg->i.nbytes == sizeof(data->diagnostics)) {
            memset(data, 0, sizeof(data->diagnostics));
            ret = EIO;
        }
        break;
    case DCMD_HB_HDDMGR_LOADBITMAPS:
        if (msg->i.nbytes == sizeof(data->request)) {
            ret = EOK;
        }
        break;
    case DCMD_HB_HDDMGR_TRIGGERDISKCHECK:
        if (msg->i.nbytes == sizeof(data->request)) {
            ret = EOK;
        }
        break;
    case DCMD_HB_HDDMGR_GETPATHMOUNTINFO:
        if (msg->i.nbytes == sizeof(data->path)) {
            ret = EIO;
        }
        break;
    case DCMD_HB_HDDMGR_SETPATHMOUNTMODE:
        if (msg->i.nbytes == sizeof(data->path)) {
            ret = EIO;
        }
        break;
    case DCMD_HB_HDDMGR_SETDEBUGMODE:
        ret = EINVAL;
        break;
    case DCMD_HB_HDDMGR_SETDEBUGSTATE:
        ret = EINVAL;
        break;
    case DCMD_HB_HDDMGR_DEBUGECHO:
        ret = EINVAL;
        break;
    case DCMD_HB_HDDMGR_SETDEBUGTEMP:
        ret = EINVAL;
        break;
    default:
        ret = _RESMGR_DEFAULT;
        break;
    }
    if (ret != EOK)
        return ret;
    msg->o.nbytes = size;
    return _RESMGR_PTR(ctp, msg, size + sizeof(msg->o));
}

int hddMgrDevctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
    int ret;

    if (ctp == NULL || msg == NULL || ocb == NULL)
        return ENOSYS;
    if ((ret = iofunc_devctl_default(ctp, msg, &ocb->hdr)) != _RESMGR_DEFAULT)
        return ret;
    return hddMgrDevctlHandler(ctp, msg, ocb);
}
