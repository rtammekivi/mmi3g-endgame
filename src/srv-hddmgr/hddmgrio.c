#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <pthread.h>
#include <atomic.h>
#include <assert.h>
#include <fcntl.h>
#include <devctl.h>
#include <dirent.h>
#include <signal.h>
#include <stdio.h>
#include <stdarg.h>
#include <sys/slog.h>
#include <limits.h>
#include <sys/netmgr.h>
#include <sys/procfs.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include "hddmgr.h"
#include "fsm.h"
#include "dcmd.h"

int hddMgrConfigure(int argc, char *argv[]) __asm__("FUN_08050444");
int hddMgrAttach(void) __asm__("FUN_080438a8");
int hddMgrRun(void *fsm) __asm__("FUN_080448a4");
extern char hddMgrFsm[] __asm__("d_08056860");

int main(int argc, char *argv[])
{
    int ret = 1;
    const char *how;

    hddMgrLogWarning(0, "Starting srv-hddmgr [ver. %u.%u.%u]. pid: %u", 1, 0, 24, getpid());
    loadTimestamp();
    if (hddMgrInit() == 0 && hddMgrConfigure(argc, argv) == 0 && hddMgrAttach() == 0 &&
        (ret = hddMgrRun(hddMgrFsm)) != 1)
        how = "normally";
    else
        how = "ABNORMALLY";
    hddMgrLogError(0, "srv-hddmgr terminated %s , pid: %u.", how, getpid());
    return ret;
}

void hddMgrEndProcess(int status)
{
    slogf(HB_SLOG_CODE(2), _SLOG_INFO, "process terminated PID=%x", getpid());
    exit(status);
}

static const char *const noName = "\0";

int hddMgrLockMountpt(hddmgr_t *mgr)
{
    int ret;
    int tries = 0;

    if (mgr == NULL)
        return -1;
    while ((ret = pthread_mutex_lock(&mgr->mountptMutex)) != EOK) {
        tries++;
        if (ret != ETIMEDOUT)
            break;
        if (tries > 2)
            break;
    }
    if (ret != EOK)
        hddMgrLogError(0, "Error locking mutex (Mountpt): %s", strerror(ret));
    return ret;
}

int hddMgrUnlockMountpt(hddmgr_t *mgr)
{
    int ret;

    if (mgr == NULL)
        return -1;
    if ((ret = pthread_mutex_unlock(&mgr->mountptMutex)) != EOK)
        hddMgrLogError(0, "Error unlocking mutex (Mountpt): %s", strerror(ret));
    return ret;
}

int hddMgrLockHandlers(hddmgr_t *mgr)
{
    int ret;
    int tries = 0;

    if (mgr == NULL)
        return -1;
    while ((ret = pthread_mutex_lock(&mgr->handlersMutex)) != EOK) {
        tries++;
        if (ret != ETIMEDOUT)
            break;
        if (tries > 2)
            break;
    }
    if (ret != EOK)
        hddMgrLogError(0, "Error locking mutex (Handlers): %s", strerror(ret));
    return ret;
}

int hddMgrUnlockHandlers(hddmgr_t *mgr)
{
    int ret;

    if (mgr == NULL)
        return -1;
    if ((ret = pthread_mutex_unlock(&mgr->handlersMutex)) != EOK)
        hddMgrLogError(0, "Error unlocking mutex (Handlers): %s", strerror(ret));
    return ret;
}

void hddMgrThreadBuffDestroy(void *buf)
{
    free(buf);
    if (pthread_setspecific(hddMgr.threadBuffKey, NULL) != EOK)
        hddMgrLogError(0, "Failed to set thread_buff_ptr_key to NULL for thread #%d.", pthread_self());
}

extern volatile unsigned hddMgrFlags __asm__("d_08057080");
extern char hddMgrQueue[] __asm__("d_08056e30");

int hddMgrIoInit(hddmgr_t *mgr) __asm__("FUN_08043454");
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
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &mgr->mountConnectFuncs, _RESMGR_IO_NFUNCS, &mgr->mountIoFuncs);
    mgr->mountConnectFuncs.nfuncs = _RESMGR_CONNECT_NFUNCS;
    mgr->mountConnectFuncs.open = hddMgrMountOpen;
    mgr->mountConnectFuncs.unlink = hddMgrMountUnlink;
    mgr->mountConnectFuncs.rename = hddMgrMountRename;
    mgr->mountConnectFuncs.mknod = hddMgrMountMknod;
    mgr->mountConnectFuncs.readlink = hddMgrMountReadlink;
    mgr->mountConnectFuncs.link = hddMgrMountLink;
    mgr->mountConnectFuncs.unblock = hddMgrMountConnectUnblock;
    mgr->mountConnectFuncs.mount = hddMgrMountMount;
    mgr->mountIoFuncs.nfuncs = _RESMGR_IO_NFUNCS;
    mgr->mountIoFuncs.read = hddMgrMountRead;
    mgr->mountIoFuncs.write = hddMgrMountWrite;
    mgr->mountIoFuncs.close_ocb = hddMgrMountCloseOcb;
    mgr->mountIoFuncs.stat = hddMgrMountStat;
    mgr->mountIoFuncs.notify = hddMgrMountNotify;
    mgr->mountIoFuncs.devctl = hddMgrMountDevctl;
    mgr->mountIoFuncs.unblock = hddMgrMountUnblock;
    mgr->mountIoFuncs.pathconf = hddMgrMountPathconf;
    mgr->mountIoFuncs.lseek = hddMgrMountLseek;
    mgr->mountIoFuncs.chmod = hddMgrMountChmod;
    mgr->mountIoFuncs.chown = hddMgrMountChown;
    mgr->mountIoFuncs.utime = hddMgrMountUtime;
    mgr->mountIoFuncs.openfd = hddMgrMountOpenfd;
    mgr->mountIoFuncs.fdinfo = hddMgrMountFdinfo;
    mgr->mountIoFuncs.lock = hddMgrMountLock;
    mgr->mountIoFuncs.space = hddMgrMountSpace;
    mgr->mountIoFuncs.mmap = hddMgrMountMmap;
    mgr->mountIoFuncs.msg = hddMgrMountMsg;
    mgr->mountIoFuncs.dup = hddMgrMountDup;
    mgr->mountIoFuncs.close_dup = hddMgrMountCloseDup;
    mgr->mountIoFuncs.lock_ocb = hddMgrMountLockOcb;
    mgr->mountIoFuncs.unlock_ocb = hddMgrMountUnlockOcb;
    mgr->mountIoFuncs.sync = hddMgrMountSync;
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
    mgr->ioFuncs.unblock = hddMgrUnblock;
    mgr->fcf0 = 0;
    mgr->f4a8[0].paths = 0;
    mgr->f4a8[0].procs = NULL;
    mgr->f4a8[0].parts = 0;
    mgr->f4a8[0].devs = NULL;
    mgr->f4a8[0].f0 = -1;
    mgr->prefixes = 0;
    mgr->prefixCount = 0;
    if ((ret = pthread_mutex_init(&mgr->mountptMutex, NULL)) != EOK)
        return ret;
    if ((ret = pthread_mutex_init(&mgr->handlersMutex, NULL)) != EOK)
        return ret;
    if ((ret = pthread_key_create(&mgr->threadBuffKey, hddMgrThreadBuffDestroy)) != EOK)
        return ret;
    if ((ret = pthread_key_create(&mgr->threadKey2, NULL)) != EOK)
        return ret;
    memset(&mgr->resmgrAttr, 0, sizeof(mgr->resmgrAttr));
    mgr->resmgrAttr.nparts_max = 1;
    mgr->resmgrAttr.msg_max_size = 0x82c;
    if ((ret = hddMgrQueueInit(hddMgrQueue, 0x200, 0, 500000000)) != EOK)
        return ret;
    if ((mgr->dpp = dispatch_create()) == NULL)
        return errno;
    if (pthread_attr_init(&mgr->threadAttr) != EOK)
        return errno;
    if (pthread_attr_setdetachstate(&mgr->threadAttr, PTHREAD_CREATE_DETACHED) != EOK)
        return errno;
    if (pthread_attr_setstacksize(&mgr->threadAttr, 0x10000) != EOK)
        return errno;
    if ((ret = pthread_attr_setguardsize(&mgr->threadAttr, 0x1000)) != EOK)
        return errno;
    mgr->poolAttr.handle = mgr->dpp;
    mgr->poolAttr.context_alloc = hddMgrContextAlloc;
    mgr->poolAttr.context_free = hddMgrContextFree;
    mgr->poolAttr.block_func = hddMgrBlock;
    mgr->poolAttr.unblock_func = dispatch_unblock;
    mgr->poolAttr.handler_func = hddMgrHandler;
    mgr->poolAttr.lo_water = 2;
    mgr->poolAttr.hi_water = 5;
    mgr->poolAttr.increment = 2;
    mgr->poolAttr.maximum = 10;
    mgr->poolAttr.attr = &mgr->threadAttr;
    if ((mgr->pool = thread_pool_create(&mgr->poolAttr, 0)) == NULL)
        return errno;
    mgr->poolAttr.handle = mgr->dpp;
    mgr->poolAttr.context_alloc = hddMgrIoContextAlloc;
    mgr->poolAttr.attr = &mgr->threadAttr;
    mgr->poolAttr.context_free = hddMgrIoContextFree;
    mgr->poolAttr.block_func = hddMgrIoBlock;
    mgr->poolAttr.unblock_func = dispatch_unblock;
    mgr->poolAttr.handler_func = hddMgrIoHandler;
    mgr->poolAttr.lo_water = 2;
    mgr->poolAttr.hi_water = 5;
    mgr->poolAttr.increment = 2;
    mgr->poolAttr.maximum = 10;
    if ((mgr->ioPool = thread_pool_create(&mgr->poolAttr, 0)) == NULL)
        return errno;
    mgr->accessSup = ret;
    mgr->accessAdv = ret;
    mgr->accessDef = ret;
    return EOK;
}
int hddMgrInit(void)
{
    return hddMgrIoInit(&hddMgr);
}

extern fsm_t hddMgrFsmState __asm__("d_0805691c");
extern char hddMgrFsmTable[] __asm__("d_08056b84");
extern char hddMgrEventQueue[] __asm__("d_08056e64");

int hddMgrAttach(void)
{
    hddmgr_t *mgr = &hddMgr;
    int fd;
    int ret;
    int errorLock;
    unsigned flags;
    struct itimerspec its;
    union {
        struct {
            int disable;
            int pad[3];
        } set;
        struct {
            int f0;
            int f4;
            int pad[5];
        } state;
    } req;

    fd = open(hddMgrCfg.path, O_RDWR);
    if (hddMgrEnable > 1) {
        if (fd != -1) {
            hddMgrLogError(0, "Unable to attach resmgr's own mountpoint: already exists.");
            close(fd);
            return 1;
        }
    } else if (fd != -1) {
        req.set.disable = hddMgrEnable == 0;
        if ((ret = devctl(fd, __DIOT(_DCMD_MISC, 0xd0, req.set), &req, sizeof(req.set), NULL)) != EOK) {
            hddMgrLogError(0, "Unable to set the hddmgr requested state.");
            close(fd);
            return 1;
        }
        req.state.f0 = 0;
        req.state.f4 = 0;
        if ((ret = devctl(fd, __DIOT(_DCMD_MISC, 0xd1, req.state), &req, sizeof(req.state), NULL)) != EOK) {
            hddMgrLogError(0, "Unable to set the hddmgr requested state.");
            close(fd);
            return 1;
        }
        hddMgrLogInfo(0, "The srv-hddmgr is < %s >", hddMgrEnable ? "Enabled" : "Disabled");
        close(fd);
        return -1;
    } else {
        hddMgrLogInfo(0, "The srv-hddmgr < %s > is requested", hddMgrEnable ? "Enabling" : "Disabling");
    }
    errorLock = hddMgrLockMountpt(&hddMgr);
#line 554 "Q:\\\\platform\\qnxapp\\collect\\srv-hddmgr\\src\\common\\private\\hddmgrio.c"
    assert(!errorLock);
    flags = hddMgrCfg.flags;
    if (flags & 2)
        mgr->fce0 |= 1;
    if (flags & 16)
        mgr->fce0 |= 2;
    if (flags & 32)
        mgr->fce0 |= 4;
    errorLock = hddMgrUnlockMountpt(&hddMgr);
#line 568
    assert(!errorLock);
    if ((ret = hddMgrFsmInit(&hddMgrFsmState, hddMgrFsmTable)) != EOK) {
        hddMgrLogError(0, "Error <%s> initializing FSM.", strerror(ret));
        return 1;
    }
    iofunc_attr_init(&mgr->attr.attr, S_IFNAM | 0666, NULL, NULL);
    mgr->attr.attr.mount = &mgr->mount;
    mgr->attr.ocbList = NULL;
    *mgr->attr.path = '\0';
    mgr->attr.attached = 1;
    *mgr->attr.f164 = '\0';
    mgr->resmgrId = mgr->attr.id = resmgr_attach(mgr->dpp, &mgr->resmgrAttr, hddMgrCfg.path, _FTYPE_ANY,
                                                    _RESMGR_FLAG_BEFORE, &mgr->connectFuncs, &mgr->ioFuncs,
                                                    mgr);
    if (mgr->resmgrId == -1) {
        hddMgrLogError(0, "Unable to attach resmgr's own mountpoint. Error <%s>.", strerror(errno));
        return 1;
    }
    mgr->mountId = resmgr_attach(mgr->dpp, &hddMgr.resmgrAttr, NULL, _FTYPE_MOUNT,
                                   _RESMGR_FLAG_DIR | _RESMGR_FLAG_FTYPEONLY, &mgr->mountConnectFuncs, NULL,
                                   mgr);
    if (mgr->mountId == -1) {
        hddMgrLogError(0, "Unable to attach resmgr's _FTYPE_MOUNT mountpoint. Error <%s>.", strerror(errno));
        return 1;
    }
    if ((ret = hddMgrEventInit(hddMgrEventQueue, mgr->dpp, 0)) != EOK)
        return 1;
    memset(&mgr->timerEvent, 0, sizeof(mgr->timerEvent));
    if ((mgr->timerEvent.sigev_code = pulse_attach(mgr->dpp, MSG_FLAG_ALLOC_PULSE, 0, hddMgrTimerPulse, NULL)) == -1) {
        hddMgrLogError(0, "Unable to attach timer pulse.");
        return 1;
    }
    if ((mgr->timerEvent.sigev_coid = message_connect(mgr->dpp, MSG_FLAG_SIDE_CHANNEL)) == -1) {
        hddMgrLogError(0, "Unable to attach to channel.");
        return 1;
    }
    mgr->timerEvent.sigev_notify = SIGEV_PULSE;
    mgr->timerEvent.sigev_value.sival_int = 0;
    mgr->timerEvent.sigev_priority = -1;
    if (timer_create(CLOCK_MONOTONIC, &mgr->timerEvent, &mgr->timerId) != 0) {
        hddMgrLogError(0, "Unable to create timer <%s>.", strerror(errno));
        return 1;
    }
    its.it_value.tv_sec = 0;
    its.it_value.tv_nsec = 100000000;
    its.it_interval.tv_sec = 1;
    its.it_interval.tv_nsec = 0;
    if (timer_settime(mgr->timerId, 0, &its, NULL) != 0) {
        hddMgrLogError(0, "Unable to set time <%s>.", strerror(errno));
        return 1;
    }
    if ((ret = thread_pool_start(mgr->pool)) != EOK)
        return 1;
    if ((ret = thread_pool_start(mgr->ioPool)) != EOK)
        return 1;
    return ret;
}

extern int hddMgrOpenCount __asm__("d_08056880");

void hddMgrNop(void) __asm__("FUN_08043cc0");
void hddMgrNop(void)
{
}

int hddMgrReturnZero(void) __asm__("FUN_08043cce");
int hddMgrReturnZero(void)
{
    return 0;
}

int hddMgrCountOpen(void) __asm__("FUN_08043ce0");
int hddMgrCountOpen(void)
{
    hddMgrOpenCount++;
    return 0;
}

int hddMgrRcvidListInit(rcvid_list_t *list)
{
    if (list == NULL)
        return EINVAL;
    list->head = NULL;
    list->nextId = 0;
    return pthread_mutex_init(&list->mutex, NULL);
}

int hddMgrRcvidListAddItem(rcvid_list_t *list, int rcvid, unsigned *id)
{
    rcvid_item_t *item;
    int ret;

    if (list == NULL)
        return -EINVAL;
    if ((item = calloc(1, sizeof(*item))) == NULL) {
        hddMgrLogError(0, "hddMgrRcvidListAddItem: error allocating memory <%s>", strerror(errno));
        return -errno;
    }
    if ((ret = pthread_mutex_lock(&list->mutex)) != EOK) {
        hddMgrLogError(0, "hddMgrRcvidListAddItem: error locking mutex <%s>", strerror(ret));
        return -ret;
    }
    if (list->nextId == 0)
        list->nextId = 1;
    if (id != NULL)
        *id = list->nextId;
    item->flags = 1;
    item->rcvid = rcvid;
    item->id = list->nextId++;
    item->next = list->head;
    list->head = item;
    if ((ret = pthread_mutex_unlock(&list->mutex)) != EOK)
        hddMgrLogError(0, "hddMgrRcvidListAddItem: error unlocking mutex <%s>", strerror(ret));
    return 1;
}

int hddMgrRcvidListCheckRemove(rcvid_list_t *list, int rcvid, unsigned id)
{
    rcvid_item_t *item;
    rcvid_item_t *prev;
    int flags = 0;
    int ret;

    if (list == NULL)
        return -EINVAL;
    if ((ret = pthread_mutex_lock(&list->mutex)) != EOK) {
        hddMgrLogError(0, "hddMgrRcvidListCheckRemove: error locking mutex <%s>", strerror(ret));
        return -ret;
    }
    prev = NULL;
    item = list->head;
    while (item != NULL) {
        if (item->rcvid == rcvid && id == item->id) {
            flags = item->flags;
            if (prev == NULL) {
                list->head = item->next;
                free(item);
                item = list->head;
            } else {
                prev->next = item->next;
                free(item);
                item = prev->next;
            }
        } else {
            prev = item;
            item = item->next;
        }
    }
    if ((ret = pthread_mutex_unlock(&list->mutex)) != EOK)
        hddMgrLogError(0, "hddMgrRcvidListCheckRemove: error unlocking mutex <%s>", strerror(ret));
    return flags;
}

int hddMgrRcvidListMark(rcvid_list_t *list, int rcvid)
{
    rcvid_item_t *item;
    int flags = 0;
    int count;
    int ret;

    if (list == NULL)
        return -EINVAL;
    if ((ret = pthread_mutex_lock(&list->mutex)) != EOK) {
        hddMgrLogError(0, "hddMgrRcvidListMark: error locking mutex <%s>", strerror(ret));
        return -ret;
    }
    count = 0;
    for (item = list->head; item != NULL; item = item->next) {
        if (item->rcvid == rcvid && !(item->flags & 2)) {
            item->flags |= 2;
            flags = item->flags;
            count++;
        }
    }
    if (count > 1)
        hddMgrLogError(0, "hddMgrRcvidListMark: eitemsCnt <%d> possible message overrun!", count);
    if ((ret = pthread_mutex_unlock(&list->mutex)) != EOK)
        hddMgrLogError(0, "hddMgrRcvidListMark: error unlocking mutex <%s>", strerror(ret));
    return flags;
}

int hddMgrRcvidListCleanup(rcvid_list_t *list)
{
    rcvid_item_t *item;
    int count;
    int ret;

    if (list == NULL)
        return EINVAL;
    if ((ret = pthread_mutex_lock(&list->mutex)) != EOK) {
        hddMgrLogError(0, "hddMgrRcvidListCleanup: error locking mutex <%s>", strerror(ret));
        return -ret;
    }
    count = 0;
    while (list->head != NULL) {
        item = list->head;
        list->head = item->next;
        free(item);
        count++;
    }
    if ((ret = pthread_mutex_unlock(&list->mutex)) != EOK)
        hddMgrLogError(0, "hddMgrRcvidListCleanup: error unlocking mutex <%s>", strerror(ret));
    if ((ret = pthread_mutex_destroy(&list->mutex)) != EOK)
        hddMgrLogError(0, "hddMgrRcvidListCleanup: error destroying mutex <%s>", strerror(ret));
    return count;
}

IOFUNC_OCB_T *hddMgrOcbCalloc(resmgr_context_t *ctp, IOFUNC_ATTR_T *attr)
{
    hddmgr_t *mgr;
    IOFUNC_OCB_T *ocb = NULL;
    int errorLock;

    if (attr == NULL || ctp == NULL) {
        errno = EINVAL;
        return NULL;
    }
    mgr = (hddmgr_t *)attr->attr.mount;
    if ((ocb = calloc(1, sizeof(*ocb))) != NULL) {
        if (hddMgrRcvidListInit(ocb) != EOK) {
            free(ocb);
            return NULL;
        }
        ocb->f20 = NULL;
        ocb->name = NULL;
        ocb->hdr.attr = attr;
        ocb->fd = -1;
        ocb->flags = ctp->id == mgr->resmgrId;
        errorLock = hddMgrLockMountpt(mgr);
#line 1059
        assert(!errorLock);
        if ((ocb->next = attr->ocbList) != NULL)
            attr->ocbList->prev = &ocb->next;
        attr->ocbList = ocb;
        ocb->prev = &attr->ocbList;
        ocb->serial = ++mgr->fcf0;
        errorLock = hddMgrUnlockMountpt(mgr);
#line 1063
        assert(!errorLock);
    } else {
        errno = ENFILE;
    }
    return ocb;
}

void hddMgrOcbFree(IOFUNC_OCB_T *ocb)
{
    IOFUNC_ATTR_T *attr;
    hddmgr_t *mgr;
    int errorLock;
    int n;

    if (ocb == NULL) {
        errno = EINVAL;
        hddMgrLogError(0, "hddmgr_free_ocb: INVALID pointer to ocb.");
        return;
    }
    attr = ocb->hdr.attr;
    mgr = (hddmgr_t *)attr->attr.mount;
    errorLock = hddMgrLockMountpt(mgr);
#line 1097
    assert(!errorLock);
    if (attr->ocbList == ocb)
        attr->ocbList = ocb->next;
    if (ocb->next != NULL)
        ocb->next->prev = ocb->prev;
    *ocb->prev = ocb->next;
    errorLock = hddMgrUnlockMountpt(mgr);
#line 1114
    assert(!errorLock);
    if ((n = hddMgrRcvidListCleanup(ocb)) != 0)
        hddMgrLogWarning(0, "hddMgrFreeOCB: ocb for <%s> has %d not served operations.", ocb->name, n);
    if (ocb->fd != -1)
        close(ocb->fd);
    free(ocb->f20);
    free(ocb->name);
    free(ocb);
}

int hddMgrCountDevs(void) __asm__("FUN_08044270");
int hddMgrCountDevs(void)
{
    int n = 0;
    int i;
    int errorLock;

    if (hddMgr.f4a8[0].f0 >= 0 && hddMgr.f4a8[0].devs != NULL) {
        errorLock = hddMgrLockMountpt(&hddMgr);
#line 1148
        assert(!errorLock);
        for (i = 0; i <= hddMgr.f4a8[0].f0; i++)
            if (hddMgr.f4a8[0].devs[i].id != -1)
                n++;
        errorLock = hddMgrUnlockMountpt(&hddMgr);
#line 1157
        assert(!errorLock);
    }
    return n;
}

int hddMgrDetachAttr(hddmgr_t *mgr, IOFUNC_ATTR_T *attr) __asm__("FUN_08044310");
int hddMgrDetachAttr(hddmgr_t *mgr, IOFUNC_ATTR_T *attr)
{
    int ret;
    int errlock;
    const char *path;
    IOFUNC_OCB_T *ocb;

    if (mgr == NULL || attr == NULL)
        return EINVAL;
    ret = EINVAL;
    errlock = hddMgrLockMountpt(mgr);
#line 1249
    assert(!errlock);
    if (attr->id == -1 && attr->attached == 0)
        ret = EOK;
    errlock = hddMgrUnlockMountpt(mgr);
#line 1255
    assert(!errlock);
    if (ret == EOK)
        return EOK;
    ret = EOK;
    if (resmgr_detach(mgr->dpp, attr->id, 0) != 0)
        ret = errno;
    path = attr->path ? attr->path : attr->f164;
    hddMgrLogWarning(0, "Hddmgr detach from path <%s> accomplished with: %s", path, strerror(ret));
    if (ret == EOK) {
        errlock = hddMgrLockMountpt(mgr);
#line 1271
        assert(!errlock);
        attr->attached = 0;
        attr->id = -1;
        errlock = hddMgrUnlockMountpt(mgr);
#line 1275
        assert(!errlock);
        if (attr->ocbList != NULL) {
            hddMgrLogError(0, "Hddmgr detach from path <%s> ... closing descriptors abnormally.", path);
            for (ocb = attr->ocbList; ocb != NULL; ocb = ocb->next)
                mgr->mount.funcs->ocb_free(ocb);
            ret = EOK;
        }
    }
    return ret;
}

int hddMgrDetachAll(void) __asm__("FUN_08044464");
int hddMgrDetachAll(void)
{
    hddmgr_t *mgr = &hddMgr;
    int ret = 0;
    int r;
    int i;

    if (mgr->f4a8[0].f0 >= 0 && mgr->f4a8[0].devs != NULL) {
        for (i = 0; i <= mgr->f4a8[0].f0; i++)
            if ((r = hddMgrDetachAttr(&hddMgr, &mgr->f4a8[0].devs[i])) != EOK)
                ret = r;
    }
    return ret;
}

IOFUNC_ATTR_T *hddMgrGetDev(hddmgr_t *mgr, int idx) __asm__("FUN_080444d0");
IOFUNC_ATTR_T *hddMgrGetDev(hddmgr_t *mgr, int idx)
{
    IOFUNC_ATTR_T *dev;
    int errorLock;

    if (mgr == NULL)
        return NULL;
    errorLock = hddMgrLockMountpt(mgr);
#line 3618
    assert(!errorLock);
    if (idx >= 0 && idx <= mgr->f4a8[0].f0 && mgr->f4a8[0].devs[idx].attached)
        dev = &mgr->f4a8[0].devs[idx];
    else
        dev = NULL;
    errorLock = hddMgrUnlockMountpt(mgr);
#line 3623
    assert(!errorLock);
    return dev;
}

static const char *hddMgrMsgNameNone = "PULSE";
static const char *hddMgrMsgNameUnknown = "UNKNOWN";
static const char *hddMgrIoMsgNames[] = {
    "_IO_CONNECT",
    "_IO_READ",
    "_IO_WRITE",
    "_IO_RSVD_CLOSE_OCB",
    "_IO_STAT",
    "_IO_NOTIFY",
    "_IO_DEVCTL",
    "_IO_RSVD_UNBLOCK",
    "_IO_PATHCONF",
    "_IO_LSEEK",
    "_IO_CHMOD",
    "_IO_CHOWN",
    "_IO_UTIME",
    "_IO_OPENFD",
    "_IO_FDINFO",
    "_IO_LOCK",
    "_IO_SPACE",
    "_IO_SHUTDOWN",
    "_IO_MMAP",
    "_IO_MSG",
    "_IO_RSVD",
    "_IO_DUP",
    "_IO_CLOSE",
    "_IO_RSVD_LOCK_OCB",
    "_IO_RSVD_UNLOCK_OCB",
    "_IO_SYNC",
    "_IO_POWER",
};

const char *hddMgrMsgName(unsigned short type) __asm__("FUN_08044564");
const char *hddMgrMsgName(unsigned short type)
{
    if (type == 0)
        return hddMgrMsgNameNone;
    if ((unsigned short)(type - _IO_BASE) <= 26)
        return hddMgrIoMsgNames[type - _IO_BASE];
    return hddMgrMsgNameUnknown;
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
    return (THREAD_POOL_PARAM_T *)12345678;
}

THREAD_POOL_PARAM_T *hddMgrIoContextAlloc(THREAD_POOL_HANDLE_T *handle)
{
    sigset_t set;
    int ret;

    sigfillset(&set);
    if ((ret = pthread_sigmask(SIG_BLOCK, &set, NULL)) != EOK) {
        hddMgrLogError(0, "Error blocking signal set <%s> for thread: %u.", strerror(ret), pthread_self());
        return NULL;
    }
    return (THREAD_POOL_PARAM_T *)12345678;
}

void hddMgrIoContextFree(THREAD_POOL_PARAM_T *ctp)
{
}

void hddMgrContextFree(THREAD_POOL_PARAM_T *ctp)
{
}

THREAD_POOL_PARAM_T *hddMgrIoBlock(THREAD_POOL_PARAM_T *ctp)
{
    dispatch_context_t *c;
    dispatch_context_t *n;
    int done = 0;
    int err;

    if ((c = hddMgrEventGetContext(hddMgrEventQueue)) == NULL) {
        hddMgrLogError(0, "Fatal: error allocating dispatch context <%s>.", strerror(errno));
        hddMgrEndProcess(1);
    }
    do {
        if ((n = dispatch_block(c)) == NULL) {
            if ((err = errno) != EINTR) {
                done++;
                hddMgrLogError(0, "Blocking error <%s>.", strerror(err));
            }
        } else {
            if (n != c)
                hddMgrEventFreeContext(hddMgrEventQueue, c);
            done++;
            c = n;
        }
    } while (!done);
    return c;
}

THREAD_POOL_PARAM_T *hddMgrBlock(THREAD_POOL_PARAM_T *ctp)
{
    dispatch_context_t *c = NULL;
    int arg;
    int type;
    int ret;

    for (;;) {
        if ((ret = hddMgrQueueGet(hddMgrQueue, &c, &arg, &type)) == EOK) {
            if (type == 1) {
                hddMgrEventFreeContext(hddMgrEventQueue, c);
                continue;
            }
            if (type == 2)
                c->resmgr_context.rcvid = ret;
            break;
        }
        if (ret != EINTR) {
            hddMgrLogError(0, "Fatal: Error retrieving message from queue <%s>.", strerror(ret));
            hddMgrEndProcess(1);
        }
    }
    return c;
}

int hddMgrHandler(THREAD_POOL_PARAM_T *ctp)
{
    int ret;

    if (ctp == NULL)
        return 0;
    atomic_add(&hddMgrFlags, 1);
    ret = dispatch_handler(ctp);
    atomic_sub(&hddMgrFlags, 1);
    hddMgrEventFreeContext(hddMgrEventQueue, ctp);
    return ret;
}

extern int hddMgrPulseCount __asm__("d_08056a58");

int hddMgrSendPulse(void) __asm__("FUN_08044834");
int hddMgrSendPulse(void)
{
    int ret;

    hddMgrPulseCount++;
    if ((ret = MsgSendPulse_r(hddMgr.timerEvent.sigev_coid, sched_get_priority_max(SCHED_RR),
                              hddMgr.timerEvent.sigev_code, hddMgr.timerEvent.sigev_value.sival_int)) != EOK)
        hddMgrLogError(0, "Sending pulse failed with <%s>", strerror(ret));
    return 0;
}

int hddMgrSignalLoop(const int *sigs) __asm__("FUN_080448a4");
int hddMgrSignalLoop(const int *sigs)
{
    siginfo_t info;
    struct sigaction act;
    sigset_t set;
    int ret;
    int i;

    if (sigs == NULL)
        return EINVAL;
    {
        sigfillset(&set);
        if ((ret = pthread_sigmask(SIG_BLOCK, &set, NULL)) != EOK) {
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
        i = 0;
        do {
            while (SignalWaitinfo(&set, &info) == -1)
                ;
            switch (info.si_signo) {
            case SIGALRM:
                i = hddMgrReturnZero();
                break;
            case SIGINT:
            case SIGQUIT:
            case SIGABRT:
            case SIGTERM:
                i = hddMgrSendPulse();
                break;
            case SIGCHLD:
                i = hddMgrCountOpen();
                break;
            case SIGSEGV:
                hddMgrLogError(0, "srv-hddmgr: got SIGSEGV ...");
                exit(1);
            default:
                hddMgrLogError(0, "srv-hddmgr: got signal %d", info.si_signo);
                break;
            }
        } while (i == 0);
    }
    return EOK;
}

extern struct { int f0; int f4; unsigned time; } hddMgrFsmData __asm__("d_08056998");

int hddMgrTimerPulse(message_context_t *ctp, int code, unsigned flags, void *handle)
{
    hddmgr_t *mgr = &hddMgr;

    hddMgrFsmData.time = hddMgrTime();
    if (hddMgrFsmRun(&hddMgrFsmState) != 0) {
        hddMgrLogError(0, "FSM call failed");
        return -1;
    }
    hddMgrFsmSetEvent(&hddMgrFsmState, 0);
    if (hddMgrFsmChanged(&hddMgrFsmState) != 0)
        iofunc_notify_trigger(mgr->notify, 1, IOFUNC_NOTIFY_OBAND);
    return 0;
}

struct hddmgr_proc *hddMgrProcAdd(hddmgr_t *mgr, const char *name, unsigned flags) __asm__("FUN_08044a9c");
struct hddmgr_proc *hddMgrProcAdd(hddmgr_t *mgr, const char *name, unsigned flags)
{
    struct hddmgr_proc *proc = NULL;

    if (mgr == NULL || name == NULL) {
        errno = EINVAL;
        return NULL;
    }
    if ((proc = calloc(1, sizeof(*proc))) != NULL) {
        if ((proc->name = strdup(name)) != NULL) {
            proc->flags = flags;
            if ((proc->next = mgr->f4a8[0].procs) != NULL)
                mgr->f4a8[0].procs->prev = &proc->next;
            mgr->f4a8[0].procs = proc;
            proc->prev = &mgr->f4a8[0].procs;
            hddMgrLogInfo(0, "Process <%s> added to process list with flags 0x%x.", name, flags);
            return proc;
        }
        hddMgrLogError(0, "Error adding process <%s> to process list: insufficient memory.", name);
        free(proc);
        errno = ENOMEM;
        return NULL;
    }
    errno = ENOMEM;
    return NULL;
}

char *hddMgrConnectPath(struct hddmgr_attr *attr, struct _io_connect *msg, char *buf, int size) __asm__("FUN_08044b70");
char *hddMgrConnectPath(struct hddmgr_attr *attr, struct _io_connect *msg, char *buf, int size)
{
    int len;

    if (attr == NULL || msg == NULL || buf == NULL)
        return NULL;
    if (msg->path[0] == '\0')
        len = strlen(strncpy(buf, attr->f164, size - 2));
    else
        len = snprintf(buf, size - 2, "%s/%s", attr->f164, msg->path);
    if (msg->eflag & _IO_CONNECT_EFLAG_DIR)
        strcpy(buf + len++, "/");
    if (msg->eflag & _IO_CONNECT_EFLAG_DOT)
        strcpy(buf + len++, ".");
    return buf;
}

char *hddMgrProcName(pid_t pid, int nd) __asm__("FUN_08044c30");
char *hddMgrProcName(pid_t pid, int nd)
{
    char path[0x100];
    struct {
        procfs_debuginfo info;
        char buff[_POSIX_PATH_MAX];
    } map;
    char *name;
    int fd;

    memset(path, 0, sizeof(path));
    if (pid == 1) {
        strcpy(path, "procnto");
        name = path;
    } else {
        if (ND_NODE_CMP(nd, ND_LOCAL_NODE) == 0) {
            sprintf(path, "/proc/%d", pid);
        } else {
            if (netmgr_ndtostr(ND2S_DIR_SHOW | ND2S_QOS_SHOW | ND2S_NAME_SHOW | ND2S_DOMAIN_SHOW, nd, path,
                               sizeof(path) - 16) == -1) {
                hddMgrLogError(0, "Remote access from nd: %d couldn't be resolved. errno: %s", nd, strerror(errno));
                return NULL;
            }
            sprintf(path + strlen(path), "/proc/%d", pid);
        }
        if ((fd = open(path, O_ACCMODE | O_NOCTTY | O_CLOEXEC)) != -1) {
            if (devctl(fd, DCMD_PROC_MAPDEBUG_BASE, &map, sizeof(map), NULL) != EOK) {
                close(fd);
                return NULL;
            }
            if ((name = strrchr(map.info.path, '/')) != NULL)
                name++;
            else
                name = map.info.path;
            close(fd);
        } else {
            hddMgrLogError(0, "Path %s couldn't be opened for nd: %d, pid: %d. errno: %s", path, nd, pid,
                           strerror(errno));
            return NULL;
        }
    }
    if (name != NULL)
        name = strdup(name);
    return name;
}

int hddMgrProcParent(pid_t pid, int nd, pid_t *ppid) __asm__("FUN_08044da0");
int hddMgrProcParent(pid_t pid, int nd, pid_t *ppid)
{
    char path[0x100];
    procfs_info info;
    int ret = EOK;
    int fd;

    memset(path, 0, sizeof(path));
    if (pid == 1) {
        if (ppid != NULL)
            *ppid = pid;
    } else {
        if (ND_NODE_CMP(nd, ND_LOCAL_NODE) == 0) {
            sprintf(path, "/proc/%d", pid);
        } else {
            if (netmgr_ndtostr(ND2S_DIR_SHOW | ND2S_QOS_SHOW | ND2S_NAME_SHOW | ND2S_DOMAIN_SHOW, nd, path,
                               sizeof(path) - 16) == -1) {
                hddMgrLogError(0, "Remote access from nd: %d couldn't be resolved. errno: %s", nd, strerror(errno));
                return errno;
            }
            sprintf(path + strlen(path), "/proc/%d", pid);
        }
        if ((fd = open(path, O_ACCMODE | O_NOCTTY | O_CLOEXEC)) != -1) {
            if ((ret = devctl(fd, DCMD_PROC_INFO, &info, sizeof(info), NULL)) == EOK && ppid != NULL)
                *ppid = info.parent;
            close(fd);
        } else {
            ret = errno;
            hddMgrLogError(0, "Path %s couldn't be opened for nd: %d, pid: %d. errno: %s", path, nd, pid, strerror(ret));
        }
    }
    return ret;
}

struct hddmgr_proc *hddMgrProcFind(hddmgr_t *mgr, const char *name, unsigned *flags) __asm__("FUN_08044ee8");
struct hddmgr_proc *hddMgrProcFind(hddmgr_t *mgr, const char *name, unsigned *flags)
{
    struct hddmgr_proc *proc;
    struct hddmgr_proc *p;

    if (mgr == NULL || name == NULL)
        return NULL;
    proc = mgr->f4a8[0].procs;
    if (proc == NULL)
        return NULL;
    p = proc;
    do {
        if (strncmp(p->name, name, strlen(p->name)) == 0) {
            if (flags != NULL)
                *flags = p->flags;
            goto found;
        }
    } while ((p = p->next) != NULL);
    return NULL;
found:
    return p;
}

char *hddMgrProcCacheName(hddmgr_t *mgr, pid_t pid, int nd, unsigned *flags)
{
    pid_t ppid;
    unsigned pflags;
    int parent;
    int slot;
    unsigned oldest;
    struct hddmgr_pcache *cache;
    struct hddmgr_proc *proc;
    char *name;
    char *result = NULL;
    int errorLock;
    int ret;
    int i;

    if (mgr == NULL || flags == NULL)
        return NULL;
    errorLock = hddMgrLockMountpt(mgr);
#line 2116
    assert(!errorLock);
    cache = mgr->pcache;
    slot = 0;
    oldest = cache[0].time;
    for (i = 0; i < 128; i++) {
        if (cache[i].pid == pid && cache[i].nd == nd) {
            if (cache[i].time == -1) {
                cache->proc = NULL;
                cache->pid = 0;
                cache->nd = 0;
                cache->time = 0;
            } else {
                *flags = cache[i].proc->flags;
                result = cache[i].proc->name;
                cache[i].time = getTimestamp();
                break;
            }
        }
    }
    errorLock = hddMgrUnlockMountpt(mgr);
#line 2145
    assert(!errorLock);
    if (result != NULL)
        return result;
    parent = 0;
    if ((name = hddMgrProcName(pid, nd)) == NULL) {
        if ((ret = hddMgrProcParent(pid, nd, &ppid)) != EOK) {
            hddMgrLogWarning(0, "Failed getting parent pid for nd: %u, pid: %u. Error <%s>", nd, pid, strerror(ret));
        } else if ((name = hddMgrProcName(ppid, nd)) == NULL) {
            hddMgrLogWarning(0, "Process parent (pid: %u) name for (nd: %u, pid: %u) can't be resolved.", ppid, nd, pid);
        } else {
            parent = 1;
            hddMgrLogInfo(0, "Process name for (nd: %u, pid: %u) can't be resolved. Substituting with parent (pid: %u) name <%s> ",
                          nd, pid, ppid, name);
        }
    }
    if (name != NULL) {
        errorLock = hddMgrLockMountpt(mgr);
#line 2183
        assert(!errorLock);
        pflags = 0;
        if ((proc = hddMgrProcFind(mgr, name, &pflags)) == NULL)
            proc = hddMgrProcAdd(mgr, name, pflags);
        free(name);
        result = NULL;
        if (proc != NULL) {
            for (i = 0; i < 128; i++) {
                if (cache[i].pid == 0) {
                    slot = i;
                    break;
                }
                if (oldest > cache[i].time) {
                    oldest = cache[i].time;
                    slot = i;
                }
            }
            oldest = getTimestamp();
            cache[slot].proc = proc;
            cache[slot].pid = pid;
            cache[slot].nd = nd;
            cache[slot].time = parent ? -1 : oldest;
            *flags = pflags;
            hddMgrLogInfo(0, "ADDED process to cache. nd: %u, pid: %u, name: %s, flags: 0x%x.", nd, pid,
                          result = proc->name, pflags);
        }
        errorLock = hddMgrUnlockMountpt(mgr);
#line 2223
        assert(!errorLock);
    } else {
        result = NULL;
    }
    return result;
}

int hddMgrProcAccess(hddmgr_t *mgr, resmgr_context_t *ctp, struct hddmgr_ocb *ocb, unsigned *pflags) __asm__("FUN_080451d4");
int hddMgrProcAccess(hddmgr_t *mgr, resmgr_context_t *ctp, struct hddmgr_ocb *ocb, unsigned *pflags)
{
    unsigned flags = 0;
    unsigned f;
    int ret;

    if (mgr == NULL || ctp == NULL || ocb == NULL)
        return EINVAL;
    if (hddMgrProcCacheName(mgr, ctp->info.pid, ctp->info.nd, &flags) == NULL) {
        ret = EOK;
    } else {
        if (flags & 4) {
            flags = 0;
            f = 0;
            if (ocb->flags & 2)
                f = 2;
            f |= (ocb->flags >> 2) & 1;
            flags = f;
        }
        if (flags & 2)
            ret = mgr->accessSup;
        else if (flags & 1)
            ret = mgr->accessAdv;
        else
            ret = mgr->accessDef;
    }
    if (pflags != NULL)
        *pflags = flags;
    return ret;
}


void hddMgrTrace(hddmgr_t *mgr, int level, resmgr_context_t *ctp, const char *path, const char *fmt, ...)
    __asm__("FUN_08045280");
void hddMgrTrace(hddmgr_t *mgr, int level, resmgr_context_t *ctp, const char *path, const char *fmt, ...)
{
    va_list ap;
    char buf[0x408];
    const char *name;
    unsigned len;
    unsigned flags;

    if (mgr == NULL || ctp == NULL || path == NULL || fmt == NULL || hddMgrVerbosity <= 4 ||
        hddMgrTraceLevel < level)
        return;
    va_start(ap, fmt);
    if ((name = hddMgrProcCacheName(mgr, ctp->info.pid, ctp->info.nd, &flags)) == NULL)
        name = noName;
    len = snprintf(buf, sizeof(buf) - 4, "pid: %d, tid: %d, nd: %d, proc: %s, path: %s : ", ctp->info.pid,
                   ctp->info.tid, ctp->info.nd, name, path);
    if (len < sizeof(buf) - 4)
        len += vsnprintf(buf + len, sizeof(buf) - 4 - len, fmt, ap);
    if (len > sizeof(buf) - 4)
        strcpy(buf + len - 3, "...");
    slogf(HDDMGR_SLOG_CODE(2), _SLOG_INFO, "%s", buf);
}

void hddMgrClientCred(hddmgr_t *mgr, resmgr_context_t *ctp, int ioflag) __asm__("FUN_080453c8");
void hddMgrClientCred(hddmgr_t *mgr, resmgr_context_t *ctp, int ioflag)
{
    struct _client_info info;
    int errlock;

    if (mgr == NULL)
        return;
    if (mgr->fce0 & 1) {
        if (ctp != NULL) {
            errlock = hddMgrLockHandlers(mgr);
#line 2251
            assert(!errlock);
            if (iofunc_client_info(ctp, ioflag, &info) == EOK) {
                setgroups(info.cred.ngroups, info.cred.grouplist);
                setegid(info.cred.egid);
                seteuid(info.cred.euid);
            }
        } else {
            seteuid(0);
            setegid(0);
            setgroups(0, NULL);
            errlock = hddMgrUnlockHandlers(mgr);
#line 2267
            assert(!errlock);
        }
    } else if (ctp != NULL) {
        errlock = hddMgrLockHandlers(mgr);
#line 2275
        assert(!errlock);
    } else {
        errlock = hddMgrUnlockHandlers(mgr);
#line 2280
        assert(!errlock);
    }
}

int hddMgrDevAlloc(hddmgr_t *mgr, int id) __asm__("FUN_080454cc");
int hddMgrDevAlloc(hddmgr_t *mgr, int id)
{
    struct hddmgr_attr *devs;
    struct hddmgr_attr *old;
    int count;
    int size;
    int i;
    struct hddmgr_ocb **head;

    if (mgr == NULL)
        return 0;
    count = mgr->f4a8[0].f0;
    old = mgr->f4a8[0].devs;
    if (id < 0)
        return 0;
    if (count <= id) {
        size = (id + 1) * sizeof(*devs);
        devs = realloc(old, size);
        if (devs == NULL)
            return 0;
        if (old == NULL) {
            memset(devs, 0, size);
            for (i = 0; i <= id; i++) {
                devs[i].id = -1;
                devs[i].attached = 0;
                head = &devs[i].ocbList;
                *head = NULL;
            }
        }
        mgr->f4a8[0].devs = devs;
        mgr->f4a8[0].f0 = id;
        for (i = 0; i <= id; i++) {
            if (i > count) {
                devs[i].id = -1;
                devs[i].attached = 0;
                devs[i].ocbList = NULL;
            } else if (devs != old) {
                head = &devs[i].ocbList;
                if (*head != NULL)
                    (*head)->prev = head;
            }
        }
    } else {
        if (old[id].attached != 0)
            return 0;
        old[id].id = -1;
        head = &old[id].ocbList;
        *head = NULL;
    }
    return 1;
}

int hddMgrFindServer(const char *name, pid_t pid, char *buf, unsigned size, pid_t *server)
{
    char path[256];
    struct {
        int nd;
        int pid;
        int chid;
        int handle;
        int ftype;
    } link;
    DIR *dir;
    struct dirent *entry;
    int count;
    int len;
    int found = 0;
    char *tail;
    const char *sep;

    memset(&link, 0, sizeof(link));
    if (name == NULL || buf == NULL)
        return EINVAL;
    len = sprintf(path, "%s%s", "/proc/mount", *name != '/' ? "/" : "");
    if (len + strlen(name) + 1 > 255)
        return ENAMETOOLONG;
    len += sprintf(path + len, "%s%s", *name != '/' ? "/" : "", name);
    if (access(path, R_OK) != 0) {
        if (hddMgrTraceLevel > 5)
            hddMgrLogWarning(0, "Error accessing <%s>, error: %s.\n", path, strerror(errno));
        return errno;
    }
    count = 0;
    if ((dir = opendir(path)) == NULL) {
        hddMgrLogError(0, "Error opening directory <%s>, error: %s.\n", path, strerror(errno));
        return errno;
    }
    for (;;) {
        entry = readdir(dir);
        if (entry == NULL) {
            if (count == 0) {
                hddMgrLogError(0, "Error reading servers for <%s>, error: %s.", path, strerror(errno));
                closedir(dir);
                return errno;
            }
        } else {
            count++;
            if (entry->d_name != NULL && entry->d_name[0] != 0 &&
                sscanf(entry->d_name, "%d,%d,%d,%d,%d", &link.nd, &link.pid, &link.chid, &link.handle, &link.ftype) == 5 &&
                link.pid != pid)
                found = 1;
            if (found) {
                if (server != NULL)
                    *server = link.pid;
                if (len + strlen(entry->d_name) + 1 <= 255) {
                    tail = path + len;
                    sep = "/";
                    if (entry->d_name[0] == '/')
                        sep = "";
                    sprintf(tail, "%s%s", sep, entry->d_name);
                    closedir(dir);
                    break;
                }
                hddMgrLogError(0, "Linked name is too long");
                closedir(dir);
                return ENAMETOOLONG;
            }
            continue;
        }
        if (!found) {
            hddMgrLogError(0, "Hasn't found server for <%s>.", name);
            closedir(dir);
            return ENOENT;
        }
    }
    if (strlen(path) < size) {
        strncpy(buf, path, size);
        return EOK;
    }
    return ENAMETOOLONG;
}

int hddMgrAttachPath(hddmgr_t *mgr, const char *name, int attached, int lookup) __asm__("FUN_08045858");
int hddMgrAttachPath(hddmgr_t *mgr, const char *name, int attached, int lookup)
{
    char path[0x100];
    char prefix[0x100];
    struct hddmgr_attr *dev;
    int len;
    int id;
    int ret;

    memset(path, 0, sizeof(path));
    memset(prefix, 0, sizeof(prefix));
    if (mgr == NULL || name == NULL)
        return EINVAL;
    if (strlen(name) > sizeof(path) - 3) {
        hddMgrLogError(0, "hddmgr_attach_to_path_ error: %s.\n", strerror(ENAMETOOLONG));
        return ENAMETOOLONG;
    }
    len = sprintf(path, "%s%s", *name != '/' ? "/" : "", name);
    if (len != 1 && path[len - 1] == '/')
        path[len - 1] = 0;
    if (lookup && (mgr->fce0 & 2)) {
        ret = hddMgrFindServer(name, getpid(), prefix, sizeof(prefix), NULL);
        if (ret != 0) {
            hddMgrLogError(0, "Hasn't found server for <%s>. The path <%s> is not attached.", prefix, name);
            return ret;
        }
    } else {
        strncpy(prefix, path, sizeof(prefix));
    }
    id = resmgr_attach(mgr->dpp, &mgr->resmgrAttr, path, _FTYPE_ANY, ((mgr->fce0 >> 2) & 1) | _RESMGR_FLAG_DIR,
                       &mgr->mountConnectFuncs, &mgr->mountIoFuncs, mgr);
    if (id == -1)
        return errno;
    if (hddMgrDevAlloc(mgr, id)) {
        dev = &mgr->f4a8[0].devs[id];
        iofunc_attr_init(&dev->attr, 0, NULL, NULL);
        dev->attr.mount = (void *)mgr;
        dev->id = id;
        dev->ocbList = NULL;
        dev->attached = attached;
        strncpy(dev->path, prefix, sizeof(dev->path));
        strncpy(dev->f164, path, sizeof(dev->f164));
        hddMgrLogWarning(0, "Hddmgr attached to path <%s> for <%s> ", prefix, path);
        ret = 0;
    } else {
        resmgr_detach(mgr->dpp, id, 0);
        ret = ENOMEM;
    }
    return ret;
}

int hddMgrAttachPaths(void) __asm__("FUN_08045a5c");
int hddMgrAttachPaths(void)
{
    struct hddmgr_path *head;
    struct hddmgr_path *p;
    int ret = 0;
    int err;
    int errorLock;

    errorLock = hddMgrLockMountpt(&hddMgr);
#line 1179
    assert(!errorLock);
    head = hddMgr.f4a8[0].paths;
    if (head != NULL) {
        p = head;
        do {
            err = hddMgrAttachPath(&hddMgr, p->name, 1, 1);
            if (err != 0) {
                hddMgrLogError(0, "Unable to attach path <%s>.", p ? p->name : noName);
                ret = err;
            }
            p = p->next;
        } while (p != NULL);
    } else {
        ret = -1;
    }
    errorLock = hddMgrUnlockMountpt(&hddMgr);
#line 1199
    assert(!errorLock);
    return ret;
}

int hddMgrWaitForPartitions(int timeout, int *pending) __asm__("FUN_08045b14");
int hddMgrWaitForPartitions(int timeout, int *pending)
{
    struct stat st;
    struct timespec ts;
    int count = 0;
    long long limit = (long long)timeout * 1000000000;
    struct hddmgr_part *head;
    struct hddmgr_part *p;
    unsigned long long start;
    unsigned long long now;

    head = hddMgr.f4a8[0].parts;
    if (head != NULL) {
        p = head;
        do {
            count++;
            atomic_set(&p->flags, 4);
            p = p->next;
        } while (p != NULL);
        if (clock_gettime(CLOCK_MONOTONIC, &ts) == -1)
            return errno;
        start = timespec2nsec(&ts);
        while (count != 0) {
            for (p = hddMgr.f4a8[0].parts; p != NULL; p = p->next) {
                if (!(p->flags & 4))
                    continue;
                if (stat(p->name, &st) == -1) {
                    if (errno != ENOENT)
                        hddMgrLogWarning(0, "hddMgrWaitForPartitions: stat on <%s> failed with <%s>", p->name,
                                         strerror(errno));
                } else {
                    atomic_clr(&p->flags, 4);
                    count--;
                    hddMgrLogInfo(0, "Detected partition <%s>", p->name);
                }
            }
            if (clock_gettime(CLOCK_MONOTONIC, &ts) == -1)
                return errno;
            now = timespec2nsec(&ts);
            if (now > start + limit)
                break;
            usleep(50000);
        }
    }
    if (pending != NULL)
        *pending = count;
    return 0;
}

int hddMgrMountPartitions(int mode, int *mounted, unsigned *mask)
{
    hddmgr_t *mgr = &hddMgr;
    struct hddmgr_part *head;
    struct hddmgr_part *p;
    unsigned bit = 1;
    int count = 0;
    unsigned done = 0;
    int ret = EOK;

    if (mask == NULL)
        return EINVAL;
    head = mgr->f4a8[0].parts;
    if (head == NULL) {
        hddMgrLogWarning(0, "No paths to mount are specified.");
    } else {
        p = head;
        do {
            if (mode == 1 && (*mask & bit)) {
                bit <<= 1;
                continue;
            }
            if (p->flags & 2) {
                bit <<= 1;
                continue;
            }
            if (mount(p->name, p->dir, p->mflags, p->type, p->data, p->datalen) == -1) {
                hddMgrLogError(0, "Failed mount of <%s> to <%s>, type <%s>; with <%s>",
                              p->name != NULL ? p->name : noName, p->dir != NULL ? p->dir : noName,
                              p->type != NULL ? p->type : noName, strerror(errno));
            } else {
                atomic_set(&p->flags, 2);
                if (p->mflags & _MOUNT_READONLY)
                    atomic_clr(&p->flags, 1);
                else
                    atomic_set(&p->flags, 1);
                count++;
                if (!(p->mflags & _MOUNT_READONLY))
                    done |= bit;
                hddMgrLogInfo(0, "Succeeded mount of <%s> to <%s>, type <%s>",
                              p->name != NULL ? p->name : noName, p->dir != NULL ? p->dir : noName,
                              p->type != NULL ? p->type : noName);
            }
            bit <<= 1;
        } while ((p = p->next) != NULL);
        ret = count ? EOK : ENOENT;
    }
    if (mounted != NULL)
        *mounted = count;
    *mask = done;
    return ret;
}

int hddMgrClearPartitions(void) __asm__("FUN_08045e60");
int hddMgrClearPartitions(void)
{
    struct hddmgr_part *head;
    struct hddmgr_part *p;

    head = hddMgr.f4a8[0].parts;
    if (head != NULL) {
        p = head;
        do {
            atomic_clr(&p->flags, 3);
            p = p->next;
        } while (p != NULL);
    }
    return 0;
}

int hddMgrUnmountPartitions(int *unmounted, unsigned *mask)
{
    struct hddmgr_part *head;
    struct hddmgr_part *p;
    unsigned done = 0;
    unsigned bit = 1;
    int count = 0;
    int ret = EOK;

    head = hddMgr.f4a8[0].parts;
    if (head == NULL) {
        hddMgrLogWarning(0, "No paths to unmount are specified.");
    } else {
        p = head;
        do {
            ret = mount(p->name, p->dir, p->mflags | _MOUNT_UNMOUNT | _MOUNT_FORCE, p->type, p->data,
                        p->datalen);
            if (ret == -1) {
                int *e = &errno;

                hddMgrLogError(0, "Failed unmounting of <%s> to <%s>, type <%s>; with <%s>",
                              p->name != NULL ? p->name : noName, p->dir != NULL ? p->dir : noName,
                              p->type != NULL ? p->type : noName, strerror(*e));
            } else {
                count++;
                done |= bit;
                atomic_clr(&p->flags, 3);
                hddMgrLogInfo(0, "Succeeded unmounting of <%s> to <%s>, type <%s>",
                              p->name != NULL ? p->name : noName, p->dir != NULL ? p->dir : noName,
                              p->type != NULL ? p->type : noName);
            }
            p = p->next;
            bit <<= 1;
        } while (p != NULL);
        ret = count ? EOK : ENOENT;
    }
    if (unmounted != NULL)
        *unmounted = count;
    if (mask != NULL)
        *mask = done;
    return ret;
}

int hddMgrAddPartition(const struct hddmgr_part *src)
{
    struct hddmgr_part *part;
    struct hddmgr_part *last;
    struct hddmgr_part *p;
    int ret = EOK;
    int errorLock;

    if (src == NULL)
        return EINVAL;
    part = calloc(1, sizeof(*part));
    if (part != NULL) {
        memcpy(part, src, sizeof(*part));
        part->flags = 0;
        errorLock = hddMgrLockMountpt(&hddMgr);
#line 3107
        assert(!errorLock);
        p = hddMgr.f4a8[0].parts;
        if (p == NULL) {
            part->next = NULL;
            hddMgr.f4a8[0].parts = part;
            part->prev = &hddMgr.f4a8[0].parts;
        } else {
            do {
                last = p;
                p = p->next;
            } while (p != NULL);
            if ((part->next = last->next) != NULL)
                last->next->prev = &part->next;
            last->next = part;
            part->prev = &last->next;
        }
        errorLock = hddMgrUnlockMountpt(&hddMgr);
#line 3121
        assert(!errorLock);
        hddMgrLogInfo(0, "Added mount path of <%s> to <%s>, type <%s>, data <%s>", part->name ? part->name : noName,
                      part->dir ? part->dir : noName, part->type ? part->type : noName,
                      part->data && part->datalen == -1 ? part->data : noName);
        ret = EOK;
    } else {
        ret = ENOMEM;
    }
    return ret;
}

int hddMgrPrefixAdd(hddmgr_t *mgr, const char *path, int value) __asm__("FUN_080460e4");
int hddMgrPrefixAdd(hddmgr_t *mgr, const char *path, int value)
{
    struct hddmgr_prefix *tab;
    char *dup;
    int len;
    int n;
    int v;

    if (mgr == NULL || path == NULL)
        return EINVAL;
    len = strlen(path);
    if (len > 0xfd)
        return ENAMETOOLONG;
    if (len == 0)
        return EINVAL;
    v = value == -1 ? 0 : value;
    n = mgr->prefixCount;
    tab = realloc(mgr->prefixes, (n + 1) * sizeof(*tab));
    if (tab == NULL)
        return ENOMEM;
    mgr->prefixes = tab;
    dup = strdup(path);
    if (dup == NULL)
        return ENOMEM;
    memset(&mgr->prefixes[n], 0, sizeof(*tab));
    mgr->prefixes[n].path = dup;
    mgr->prefixes[n].value = v;
    mgr->prefixes[n].len = len;
    mgr->prefixCount = n + 1;
    return EOK;
}

int hddMgrPrefixFind(hddmgr_t *mgr, const char *path, unsigned *value) __asm__("FUN_080461a8");
int hddMgrPrefixFind(hddmgr_t *mgr, const char *path, unsigned *value)
{
    int len;
    int n;
    int i;
    int found;

    if (mgr == NULL || path == NULL)
        return EINVAL;
    len = strlen(path);
    if (len > 0xfd)
        return ENAMETOOLONG;
    if (len == 0)
        return EINVAL;
    if (mgr->prefixCount == 0)
        return EINVAL;
    found = -1;
    for (i = 0; i < mgr->prefixCount; i++) {
        n = mgr->prefixes[i].len;
        if (strncmp(mgr->prefixes[i].path, path, n) == 0 && (found != -1 || mgr->prefixes[found].len < n))
            found = i;
    }
    if (found != -1) {
        if (value != NULL)
            *value = mgr->prefixes[found].value;
    } else {
        return -1;
    }
    return EOK;
}

int hddMgrAccessMode(hddmgr_t *mgr, resmgr_context_t *ctp, const char *path, unsigned *pflags) __asm__("FUN_08046280");
int hddMgrAccessMode(hddmgr_t *mgr, resmgr_context_t *ctp, const char *path, unsigned *pflags)
{
    unsigned flags = 0;
    int ret = 0;
    int errorLock;

    if (mgr == NULL || ctp == NULL)
        return EINVAL;
    if (hddMgrProcCacheName(mgr, ctp->info.pid, ctp->info.nd, &flags) != NULL) {
        if (flags & 4) {
            errorLock = hddMgrLockMountpt(mgr);
#line 3533
            assert(!errorLock);
            flags = 0;
            ret = hddMgrPrefixFind(mgr, path, &flags);
            errorLock = hddMgrUnlockMountpt(mgr);
#line 3537
            assert(!errorLock);
            if (ret != 0)
                return EOK;
        }
        if (flags & 2)
            ret = mgr->accessSup;
        else if (flags & 1)
            ret = mgr->accessAdv;
        else
            ret = mgr->accessDef;
    }
    if (pflags != NULL)
        *pflags = flags;
    return ret;
}

int hddMgrCheckBlock(hddmgr_t *mgr, resmgr_context_t *ctp, int *block, int *self, char *path, int size) __asm__("FUN_08046370");
int hddMgrCheckBlock(hddmgr_t *mgr, resmgr_context_t *ctp, int *block, int *self, char *path, int size)
{
    struct _io_connect *connect;
    IOFUNC_ATTR_T *dev;
    RESMGR_OCB_T *ocb;
    unsigned flags;
    int ret;
    unsigned short type;

    if (path == NULL || size == 0)
        return EINVAL;
    if (mgr == NULL || ctp == NULL || block == NULL || self == NULL)
        return EINVAL;
    type = *(unsigned short *)ctp->msg;
    ret = EOK;
    *block = 0;
    *path = 0;
    *self = 0;
    if ((unsigned short)(type - _IO_BASE) > 26)
        return EOK;
    switch (type) {
    case _IO_CONNECT:
        connect = (struct _io_connect *)ctp->msg;
        if (connect->handle == mgr->resmgrId) {
            *self = 1;
            break;
        }
        if (((connect->ioflag - 1) & 3) != 0)
            break;
        if (connect->subtype != _IO_CONNECT_READLINK)
            *block = (connect->ioflag & O_NONBLOCK) == 0;
        if ((dev = hddMgrGetDev(mgr, ((struct _io_connect *)ctp->msg)->handle)) == NULL) {
            hddMgrLogInfo(0, "Error searching for attr record. Assuming granted access. pid: %u, handle: %u ",
                          ctp->info.pid, ((struct _io_connect *)ctp->msg)->handle);
            break;
        }
        if (hddMgrConnectPath(dev, (struct _io_connect *)ctp->msg, path, size) == NULL) {
            hddMgrLogInfo(0, "Error constructing file original name. Assuming granted access. pid: %u ",
                          ctp->info.pid);
            break;
        }
        ret = hddMgrAccessMode(mgr, ctp, path, &flags);
        if (flags & 2)
            *block = 0;
        else if (mgr->accessAdv || mgr->accessSup)
            *block = 0;
        break;
    case _IO_NOTIFY:
    case _IO_MMAP:
    case _IO_SYNC:
        break;
    default:
        ocb = _resmgr_ocb(ctp, &ctp->info);
        if (ocb != NULL) {
            if (((struct hddmgr_attr *)ocb->hdr.attr)->id == mgr->resmgrId) {
                *self = 1;
                break;
            }
            if (((ocb->hdr.ioflag - 1) & 3) != 0)
                break;
        } else {
            hddMgrLogInfo(0, "Failed ocb search. msg <%s>. Assuming non-blocked for pid: %u.", hddMgrMsgName(type),
                          ctp->info.pid);
            break;
        }
        if (ocb->name != NULL)
            strncpy(path, ocb->name, size);
        ret = hddMgrProcAccess(mgr, ctp, ocb, &flags);
        if (!(flags & 2))
            *block = 0;
        else if (mgr->accessAdv || mgr->accessSup)
            *block = 0;
        else
            *block = (ocb->hdr.ioflag & O_NONBLOCK) == 0;
        break;
    }
    return ret;
}

int hddMgrDispatch(hddmgr_t *mgr, dispatch_context_t *ctp) __asm__("FUN_08046590");
int hddMgrDispatch(hddmgr_t *mgr, dispatch_context_t *ctp)
{
    char path[0x400];
    int block = 0;
    int self = 0;
    int (*put)(void *, void *, int, int);
    unsigned short type;
    int ret;
    int rc;

    if (mgr == NULL || ctp == NULL)
        return EINVAL;
    if (ctp->resmgr_context.rcvid == 0) {
        ret = dispatch_handler(ctp);
        hddMgrEventFreeContext(hddMgrEventQueue, ctp);
        return ret;
    }
    if (ctp->resmgr_context.info.msglen < 2) {
        hddMgrLogError(0, "Received msg length is too short. Rejecting message.");
        if ((ret = MsgError_r(ctp->resmgr_context.rcvid, EINVAL)) != EOK)
            hddMgrLogError(0, "MsgError_r returned <%s>.", strerror(ret));
        hddMgrEventFreeContext(hddMgrEventQueue, ctp);
        return ret;
    }
    type = *(unsigned short *)ctp->resmgr_context.msg;
    if ((unsigned short)(type - _IO_BASE) > 26) {
        ret = dispatch_handler(ctp);
        hddMgrEventFreeContext(hddMgrEventQueue, ctp);
        return ret;
    }
    rc = hddMgrCheckBlock(mgr, &ctp->resmgr_context, &block, &self, path, sizeof(path));
    if (self) {
        ret = dispatch_handler(ctp);
        hddMgrEventFreeContext(hddMgrEventQueue, ctp);
        return ret;
    }
    put = hddMgrQueueHandoff;
    if (rc != EOK) {
        put = hddMgrQueuePut;
        if (!block) {
            if ((rc = MsgError_r(ctp->resmgr_context.rcvid, rc)) != EOK)
                hddMgrLogError(0, "Error rejecting msg. MsgError_r returned <%s>.", strerror(rc));
            else
                hddMgrTrace(mgr, 5, &ctp->resmgr_context, path, "<%s> denied.", hddMgrMsgName(type));
            hddMgrEventFreeContext(hddMgrEventQueue, ctp);
            return rc;
        }
    }
    do
        ret = put(hddMgrQueue, ctp, 92, 0);
    while (ret == EINTR);
    if (ret == EOK)
        return EOK;
    hddMgrLogError(0, "Error putting message to queue <%s>.", strerror(ret));
    if ((rc = MsgError_r(ctp->resmgr_context.rcvid, ret)) != EOK)
        hddMgrLogError(0, "MsgError_r returned <%s>.", strerror(rc));
    hddMgrEventFreeContext(hddMgrEventQueue, ctp);
    return ret;
}

int hddMgrIoHandler(THREAD_POOL_PARAM_T *ctp)
{
    if (ctp == NULL)
        return 0;
    return hddMgrDispatch(&hddMgr, ctp);
}

int hddMgrPrefixSet(hddmgr_t *mgr, const char *path, int value) __asm__("FUN_080467a8");
int hddMgrPrefixSet(hddmgr_t *mgr, const char *path, int value)
{
    int len;
    int n;
    int i;
    int found;

    if (mgr == NULL || path == NULL)
        return EINVAL;
    len = strlen(path);
    if (len > 0xfd)
        return ENAMETOOLONG;
    if (len == 0)
        return EINVAL;
    if (mgr->prefixCount == 0)
        return EINVAL;
    found = -1;
    for (i = 0; i < mgr->prefixCount; i++) {
        n = mgr->prefixes[i].len;
        if (strncmp(mgr->prefixes[i].path, path, n) == 0 && (found != -1 || mgr->prefixes[found].len < n))
            found = i;
    }
    if (found == -1)
        return -1;
    mgr->prefixes[found].value = value;
    hddMgrLogWarning(0, "Setting path access rights to 0x%x for path <%s>", value, mgr->prefixes[found].path);
    return EOK;
}

int hddMgrAddProc(const char *name, unsigned flags)
{
    int ok;
    int errorLock;

    if (name == NULL)
        return 0;
    errorLock = hddMgrLockMountpt(&hddMgr);
#line 3297
    assert(!errorLock);
    ok = hddMgrProcAdd(&hddMgr, name, flags) != NULL;
    errorLock = hddMgrUnlockMountpt(&hddMgr);
#line 3300
    assert(!errorLock);
    return ok;
}

int hddMgrAddPrefix(const char *path, int value)
{
    int ret;
    int errorLock;

    if (path == NULL)
        return EINVAL;
    errorLock = hddMgrLockMountpt(&hddMgr);
#line 3316
    assert(!errorLock);
    ret = hddMgrPrefixAdd(&hddMgr, path, value);
    errorLock = hddMgrUnlockMountpt(&hddMgr);
#line 3319
    assert(!errorLock);
    return ret;
}

int hddMgrWaitQueueIdle(int tries) __asm__("FUN_0804698c");
int hddMgrWaitQueueIdle(int tries)
{
    int n = 0;
    int ret = ETIMEDOUT;

    do {
        if (hddMgrQueueQuery(hddMgrQueue, 2, &n) == EOK && n == 0) {
            ret = EOK;
            break;
        }
        tries--;
        usleep(1000);
    } while (tries > 0);
    return ret;
}

int hddMgrWaitHandlersIdle(int tries) __asm__("FUN_080469e8");
int hddMgrWaitHandlersIdle(int tries)
{
    int ret = ETIMEDOUT;

    do {
        if (atomic_set_value(&hddMgrFlags, 0) == 0) {
            ret = EOK;
            break;
        }
        tries--;
        usleep(1000);
    } while (tries > 0);
    return ret;
}

int hddMgrAddPath(const char *name)
{
    struct hddmgr_path *node;
    struct hddmgr_path *p;
    struct hddmgr_path *last = NULL;
    int errorLock;

    if (name == NULL) {
        errno = EINVAL;
        return 0;
    }
    node = calloc(1, sizeof(*node));
    if (node != NULL) {
        if ((node->name = strdup(name)) == NULL) {
            hddMgrLogError(0, "Error adding path name <%s> : insufficient memory.", name);
            free(node);
            errno = ENOMEM;
            return 0;
        }
        errorLock = hddMgrLockMountpt(&hddMgr);
#line 3403
        assert(!errorLock);
        p = hddMgr.f4a8[0].paths;
        if (p == NULL) {
            node->next = NULL;
            hddMgr.f4a8[0].paths = node;
            node->prev = &hddMgr.f4a8[0].paths;
        } else {
            do {
                last = p;
                p = p->next;
            } while (p != NULL);
            if ((node->next = last->next) != NULL)
                last->next->prev = &node->next;
            last->next = node;
            node->prev = &last->next;
        }
        errorLock = hddMgrUnlockMountpt(&hddMgr);
#line 3417
        assert(!errorLock);
        hddMgrLogInfo(0, "Added path name: <%s>", name);
        return 1;
    }
    errno = ENOMEM;
    return 0;
}

int hddMgrPathAttached(const char *path) __asm__("FUN_08046b54");
int hddMgrPathAttached(const char *path)
{
    hddmgr_t *mgr = &hddMgr;
    int ret;
    int i;
    int errorLock;

    if (path == NULL) {
        errno = EINVAL;
        return 0;
    }
    ret = -1;
    errorLock = hddMgrLockMountpt(mgr);
#line 3444
    assert(!errorLock);
    for (i = 0; i <= mgr->f4a8[0].f0; i++) {
        if (mgr->f4a8[0].devs[i].id != -1 &&
            strncmp(mgr->f4a8[0].devs[i].f164, path, strlen(mgr->f4a8[0].devs[i].f164)) == 0) {
            ret = 0;
            break;
        }
    }
    errorLock = hddMgrUnlockMountpt(mgr);
#line 3459
    assert(!errorLock);
    return ret;
}

int hddMgrSetAccess(int sup, int adv, int def, int unblock) __asm__("FUN_08046c38");
int hddMgrSetAccess(int sup, int adv, int def, int unblock)
{
    int tries;
    int ret;
    int errorLock;

    errorLock = hddMgrLockMountpt(&hddMgr);
#line 3473
    assert(!errorLock);
    hddMgr.accessSup = sup;
    hddMgr.accessAdv = adv;
    hddMgr.accessDef = def;
    errorLock = hddMgrUnlockMountpt(&hddMgr);
#line 3478
    assert(!errorLock);
    hddMgrLogInfo(0, "Set access. Sup:%u Adv:%u Def:%u.", sup, adv, def);
    tries = 0;
    for (;;) {
        ret = hddMgrQueueBlock(hddMgrQueue, !unblock);
        if (ret == EOK)
            return 0;
        if (ret != ETIMEDOUT)
            break;
        if (++tries > 3)
            return 0;
        hddMgrLogError(0, "Timedout blocking/unblocking input queue. Retrying.");
    }
    hddMgrLogError(0, "Fatal: Error blocking/unblocking input queue <%s>.", strerror(ret));
    hddMgrPulseCount++;
    return 0;
}

int hddMgrConnectFits(hddmgr_t *mgr, struct _io_connect *msg) __asm__("FUN_08046d34");
int hddMgrConnectFits(hddmgr_t *mgr, struct _io_connect *msg)
{
    unsigned len;
    unsigned max;
    int ok;

    if (mgr == NULL || msg == NULL)
        return 0;
    len = msg->path_len + sizeof(*msg);
    max = mgr->resmgrAttr.msg_max_size;
    if (msg->extra_type != _IO_CONNECT_EXTRA_NONE)
        ok = len + msg->extra_len <= max;
    else
        ok = len <= max;
    if (!ok)
        hddMgrLogError(0, "Received message size exceeds reserved space.");
    return ok;
}

char *hddMgrMountPath(struct hddmgr_attr *attr, struct _io_connect *msg, char *buf) __asm__("FUN_08046d98");
char *hddMgrMountPath(struct hddmgr_attr *attr, struct _io_connect *msg, char *buf)
{
    int len;

    if (attr == NULL || msg == NULL || buf == NULL)
        return NULL;
    if (msg->path[0] == '\0')
        len = strlen(strcpy(buf, attr->path));
    else
        len = sprintf(buf, "%s/%s", attr->path, msg->path);
    if (msg->eflag & _IO_CONNECT_EFLAG_DIR)
        strcpy(buf + len++, "/");
    if (msg->eflag & _IO_CONNECT_EFLAG_DOT)
        strcpy(buf + len++, ".");
    return buf;
}

void *hddMgrThreadBuffer(hddmgr_t *mgr, unsigned size) __asm__("FUN_08046e44");
void *hddMgrThreadBuffer(hddmgr_t *mgr, unsigned size)
{
    void *buf;
    unsigned cur;
    int errBuf;
    int errSize;

    if (mgr == NULL)
        return NULL;
    buf = pthread_getspecific(mgr->threadBuffKey);
    cur = (unsigned)pthread_getspecific(mgr->threadKey2);
    if (size > 0x4000)
        return NULL;
    if (size < 0x800)
        size = 0x800;
    if (buf == NULL || cur < size) {
        buf = realloc(buf, size);
        if (buf == NULL)
            size = 0;
        errBuf = pthread_setspecific(mgr->threadBuffKey, buf);
        errSize = pthread_setspecific(mgr->threadKey2, (void *)size);
        if (errBuf || errSize) {
            free(buf);
            return NULL;
        }
    }
    return buf;
}

int hddMgrXtypeSize(unsigned xtype) __asm__("FUN_08046eec");
int hddMgrXtypeSize(unsigned xtype)
{
    int ret;

    switch (xtype & _IO_XTYPE_MASK) {
    case _IO_XTYPE_NONE:
        ret = 0;
        break;
    case _IO_XTYPE_READCOND:
        ret = sizeof(struct _xtype_readcond);
        break;
    case _IO_XTYPE_OFFSET:
        ret = sizeof(struct _xtype_offset);
        break;
    default:
        ret = -1;
        break;
    }
    return ret;
}

int hddMgrOpen(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra)
{
    if (ctp == NULL || msg == NULL || handle == NULL)
        return ENOSYS;
    return iofunc_open_default(ctp, msg, &((hddmgr_t *)handle)->attr, extra);
}

int hddMgrRead(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
    int nonblock;
    int status;
    int ret;

    if (ctp == NULL || msg == NULL || ocb == NULL) {
        ret = ENOSYS;
    } else {
        status = iofunc_read_verify(ctp, msg, ocb, &nonblock);
        if (status != EOK) {
            ret = status;
        } else {
            _IO_SET_READ_NBYTES(ctp, 0);
            ret = _RESMGR_NPARTS(0);
        }
    }
    return ret;
}

int hddMgrWrite(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb)
{
    return ENOSYS;
}

int hddMgrCloseOcb(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
    if (ctp == NULL || ocb == NULL)
        return ENOSYS;
    iofunc_notify_remove(ctp, ((hddmgr_t *)ocb->hdr.attr->attr.mount)->notify);
    return iofunc_close_ocb_default(ctp, reserved, ocb);
}

int hddMgrNotify(resmgr_context_t *ctp, io_notify_t *msg, RESMGR_OCB_T *ocb)
{
    if (ctp == NULL || msg == NULL || ocb == NULL)
        return ENOSYS;
    return iofunc_notify(ctp, msg, ((hddmgr_t *)ocb->hdr.attr->attr.mount)->notify, _NOTIFY_COND_OUTPUT | _NOTIFY_COND_INPUT, NULL, NULL);
}

int hddMgrStat(resmgr_context_t *ctp, io_stat_t *msg, RESMGR_OCB_T *ocb)
{
    if (ctp == NULL || msg == NULL || ocb == NULL)
        return ENOSYS;
    return iofunc_stat_default(ctp, msg, ocb);
}

int hddMgrUnblock(resmgr_context_t *ctp, io_pulse_t *msg, RESMGR_OCB_T *ocb)
{
    int ret;
    int err;

    if (ctp == NULL || msg == NULL || ocb == NULL)
        return EINVAL;
    hddMgrLogInfo(0, "Unblocking. rcvid: %d, pulse < code: %d, sigval: 0x%x, scoid: 0x%x >", ctp->rcvid, msg->code, msg->value.sival_int, msg->scoid);
    if (iofunc_unblock_default(ctp, msg, ocb) == _RESMGR_DEFAULT) {
        ret = hddMgrRcvidListMark(ocb, msg->value.sival_int);
        if (ret > 0) {
            if (ret & 2) {
                err = ETIMEDOUT;
                if (msg->code != _PULSE_CODE_UNBLOCK)
                    err = EINTR;
                MsgError_r(ctp->rcvid, err);
                hddMgrLogInfo(0, "Unblocked rcvid: %d, with <%s>", ctp->rcvid, strerror(err));
            }
        } else if (ret < 0) {
            hddMgrLogError(0, "List error <%s> unblocking rcvid: %d. ", strerror(-ret), ctp->rcvid);
        }
    }
    return _RESMGR_NOREPLY;
}

int hddMgrCtlStop(hddmgr_ctl_t *ctl) __asm__("FUN_08047164");
int hddMgrCtlStop(hddmgr_ctl_t *ctl)
{
    if (ctl == NULL)
        return EINVAL;
    atomic_set(&ctl->stop, 1);
    return EOK;
}

int hddMgrMountOpen(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra)
{
    hddmgr_t *mgr = (hddmgr_t *)handle;
    char path[0x400];
    char name[0x400];
    IOFUNC_ATTR_T *dev;
    RESMGR_OCB_T *ocb;
    int err;
    unsigned responseLen = 0;

    if (ctp == NULL || msg == NULL || handle == NULL)
        return EINVAL;
    if (!hddMgrConnectFits(mgr, &msg->connect))
        return EMSGSIZE;
    if ((dev = hddMgrGetDev(mgr, ((struct _io_connect *)ctp->msg)->handle)) == NULL)
        return ENOSYS;
    if (hddMgrMountPath(dev, &msg->connect, path) == NULL)
        return ENOMEM;
    if (hddMgrConnectPath(dev, &msg->connect, name, sizeof(name)) == NULL)
        return ENOMEM;
    if ((ocb = (RESMGR_OCB_T *)mgr->mount.funcs->ocb_calloc(ctp, dev)) == NULL)
        return ENFILE;
    ocb->f20 = strdup(path);
    ocb->name = strdup(name);
    hddMgrClientCred(mgr, ctp, msg->connect.ioflag);
    err = (ocb->fd = _connect(0, ocb->f20, msg->connect.mode,
                              (msg->connect.ioflag & ~3) | ((msg->connect.ioflag - 1) & 3), msg->connect.sflag,
                              _IO_CONNECT_OPEN, 0, msg->connect.access, msg->connect.file_type,
                              msg->connect.extra_type, msg->connect.extra_type ? msg->connect.extra_len : 0, extra,
                              responseLen, NULL, NULL)) == -1 ? errno : EOK;
    hddMgrClientCred(mgr, NULL, 0);
    hddMgrTrace(mgr, 7, ctp, ocb->name, "OPEN accomplished with: %s.", strerror(err));
    if (err == EOK)
        err = iofunc_ocb_attach(ctp, msg, &ocb->hdr, dev, NULL);
    else
        mgr->mount.funcs->ocb_free(&ocb->hdr);
    return err;
}

int hddMgrMountUnlink(resmgr_context_t *ctp, io_unlink_t *msg, RESMGR_HANDLE_T *handle, void *reserved)
{
    hddmgr_t *mgr = (hddmgr_t *)handle;
    char path[0x400];
    char name[0x400];
    IOFUNC_ATTR_T *dev;
    int err;

    if (ctp == NULL || msg == NULL || handle == NULL)
        return EINVAL;
    if (!hddMgrConnectFits(mgr, &msg->connect))
        return EMSGSIZE;
    if ((dev = hddMgrGetDev(mgr, ((struct _io_connect *)ctp->msg)->handle)) == NULL)
        return ENOSYS;
    if (hddMgrMountPath(dev, &msg->connect, path) == NULL)
        return ENOMEM;
    if (hddMgrConnectPath(dev, &msg->connect, name, sizeof(name)) == NULL)
        return ENOMEM;
    hddMgrClientCred(mgr, ctp, msg->connect.ioflag);
    if ((S_ISDIR(msg->connect.mode) ? rmdir(path) : unlink(path)) == -1)
        err = errno;
    else
        err = EOK;
    hddMgrClientCred(mgr, NULL, 0);
    hddMgrTrace(mgr, 7, ctp, name, "UNLINK accomplished with: %s.", strerror(err));
    return err;
}

int hddMgrMountRename(resmgr_context_t *ctp, io_rename_t *msg, RESMGR_HANDLE_T *handle, io_rename_extra_t *extra)
{
    hddmgr_t *mgr = (hddmgr_t *)handle;
    char path[0x400];
    char to[0x400];
    IOFUNC_ATTR_T *dev;
    int err;

    if (ctp == NULL || msg == NULL || handle == NULL || extra == NULL)
        return EINVAL;
    if (!hddMgrConnectFits(mgr, &msg->connect))
        return EMSGSIZE;
    if ((dev = hddMgrGetDev(mgr, ((struct _io_connect *)ctp->msg)->handle)) == NULL)
        return ENOSYS;
    sprintf(path, *extra->path == 0 ? "%s" : "%s/%s", dev->f164, extra->path);
    if ((err = hddMgrAccessMode(mgr, ctp, path, NULL)) != EOK) {
        hddMgrTrace(mgr, 5, ctp, path, "RENAME. denied.");
        return err;
    }
    sprintf(path, *extra->path == 0 ? "%s" : "%s/%s", dev->path, extra->path);
    if (hddMgrMountPath(dev, &msg->connect, to) == NULL)
        return ENOMEM;
    hddMgrClientCred(mgr, ctp, msg->connect.ioflag);
    if (rename(path, to) == -1)
        err = errno;
    else
        err = EOK;
    hddMgrClientCred(mgr, NULL, 0);
    sprintf(path, *extra->path == 0 ? "%s" : "%s/%s", dev->f164, extra->path);
    hddMgrTrace(mgr, 7, ctp, path, "to: %s RENAME accomplished with: %s.", to, strerror(err));
    return err;
}

int hddMgrMountMknod(resmgr_context_t *ctp, io_mknod_t *msg, RESMGR_HANDLE_T *handle, void *reserved)
{
    hddmgr_t *mgr = (hddmgr_t *)handle;
    char path[0x400];
    char name[0x400];
    IOFUNC_ATTR_T *dev;
    int err;

    if (ctp == NULL || msg == NULL || handle == NULL)
        return EINVAL;
    if (!hddMgrConnectFits(mgr, &msg->connect))
        return EMSGSIZE;
    if ((dev = hddMgrGetDev(mgr, ((struct _io_connect *)ctp->msg)->handle)) == NULL)
        return ENOSYS;
    if (hddMgrMountPath(dev, &msg->connect, path) == NULL)
        return ENOMEM;
    if (hddMgrConnectPath(dev, &msg->connect, name, sizeof(name)) == NULL)
        return ENOMEM;
    hddMgrClientCred(mgr, ctp, msg->connect.ioflag);
    if (mknod(path, msg->connect.mode, msg->connect.file_type) == -1)
        err = errno;
    else
        err = EOK;
    hddMgrClientCred(mgr, NULL, 0);
    hddMgrTrace(mgr, 7, ctp, name, "MKNOD accomplished with: %s.", strerror(err));
    return err;
}

int hddMgrMountReadlink(resmgr_context_t *ctp, io_readlink_t *msg, RESMGR_HANDLE_T *handle, void *reserved)
{
    hddmgr_t *mgr = (hddmgr_t *)handle;
    IOFUNC_ATTR_T *dev;
    char path[1024];
    char name[1024];
    int err;
    int n;

    if (ctp == NULL || msg == NULL || handle == NULL)
        return EINVAL;
    if (!hddMgrConnectFits(mgr, &msg->connect))
        return EMSGSIZE;
    if ((dev = hddMgrGetDev(mgr, ((struct _io_connect *)ctp->msg)->handle)) == NULL)
        return ENOSYS;
    if (hddMgrMountPath(dev, &msg->connect, path) == NULL)
        return ENOMEM;
    if (hddMgrConnectPath(dev, &msg->connect, name, sizeof(name)) == NULL)
        return ENOMEM;
    hddMgrClientCred(mgr, ctp, msg->connect.ioflag);
    if ((n = readlink(path, (char *)(&msg->link_reply + 1),
                      ctp->msg_max_size - ctp->offset - sizeof(msg->link_reply))) == -1)
        err = errno;
    else
        err = EOK;
    hddMgrClientCred(mgr, NULL, 0);
    hddMgrTrace(mgr, 7, ctp, name, "READLINK accomplished with: %s.", strerror(err));
    return err != EOK ? err
                      : _RESMGR_PTR(ctp, &msg->link_reply,
                                    sizeof(msg->link_reply) + (msg->link_reply.path_len = n) + 1);
}

int hddMgrMountLink(resmgr_context_t *ctp, io_link_t *msg, RESMGR_HANDLE_T *handle, io_link_extra_t *extra)
{
    hddmgr_t *mgr = (hddmgr_t *)handle;
    char path[0x400];
    char name[0x400];
    IOFUNC_ATTR_T *dev;
    int err;

    if (ctp == NULL || msg == NULL || handle == NULL || extra == NULL)
        return EINVAL;
    if (!hddMgrConnectFits(mgr, &msg->connect))
        return EMSGSIZE;
    if ((dev = hddMgrGetDev(mgr, ((struct _io_connect *)ctp->msg)->handle)) == NULL)
        return ENOSYS;
    if (hddMgrMountPath(dev, &msg->connect, path) == NULL)
        return ENOMEM;
    if (hddMgrConnectPath(dev, &msg->connect, name, sizeof(name)) == NULL)
        return ENOMEM;
    hddMgrClientCred(mgr, ctp, msg->connect.ioflag);
    switch (msg->connect.extra_type) {
    case _IO_CONNECT_EXTRA_LINK:
        if (flink(((IOFUNC_OCB_T *)extra->ocb)->fd, path) == -1)
            err = errno;
        else
            err = EOK;
        break;
    case _IO_CONNECT_EXTRA_SYMLINK:
        if (symlink(extra->path, path) == -1)
            err = errno;
        else
            err = EOK;
        break;
    default:
        err = ENOSYS;
        break;
    }
    hddMgrClientCred(mgr, NULL, 0);
    hddMgrTrace(mgr, 7, ctp, name, "LINK accomplished with: %s.", strerror(err));
    return err;
}

int hddMgrMountConnectUnblock(resmgr_context_t *ctp, io_pulse_t *msg, RESMGR_HANDLE_T *handle, void *reserved)
{
    if (ctp == NULL || msg == NULL || handle == NULL || reserved == NULL)
        return EINVAL;
    hddMgrTrace((hddmgr_t *)handle, 5, ctp, "", "UNBLOCK_CONNECT.");
    return _RESMGR_NOREPLY;
}

int hddMgrMountMount(resmgr_context_t *ctp, io_mount_t *msg, RESMGR_HANDLE_T *handle, io_mount_extra_t *extra)
{
    hddmgr_t *mgr = (hddmgr_t *)handle;
    char path[0x400];
    char *special;
    char *dir;
    IOFUNC_ATTR_T *dev;
    RESMGR_OCB_T *ocb;
    int err;

    if (ctp == NULL || msg == NULL || handle == NULL)
        return EINVAL;
    if (extra == NULL)
        return EINVAL;
    ocb = extra->extra.srv.ocb;
    if (ocb == NULL || ocb->f20 == NULL) {
        if ((dev = hddMgrGetDev(mgr, ((struct _io_connect *)ctp->msg)->handle)) == NULL)
            return ENOSYS;
        if (hddMgrMountPath(dev, &msg->connect, path) == NULL)
            return ENOMEM;
        dir = path;
        special = "";
    } else {
        special = ocb->f20;
        if (close(ocb->fd) == -1) {
            hddMgrLogError(0, "Can't close connection, used for mount. Error <%s>.", strerror(errno));
            return errno;
        }
        ocb->fd = -1;
        if (msg->connect.path[0] == '/') {
            dir = msg->connect.path;
        } else {
            path[0] = '/';
            path[1] = 0;
            strncat(path, msg->connect.path, msg->connect.path_len);
            dir = path;
        }
    }
    err = mount(special, dir, extra->flags, extra->extra.srv.type, extra->extra.srv.data,
                extra->datalen);
    if (err == -1)
        err = errno;
    else
        err = EOK;
    hddMgrTrace(mgr, 7, ctp, dir, "MOUNT '%s' to '%s' accomplished with: %s.", special, dir, strerror(err));
    return err;
}

#define MOUNT_CHUNK_MAX 0x4000

int hddMgrMountRead(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
    struct {
        io_read_t msg;
        struct _xtype_readcond xtype;
    } hdr;
    struct _msg_info info;
    hddmgr_t *mgr;
    io_read_t *buf = &hdr.msg;
    unsigned nbytes;
    unsigned done;
    int chunk;
    char *data;
    int hlen;
    int err;
    int n;
    int ret;

    if (ctp == NULL || msg == NULL || ocb == NULL)
        return EINVAL;
    if ((n = MsgInfo_r(ctp->rcvid, &info)) != EOK)
        hddMgrLogError(0, "hddMgrRead::MsgInfo_r: rcvid: %d, error: <%s>", ctp->rcvid, strerror(n));
    else if (info.flags & _NTO_MI_UNBLOCK_REQ)
        return EINTR;
    mgr = (hddmgr_t *)ocb->hdr.attr->attr.mount;
    nbytes = msg->i.nbytes;
    err = EOK;
    done = 0;
    if ((hlen = hddMgrXtypeSize(msg->i.xtype)) == -1)
        return ENOSYS;
    hlen += sizeof(msg->i);
    chunk = nbytes;
    if (nbytes > MOUNT_CHUNK_MAX)
        chunk = MOUNT_CHUNK_MAX;
    if (nbytes + hlen > ctp->msg_max_size) {
        if ((data = hddMgrThreadBuffer(mgr, chunk)) == NULL)
            return ENOMEM;
        memcpy(buf, msg, hlen);
    } else {
        buf = msg;
        data = (char *)msg + hlen;
        chunk = ctp->msg_max_size - hlen;
    }
    buf->i.combine_len = 0;
    buf->i.type = _IO_READ;
    while (done < nbytes) {
        buf->i.nbytes = nbytes - done;
        if (buf->i.nbytes > chunk)
            buf->i.nbytes = chunk;
        if ((err = MsgSend_r(ocb->fd, buf, hlen, data, buf->i.nbytes)) < 0)
            break;
        if (err == 0)
            break;
        buf->i.nbytes = err;
        if ((err = resmgr_msgwrite(ctp, data, err, done)) < 0) {
            err = -errno;
            break;
        }
        done += err;
        if ((msg->i.xtype & _IO_XTYPE_MASK) == _IO_XTYPE_OFFSET)
            ((struct _xtype_offset *)(&buf->i + 1))->offset += buf->i.nbytes;
        if ((n = MsgInfo_r(ctp->rcvid, &info)) != EOK) {
            hddMgrLogError(0, "hddMgrRead::MsgInfo_r: rcvid: %d, error: <%s>", ctp->rcvid, strerror(n));
        } else if (info.flags & _NTO_MI_UNBLOCK_REQ) {
            err = EOK;
            break;
        }
    }
    if (err < 0 && done == 0)
        ret = -err;
    else
        ret = EOK;
    hddMgrTrace(mgr, 7, ctp, ocb->name, "READ (%dbytes) accomplished with: %s.", done, strerror(ret));
    if (ret != EOK)
        return ret;
    MsgReply_r(ctp->rcvid, done, NULL, 0);
    return _RESMGR_NOREPLY;
}

int hddMgrMountWrite(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb)
{
    struct _msg_info info;
    hddmgr_t *mgr;
    io_write_t *buf;
    char *data;
    unsigned nbytes;
    unsigned chunk;
    unsigned done;
    int hlen;
    int err;
    int n;

    if (ctp == NULL || msg == NULL || ocb == NULL)
        return EINVAL;
    if ((n = MsgInfo_r(ctp->rcvid, &info)) != EOK)
        hddMgrLogError(0, "hddMgrWrite::MsgInfo_r: rcvid: %d, error: <%s>", ctp->rcvid, strerror(n));
    else if (info.flags & _NTO_MI_UNBLOCK_REQ)
        return EINTR;
    mgr = (hddmgr_t *)ocb->hdr.attr->attr.mount;
    nbytes = msg->i.nbytes;
    err = EOK;
    if ((hlen = hddMgrXtypeSize(msg->i.xtype)) == -1)
        return ENOSYS;
    hlen += sizeof(msg->i);
    chunk = nbytes + hlen;
    if (chunk > MOUNT_CHUNK_MAX)
        chunk = MOUNT_CHUNK_MAX;
    if (chunk > ctp->msg_max_size) {
        if ((buf = hddMgrThreadBuffer(mgr, chunk)) == NULL)
            return ENOMEM;
        memcpy(buf, msg, hlen);
    } else {
        buf = msg;
    }
    data = (char *)buf + hlen;
    buf->i.combine_len = 0;
    buf->i.type = _IO_WRITE;
    done = 0;
    while (done < nbytes) {
        if (chunk > ctp->msg_max_size) {
            if ((err = resmgr_msgread(ctp, data, chunk - hlen, done + hlen)) == -1) {
                err = -errno;
                break;
            }
            buf->i.nbytes = err;
        }
        if ((err = MsgSend_r(ocb->fd, buf, buf->i.nbytes + hlen, NULL, 0)) < 0)
            break;
        n = buf->i.nbytes;
        done += n;
        if ((msg->i.xtype & _IO_XTYPE_MASK) == _IO_XTYPE_OFFSET)
            ((struct _xtype_offset *)(&buf->i + 1))->offset += n;
        if (err != n)
            break;
        if ((n = MsgInfo_r(ctp->rcvid, &info)) != EOK) {
            hddMgrLogError(0, "hddMgrWrite::MsgInfo_r: rcvid: %d, error: <%s>", ctp->rcvid, strerror(n));
        } else if (info.flags & _NTO_MI_UNBLOCK_REQ) {
            err = EOK;
            break;
        }
    }
    ctp->status = done;
    if (err < 0 && done == 0)
        err = -err;
    else
        err = EOK;
    hddMgrTrace(mgr, 7, ctp, ocb->name, "WRITE %d bytes accomplished with: %s.", done, strerror(err));
    return err;
}

int hddMgrMountCloseOcb(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
    hddmgr_t *mgr;
    int err;

    err = EOK;
    if (ctp == NULL || ocb == NULL) {
        hddMgrLogError(0, "hddmgr_close_ocb: INVALID pointer.");
        return EINVAL;
    }
    mgr = (hddmgr_t *)ocb->hdr.attr->attr.mount;
    iofunc_ocb_detach(ctp, ocb);
    if (!(ocb->hdr.flags & IOFUNC_OCB_MMAP) && ocb->fd != -1) {
        if (close(ocb->fd) == -1)
            err = errno;
    }
    if (ctp->rcvid == 0) {
        hddMgrTrace(mgr, 7, ctp, ocb->name, "CLOSE_OCB ( delayed ) accomplished with: %s.", strerror(err));
        err = _RESMGR_NOREPLY;
    } else {
        hddMgrTrace(mgr, 7, ctp, ocb->name, "CLOSE_OCB accomplished with: %s.", strerror(err));
    }
    ocb->fd = -1;
    mgr->mount.funcs->ocb_free(ocb);
    return err;
}

int hddMgrMountStat(resmgr_context_t *ctp, io_stat_t *msg, RESMGR_OCB_T *ocb)
{
    hddmgr_t *mgr;
    int err;

    if (ctp == NULL || msg == NULL || ocb == NULL)
        return EINVAL;
    mgr = (hddmgr_t *)ocb->hdr.attr->attr.mount;
    err = fstat(ocb->fd, &msg->o);
    hddMgrTrace(mgr, 7, ctp, ocb->name, "STAT accomplished with: %s.", strerror(err));
    return err != EOK ? err : _RESMGR_PTR(ctp, &msg->o, sizeof(msg->o));
}

int hddMgrMountNotify(resmgr_context_t *ctp, io_notify_t *msg, RESMGR_OCB_T *ocb)
{
    hddmgr_t *mgr;

    if (ctp == NULL || msg == NULL || ocb == NULL)
        return EINVAL;
    mgr = (hddmgr_t *)ocb->hdr.attr->attr.mount;
    hddMgrTrace(mgr, 7, ctp, ocb->name, "NOTIFY accomplished with: %s.", strerror(EOK));
    return EOK;
}

int hddMgrMountDevctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
    hddmgr_t *mgr;
    int combine;
    unsigned dcmd;
    void *data;
    int ret;

    if (ctp == NULL || msg == NULL || ocb == NULL)
        return EINVAL;
    mgr = (hddmgr_t *)ocb->hdr.attr->attr.mount;
    dcmd = msg->i.dcmd;
    combine = (msg->i.combine_len & _IO_COMBINE_FLAG) != 0;
    if (msg->i.nbytes > ctp->msg_max_size - ctp->offset - sizeof(msg->i)) {
        if ((data = hddMgrThreadBuffer(mgr, msg->i.nbytes)) == NULL)
            return ENOMEM;
        if (dcmd & DEVDIR_TO) {
            if (resmgr_msgread(ctp, data, msg->i.nbytes, sizeof(msg->i)) == -1)
                return errno;
        }
    } else {
        data = _DEVCTL_DATA(msg->i);
    }
    hddMgrClientCred(mgr, ctp, ocb->hdr.ioflag);
    ret = devctl(ocb->fd, dcmd, data, msg->i.nbytes, &msg->o.ret_val);
    hddMgrClientCred(mgr, NULL, 0);
    if (ret == EOK && (dcmd & DEVDIR_FROM)) {
        if (resmgr_msgwrite(ctp, data, msg->i.nbytes, sizeof(msg->o)) == -1)
            return errno;
    }
    hddMgrTrace(mgr, 7, ctp, ocb->name, "DEVCTL (0x%x) accomplished with: %s.", msg->i.dcmd, strerror(ret));
    if (combine || ret != EOK)
        return ret;
    SETIOV(ctp->iov, &msg->o, sizeof(msg->o));
    return _RESMGR_NPARTS(1);
}

int hddMgrUnblockMatch(resmgr_context_t *ctp, resmgr_context_t *queued, void *arg, int *where)
    __asm__("FUN_080482f4");
int hddMgrUnblockMatch(resmgr_context_t *ctp, resmgr_context_t *queued, void *arg, int *where)
{
    int ret = EOK;
    int rcvid;

    if (ctp == NULL || queued == NULL || arg == NULL || where == NULL) {
        ret = EINVAL;
    } else {
        rcvid = ctp->rcvid;
        if (queued->rcvid == rcvid) {
            if (((struct _io_connect *)queued->msg)->type == _IO_CLOSE)
                *where = 2;
            else
                *where = 1;
            ret = -5;
        }
    }
    return ret;
}

enum { UNBLOCK_RESMGR = 1, UNBLOCK_QUEUE, UNBLOCK_PROCESSING };

int hddMgrMountUnblock(resmgr_context_t *ctp, io_pulse_t *msg, RESMGR_OCB_T *ocb)
{
    hddmgr_t *mgr;
    const char *where;
    unsigned state;
    int err = EOK;
    int ret;

    if (ctp == NULL || msg == NULL || ocb == NULL)
        return EINVAL;
    __asm__ ("" : "+r" (err));
    mgr = (hddmgr_t *)ocb->hdr.attr->attr.mount;
    if (iofunc_unblock_default(ctp, msg, &ocb->hdr) == _RESMGR_DEFAULT) {
        for (;;) {
            ret = hddMgrQueueForEach(hddMgrQueue, ctp, (void *)hddMgrUnblockMatch);
            if (ret != EOK) {
                if (ret == -5) {
                    state = UNBLOCK_QUEUE;
                    err = MsgError_r(ctp->rcvid, EINTR);
                    break;
                }
                if (ret != EINTR) {
                    hddMgrLogError(0, "Fatal: Error traversing queue <%s>.", strerror(ret));
                    hddMgrPulseCount++;
                }
            } else {
                state = UNBLOCK_PROCESSING;
                err = EOK;
                break;
            }
        }
    } else {
        state = UNBLOCK_RESMGR;
    }
    switch (state) {
    case UNBLOCK_RESMGR:
        where = "resmgr lib";
        break;
    case UNBLOCK_QUEUE:
        where = "msg queue";
        break;
    case UNBLOCK_PROCESSING:
        where = "processing";
        break;
    default:
        where = "no match found";
        break;
    }
    hddMgrTrace(mgr, 5, ctp, ocb->name, "UNBLOCK_IO accomplished on [%s] with: %s .", where, strerror(err));
    return _RESMGR_NOREPLY;
}

int hddMgrMountPathconf(resmgr_context_t *ctp, io_pathconf_t *msg, RESMGR_OCB_T *ocb)
{
    hddmgr_t *mgr;
    long value;
    int err;

    if (ctp == NULL || msg == NULL || ocb == NULL)
        return EINVAL;
    err = EOK;
    mgr = (hddmgr_t *)ocb->hdr.attr->attr.mount;
    if ((value = fpathconf(ocb->fd, msg->i.name)) == -1)
        err = errno;
    _IO_SET_PATHCONF_VALUE(ctp, value);
    hddMgrTrace(mgr, 7, ctp, ocb->name, "PATHCONF accomplished with: %s.", strerror(err));
    return err;
}

int hddMgrMountLseek(resmgr_context_t *ctp, io_lseek_t *msg, RESMGR_OCB_T *ocb)
{
    hddmgr_t *mgr;
    int combine;
    int err;

    if (ctp == NULL || msg == NULL || ocb == NULL)
        return EINVAL;
    mgr = (hddmgr_t *)ocb->hdr.attr->attr.mount;
    combine = (msg->i.combine_len & _IO_COMBINE_FLAG) != 0;
    err = EOK;
    if ((int)(msg->o = lseek64(ocb->fd, msg->i.offset, msg->i.whence)) == -1)
        err = errno;
    hddMgrTrace(mgr, 7, ctp, ocb->name, "LSEEK accomplished with: %s.", strerror(err));
    if (combine || err != EOK)
        return err;
    SETIOV(ctp->iov, &msg->o, sizeof(msg->o));
    return _RESMGR_NPARTS(1);
}

int hddMgrMountChmod(resmgr_context_t *ctp, io_chmod_t *msg, RESMGR_OCB_T *ocb)
{
    hddmgr_t *mgr;
    int err;

    if (ctp == NULL || msg == NULL || ocb == NULL)
        return EINVAL;
    mgr = (hddmgr_t *)ocb->hdr.attr->attr.mount;
    hddMgrClientCred(mgr, ctp, ocb->hdr.ioflag);
    if (fchmod(ocb->fd, msg->i.mode) == -1)
        err = errno;
    else
        err = EOK;
    hddMgrClientCred(mgr, NULL, 0);
    hddMgrTrace(mgr, 7, ctp, ocb->name, "CHMOD accomplished with: %s.", strerror(err));
    return err;
}

int hddMgrMountChown(resmgr_context_t *ctp, io_chown_t *msg, RESMGR_OCB_T *ocb)
{
    hddmgr_t *mgr;
    int err;

    if (ctp == NULL || msg == NULL || ocb == NULL)
        return EINVAL;
    mgr = (hddmgr_t *)ocb->hdr.attr->attr.mount;
    hddMgrClientCred(mgr, ctp, ocb->hdr.ioflag);
    if (fchown(ocb->fd, msg->i.uid, msg->i.gid) == -1)
        err = errno;
    else
        err = EOK;
    hddMgrClientCred(mgr, NULL, 0);
    hddMgrTrace(mgr, 7, ctp, ocb->name, "CHOWN accomplished with: %s.", strerror(err));
    return err;
}

int hddMgrMountUtime(resmgr_context_t *ctp, io_utime_t *msg, RESMGR_OCB_T *ocb)
{
    hddmgr_t *mgr;
    int err;

    if (ctp == NULL || msg == NULL || ocb == NULL)
        return EINVAL;
    mgr = (hddmgr_t *)ocb->hdr.attr->attr.mount;
    hddMgrClientCred(mgr, ctp, ocb->hdr.ioflag);
    if (futime(ocb->fd, msg->i.cur_flag ? NULL : &msg->i.times) == -1)
        err = errno;
    else
        err = EOK;
    hddMgrClientCred(mgr, NULL, 0);
    hddMgrTrace(mgr, 7, ctp, ocb->name, "UTIME accomplished with: %s.", strerror(err));
    return err;
}

int hddMgrMountOpenfd(resmgr_context_t *ctp, io_openfd_t *msg, RESMGR_OCB_T *ocb)
{
    struct _io_connect connect;
    hddmgr_t *mgr;
    IOFUNC_OCB_T *nocb;
    int err;

    if (ctp == NULL || msg == NULL || ocb == NULL)
        return EINVAL;
    mgr = (hddmgr_t *)ocb->hdr.attr->attr.mount;
    memset(&connect, 0, sizeof(connect));
    connect.ioflag = msg->i.ioflag & (_IO_FLAG_RD | _IO_FLAG_WR | O_APPEND | O_DSYNC | O_SYNC | O_RSYNC | O_NONBLOCK |
                                      O_TRUNC | O_LARGEFILE);
    connect.sflag = msg->i.sflag;
    connect.access = ocb->hdr.ioflag & (_IO_FLAG_RD | _IO_FLAG_WR);
    if ((nocb = mgr->mount.funcs->ocb_calloc(ctp, ocb->hdr.attr)) == NULL)
        return ENFILE;
    nocb->f20 = strdup(ocb->f20);
    nocb->name = strdup(ocb->name);
    nocb->flags = ocb->flags;
    hddMgrClientCred(mgr, ctp, ocb->hdr.ioflag);
    if ((nocb->fd = sopenfd(ocb->fd, (msg->i.ioflag & ~3) | ((msg->i.ioflag - 1) & 3), msg->i.sflag)) == -1)
        err = errno;
    else
        err = EOK;
    hddMgrClientCred(mgr, NULL, 0);
    if (err == EOK)
        err = iofunc_ocb_attach(ctp, (io_open_t *)&connect, nocb, ocb->hdr.attr, NULL);
    else
        mgr->mount.funcs->ocb_free(nocb);
    hddMgrTrace(mgr, 7, ctp, ocb->name, "OPENFD accomplished with: %s.", strerror(err));
    return err;
}

int hddMgrMountFdinfo(resmgr_context_t *ctp, io_fdinfo_t *msg, RESMGR_OCB_T *ocb)
{
    hddmgr_t *mgr;
    int len;
    int err;
    int n;

    if (ctp == NULL || msg == NULL || ocb == NULL)
        return EINVAL;
    mgr = (hddmgr_t *)ocb->hdr.attr->attr.mount;
    len = msg->i.path_len;
    err = (n = iofdinfo(ocb->fd, msg->i.flags, &msg->o.info, (char *)(&msg->o + 1),
                        ctp->msg_max_size - ctp->offset - sizeof(msg->o))) == -1 ? errno : EOK;
    _IO_SET_FDINFO_LEN(ctp, n);
    hddMgrTrace(mgr, 7, ctp, ocb->name, "FDINFO accomplished with: %s.", strerror(err));
    return err != EOK ? err : _RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + (len < n ? len : n));
}

int hddMgrMountLock(resmgr_context_t *ctp, io_lock_t *msg, RESMGR_OCB_T *ocb)
{
    hddmgr_t *mgr;
    int err;

    if (ctp == NULL || msg == NULL || ocb == NULL)
        return EINVAL;
    mgr = (hddmgr_t *)ocb->hdr.attr->attr.mount;
    err = EOK;
    if (fcntl(ocb->fd, msg->i.subtype, (struct flock *)(&msg->i + 1)) == -1)
        err = errno;
    hddMgrTrace(mgr, 7, ctp, ocb->name, "LOCK accomplished with: %s.", strerror(err));
    if (err != EOK)
        return err;
    SETIOV(ctp->iov, msg, sizeof(msg->o) + sizeof(struct flock));
    return _RESMGR_NPARTS(1);
}

int hddMgrMountSpace(resmgr_context_t *ctp, io_space_t *msg, RESMGR_OCB_T *ocb)
{
    hddmgr_t *mgr;
    int combine;
    int err;

    if (ctp == NULL || msg == NULL || ocb == NULL)
        return EINVAL;
    mgr = (hddmgr_t *)ocb->hdr.attr->attr.mount;
    combine = (msg->i.combine_len & _IO_COMBINE_FLAG) != 0;
    if (MsgSend(ocb->fd, msg, sizeof(msg->i), &msg->o, sizeof(msg->o)) == -1)
        err = errno;
    else
        err = EOK;
    hddMgrTrace(mgr, 7, ctp, ocb->name, "SPACE accomplished with: %s.", strerror(err));
    return combine || err != EOK ? err : _RESMGR_PTR(ctp, &msg->o, sizeof(msg->o));
}

int hddMgrMountMmap(resmgr_context_t *ctp, io_mmap_t *msg, RESMGR_OCB_T *ocb)
{
    hddmgr_t *mgr;
    IOFUNC_OCB_T *nocb;
    int ret;

    if (ctp == NULL || msg == NULL || ocb == NULL)
        return EINVAL;
    mgr = (hddmgr_t *)ocb->hdr.attr->attr.mount;
    ret = iofunc_mmap(ctp, msg, ocb, &ocb->hdr.attr->attr);
    if (ret <= 0) {
        free(ocb->hdr.attr->attr.mmap_list);
        ocb->hdr.attr->attr.mmap_list = NULL;
        if ((nocb = _resmgr_ocb(ctp, &ctp->info)) != NULL) {
            free(nocb->f20);
            free(nocb->name);
            nocb->f20 = strdup(ocb->f20);
            nocb->name = strdup(ocb->name);
            nocb->fd = ocb->fd;
            nocb->flags = ocb->flags;
        }
    }
    hddMgrTrace(mgr, 7, ctp, ocb->name, "MMAP accomplished with: %s.", strerror(ret < 0 ? 0 : ret));
    return ret;
}

int hddMgrMountMsg(resmgr_context_t *ctp, io_msg_t *msg, RESMGR_OCB_T *ocb)
{
    hddmgr_t *mgr;

    if (ctp == NULL || msg == NULL || ocb == NULL)
        return EINVAL;
    mgr = (hddmgr_t *)ocb->hdr.attr->attr.mount;
    hddMgrTrace(mgr, 5, ctp, ocb->name, "MSG.");
    return ENOSYS;
}

int hddMgrMountDup(resmgr_context_t *ctp, io_dup_t *msg, RESMGR_OCB_T *ocb)
{
    hddmgr_t *mgr;

    if (ctp == NULL || msg == NULL || ocb == NULL)
        return EINVAL;
    mgr = (hddmgr_t *)ocb->hdr.attr->attr.mount;
    hddMgrTrace(mgr, 5, ctp, ocb->name, "DUP.");
    return EOK;
}

int hddMgrMountCloseDup(resmgr_context_t *ctp, io_close_t *msg, RESMGR_OCB_T *ocb)
{
    hddmgr_t *mgr;
    int ret;

    if (ctp == NULL || msg == NULL || ocb == NULL)
        return EINVAL;
    mgr = (hddmgr_t *)ocb->hdr.attr->attr.mount;
    ret = iofunc_close_dup_default(ctp, msg, ocb);
    hddMgrTrace(mgr, 7, ctp, ocb->name, "CLOSE_DUP accomplished with: %s.", strerror(ret));
    return ret;
}

int hddMgrMountLockOcb(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
    if (ctp == NULL || ocb == NULL)
        return EINVAL;
    return iofunc_lock_ocb_default(ctp, NULL, ocb);
}

int hddMgrMountUnlockOcb(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
    if (ctp == NULL || ocb == NULL)
        return EINVAL;
    return iofunc_unlock_ocb_default(ctp, NULL, ocb);
}

int hddMgrMountSync(resmgr_context_t *ctp, io_sync_t *msg, RESMGR_OCB_T *ocb)
{
    hddmgr_t *mgr;
    int err;

    if (ctp == NULL || msg == NULL || ocb == NULL)
        return EINVAL;
    mgr = (hddmgr_t *)ocb->hdr.attr->attr.mount;
    if ((msg->i.flag & O_SYNC ? fsync : fdatasync)(ocb->fd) == -1)
        err = errno;
    else
        err = EOK;
    hddMgrTrace(mgr, 7, ctp, ocb->name, "SYNC accomplished with: %s.", strerror(err));
    return err;
}

#include "helper.c"

extern fsm_iface_t hddMgrFsmIface __asm__("d_08057e08");

int helperLoadBitmaps(hddmgr_ctl_t *ctl) __asm__("FUN_0804975c");
int helperRemount(int set, unsigned *mode, const char *path) __asm__("FUN_08049818");

int hddMgrDevctlHandler(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08049b64");

static inline int helperGetPartitionInfo(dcmd_partition_t *info, unsigned mounted, int state, hddmgr_ctl_t *ctl)
{
    hddmgr_t *mgr = &hddMgr;
    struct hddmgr_part *p;
    int i = 0;
    int len;
    unsigned bit;
    unsigned flags = 0;
    int found = 0;
    char known;
    char dirty;

    if (info == NULL || info->index < 0 || state < 0 || state > HDDMGR_STATE_CHECKED)
        return EINVAL;
    info->name[sizeof(info->name) - 1] = 0;
    if (mgr->f4a8[0].parts != NULL) {
        if (info->index != 0) {
            p = mgr->f4a8[0].parts;
            do {
                i++;
                if (info->index == i) {
                    strncpy(info->name, p->dir, sizeof(info->name));
                    flags = p->flags;
                    found = 1;
                    break;
                }
                p = p->next;
            } while (p != NULL);
        } else {
            p = mgr->f4a8[0].parts;
            do {
                i++;
                if (p->dir != NULL && (len = strlen(p->dir)) != 0 && strncmp(info->name, p->dir, len) == 0) {
                    strncpy(info->name, p->dir, sizeof(info->name));
                    flags = p->flags;
                    found = 1;
                    break;
                }
                p = p->next;
            } while (p != NULL);
        }
    }
    if (found) {
        bit = 1 << (i - 1);
        known = 0;
        dirty = 0;
        if (mounted & bit)
            dirty = 1;
        if (flags & 2) {
            if (flags & 1) {
                dirty = 1;
                info->flags |= PARTITION_READ_WRITE;
            } else {
                dirty = 0;
                info->flags |= PARTITION_READ_ONLY;
            }
            known = 1;
        }
        if (state == HDDMGR_STATE_CHECKING) {
            if (ctl->f12[3] & bit) {
                if (known == 0)
                    dirty = 1;
                info->flags |= PARTITION_FORMAT;
                if (ctl->f12[4] & bit) {
                    info->flags |= PARTITION_FORMAT_OK;
                    if (known == 0)
                        dirty = 0;
                } else if (ctl->f12[5] & bit) {
                    info->flags |= PARTITION_FORMAT_FAILED;
                }
                known++;
            }
            if (ctl->f12[0] & bit) {
                if (known == 0)
                    dirty = 1;
                info->flags |= PARTITION_CHECK;
                if (ctl->f12[1] & bit) {
                    info->flags |= PARTITION_CHECK_OK;
                    if (known == 0)
                        dirty = 0;
                } else if (ctl->f12[2] & bit) {
                    info->flags |= PARTITION_CHECK_FAILED;
                }
                known++;
            }
        } else if (state == HDDMGR_STATE_CHECKED) {
            if (ctl->f12[0] & bit) {
                info->flags |= PARTITION_CHECK;
                if (ctl->f12[1] & bit)
                    info->flags |= PARTITION_CHECK_OK;
                else if (ctl->f12[2] & bit)
                    info->flags |= PARTITION_CHECK_FAILED;
            }
            if (ctl->f12[3] & bit) {
                info->flags |= PARTITION_FORMAT;
                if (ctl->f12[4] & bit)
                    info->flags |= PARTITION_FORMAT_OK;
                else if (ctl->f12[5] & bit)
                    info->flags |= PARTITION_FORMAT_FAILED;
            }
        }
        if (dirty)
            info->flags |= PARTITION_DIRTY;
        return EOK;
    }
    if (info->index > 0) {
        info->index = -1;
        return EOK;
    }
    return EINVAL;
}

static inline int helperGetFSInfo(dcmd_partition_t *info)
{
    struct statvfs64 st;
    int fd;
    unsigned long long used;
    int err;

    info->name[sizeof(info->name) - 1] = 0;
    if ((fd = open(info->name, O_RDONLY)) == -1) {
        hddMgrLogError(0, "helperGetFSInfo: open of <%s> failed with <%s>)", info->name, strerror(errno));
        return errno;
    }
    if (fstatvfs64(fd, &st) != -1) {
        used = st.f_blocks - st.f_bfree;
        info->fs.usedHigh = used >> 32;
        info->fs.usedLow = used;
        info->fs.freeHigh = st.f_bfree >> 32;
        info->fs.freeLow = st.f_bfree;
        info->fs.availHigh = st.f_bavail >> 32;
        info->fs.availLow = st.f_bavail;
        info->fs.blockSize = st.f_bsize;
        strncpy(info->fs.type, st.f_basetype, sizeof(info->fs.type));
        err = EOK;
    } else {
        err = errno;
        hddMgrLogError(0, "helperGetFSInfo: statvfs64 for <%s> failed with <%s>)", info->name, strerror(err));
    }
    close(fd);
    return err;
}

int hddMgrDevctlHandler(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
    hddmgr_t *mgr;
    dcmd_data_t *data;
    struct _msg_info info;
    unsigned id;
    unsigned flags;
    int value;
    int size;
    int ret;
    int errorLock;

    if (ctp == NULL || msg == NULL || ocb == NULL)
        return ENOSYS;
    mgr = (hddmgr_t *)ocb->hdr.attr->attr.mount;
    if ((ret = MsgInfo_r(ctp->rcvid, &info)) == EOK && info.flags & _NTO_MI_UNBLOCK_REQ)
        return EINTR;
    errorLock = hddMgrRcvidListAddItem(ocb, ctp->rcvid, &id);
    if (errorLock < 0) {
#line 4010
        assert(!(errorLock<0));
        hddMgrPulseCount++;
        return EINVAL;
    }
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
            data->state.state = fsmStateToClient(hddMgrFsmIface.state, 0);
            data->state.timestamp = hddMgrFsmIface.timestamp;
            data->state.conditions = fsmConditionsToClient(hddMgrFsmIface.conditions);
            size = sizeof(data->state);
            value = pthread_rwlock_unlock(&hddMgrFsmIface.lock);
        }
        break;
    case DCMD_HB_HDDMGR_GETSTATE_EXT:
        if (msg->i.nbytes == sizeof(data->stateExt)) {
            if ((ret = pthread_rwlock_rdlock(&hddMgrFsmIface.lock)) != EOK) {
                ret = ENOSYS;
                break;
            }
            memset(data, 0, sizeof(data->stateExt));
            data->stateExt.state = fsmStateToClient(hddMgrFsmIface.state, 0);
            data->stateExt.conditions = fsmConditionsToClient(hddMgrFsmIface.conditions);
            data->stateExt.timestamp = hddMgrFsmIface.timestamp;
            data->stateExt.timeLeft = hddMgrFsmIface.timeLeft;
            data->stateExt.nextState = fsmStateToClient(hddMgrFsmIface.nextState, 1);
            data->stateExt.lastConditions = fsmConditionsToClient(hddMgrFsmIface.lastConditions);
            size = sizeof(data->stateExt);
            value = pthread_rwlock_unlock(&hddMgrFsmIface.lock);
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
            value = pthread_rwlock_unlock(&hddMgrFsmIface.lock);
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
            value = pthread_rwlock_unlock(&hddMgrFsmIface.lock);
        }
        break;
    case DCMD_HB_HDDMGR_GETSTRATEGY:
        if (msg->i.nbytes == sizeof(data->strategy)) {
            memset(data, 0, sizeof(data->strategy));
            ret = EINVAL;
            if (hddMgrProcCacheName(mgr, ctp->info.pid, ctp->info.nd, &flags) != NULL) {
                value = 0;
                if (flags & STRATEGY_SUPPRESSED)
                    value |= STRATEGY_SUPPRESSED;
                else if (flags & STRATEGY_ADVISORY)
                    value |= STRATEGY_ADVISORY;
                else if (flags & STRATEGY_SUPERVISOR)
                    value |= STRATEGY_SUPERVISOR;
                data->strategy.value = value;
                size = sizeof(data->strategy);
                ret = EOK;
            }
        }
        break;
    case DCMD_HB_HDDMGR_GETDRVSTATUS:
        if (msg->i.nbytes == sizeof(data->driveStatus)) {
            if ((ret = pthread_rwlock_rdlock(&hddMgrFsmIface.lock)) != EOK) {
                ret = ENOSYS;
                break;
            }
            memset(data, 0, sizeof(data->driveStatus));
            data->driveStatus.failing = hddMgrFsmIface.smart.failing;
            data->driveStatus.alarms = hddMgrFsmIface.smart.alarms;
            data->driveStatus.timestamp = hddMgrFsmIface.smart.timestamp;
            size = sizeof(data->driveStatus);
            value = pthread_rwlock_unlock(&hddMgrFsmIface.lock);
        }
        break;
    case DCMD_HB_HDDMGR_GETDRVPARAMS:
        if (msg->i.nbytes == sizeof(data->driveParams)) {
            if ((ret = pthread_rwlock_rdlock(&hddMgrFsmIface.lock)) != EOK) {
                ret = ENOSYS;
                break;
            }
            memset(data, 0, sizeof(data->driveParams));
            data->driveParams.values[0] = hddMgrFsmIface.smart.startStop;
            data->driveParams.values[1] = hddMgrFsmIface.smart.reallocated;
            data->driveParams.values[2] = hddMgrFsmIface.smart.powerOnHours;
            data->driveParams.values[3] = hddMgrFsmIface.smart.loadedHours;
            data->driveParams.values[4] = hddMgrFsmIface.smart.powerCycle;
            data->driveParams.values[5] = hddMgrFsmIface.smart.loadCycle;
            data->driveParams.values[6] = hddMgrFsmIface.smart.powerOffRetract;
            data->driveParams.values[7] = hddMgrFsmIface.smart.readError;
            data->driveParams.values[8] = hddMgrFsmIface.smart.throughput;
            data->driveParams.values[9] = hddMgrFsmIface.smart.spinUpTime;
            data->driveParams.values[10] = hddMgrFsmIface.smart.seekError;
            data->driveParams.values[11] = hddMgrFsmIface.smart.seekTime;
            data->driveParams.values[12] = hddMgrFsmIface.smart.spinRetry;
            data->driveParams.values[13] = hddMgrFsmIface.smart.pendingSector;
            data->driveParams.maxTemp = hddMgrFsmIface.smart.maxTemp;
            data->driveParams.temp = hddMgrFsmIface.smart.temp;
            data->driveParams.timestamp = hddMgrFsmIface.smart.timestamp;
            size = sizeof(data->driveParams);
            value = pthread_rwlock_unlock(&hddMgrFsmIface.lock);
        }
        break;
    case DCMD_HB_HDDMGR_GETDRVSETTINGS:
        if (msg->i.nbytes == sizeof(data->driveSettings)) {
            memset(data, 0, sizeof(data->driveSettings));
            data->driveSettings.limits[0] = hddMgrCfg.startStop.warn;
            data->driveSettings.limits[1] = hddMgrCfg.startStop.crit;
            data->driveSettings.limits[2] = hddMgrCfg.reallocated.warn;
            data->driveSettings.limits[3] = hddMgrCfg.reallocated.crit;
            data->driveSettings.limits[4] = hddMgrCfg.powerOnHours.warn;
            data->driveSettings.limits[5] = hddMgrCfg.powerOnHours.crit;
            data->driveSettings.limits[6] = hddMgrCfg.loadedHours.warn;
            data->driveSettings.limits[7] = hddMgrCfg.loadedHours.crit;
            data->driveSettings.limits[8] = hddMgrCfg.powerCycle.warn;
            data->driveSettings.limits[9] = hddMgrCfg.powerCycle.crit;
            data->driveSettings.limits[10] = hddMgrCfg.loadCycle.warn;
            data->driveSettings.limits[11] = hddMgrCfg.loadCycle.crit;
            data->driveSettings.limits[12] = hddMgrCfg.powerOffRetract.warn;
            data->driveSettings.limits[13] = hddMgrCfg.powerOffRetract.crit;
            data->driveSettings.limits[14] = hddMgrCfg.readError.warn;
            data->driveSettings.limits[15] = hddMgrCfg.readError.crit;
            data->driveSettings.limits[16] = hddMgrCfg.throughput.warn;
            data->driveSettings.limits[17] = hddMgrCfg.throughput.crit;
            data->driveSettings.limits[18] = hddMgrCfg.spinUpTime.warn;
            data->driveSettings.limits[19] = hddMgrCfg.spinUpTime.crit;
            data->driveSettings.limits[20] = hddMgrCfg.seekError.warn;
            data->driveSettings.limits[21] = hddMgrCfg.seekError.crit;
            data->driveSettings.limits[22] = hddMgrCfg.seekTime.warn;
            data->driveSettings.limits[23] = hddMgrCfg.seekTime.crit;
            data->driveSettings.limits[24] = hddMgrCfg.spinRetry.warn;
            data->driveSettings.limits[25] = hddMgrCfg.spinRetry.crit;
            data->driveSettings.limits[26] = hddMgrCfg.pendingSector.warn;
            data->driveSettings.limits[27] = hddMgrCfg.pendingSector.crit;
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
            hddMgrFsmIface.loadedHeight = data->setHeight.value;
            hddMgrFsmIface.heightValid = 1;
            size = sizeof(data->setHeight);
            value = pthread_rwlock_unlock(&hddMgrFsmIface.lock);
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
            value = pthread_rwlock_unlock(&hddMgrFsmIface.lock);
        }
        break;
    case DCMD_HB_HDDMGR_GETPATHSTRATEGY:
        if (msg->i.nbytes == sizeof(data->path)) {
            errorLock = hddMgrLockMountpt(mgr);
#line 4347
            assert(0 == errorLock);
            value = hddMgrPrefixFind(mgr, data->path.path, &flags);
            errorLock = hddMgrUnlockMountpt(mgr);
#line 4351
            assert(0 == errorLock);
            if (value == EOK) {
                value = 0;
                if (flags & STRATEGY_SUPPRESSED)
                    value |= STRATEGY_SUPPRESSED;
                else if (flags & STRATEGY_ADVISORY)
                    value |= STRATEGY_ADVISORY;
                data->path.value = value;
                size = sizeof(data->path);
                ret = EOK;
            } else {
                ret = EINVAL;
            }
        }
        break;
    case DCMD_HB_HDDMGR_SETPATHSTRATEGY:
        if (msg->i.nbytes == sizeof(data->path)) {
            errorLock = hddMgrLockMountpt(mgr);
#line 4383
            assert(0 == errorLock);
            value = hddMgrPrefixFind(mgr, data->path.path, &flags);
            errorLock = hddMgrUnlockMountpt(mgr);
#line 4387
            assert(0 == errorLock);
            if (value == -1) {
                ret = ENOENT;
                break;
            }
            if (value != EOK) {
                ret = EINVAL;
                break;
            }
            if ((flags & STRATEGY_PATH) == 0) {
                ret = EPERM;
                break;
            }
            flags &= ~(STRATEGY_ADVISORY | STRATEGY_SUPPRESSED);
            value = data->path.value;
            if (value & STRATEGY_SUPPRESSED)
                flags |= STRATEGY_SUPPRESSED;
            else if (value & STRATEGY_ADVISORY)
                flags |= STRATEGY_ADVISORY;
            errorLock = hddMgrLockMountpt(mgr);
#line 4416
            assert(!errorLock);
            value = hddMgrPrefixSet(mgr, data->path.path, flags);
            errorLock = hddMgrUnlockMountpt(mgr);
#line 4419
            assert(!errorLock);
            if (value != EOK) {
                ret = EINVAL;
                break;
            }
            size = sizeof(data->path);
            ret = EOK;
        }
        break;
    case DCMD_HB_HDDMGR_GETDRIVEIDENTITY:
        if (msg->i.nbytes == sizeof(data->identity)) {
            memset(data, 0, sizeof(data->identity));
            if ((ret = pthread_rwlock_wrlock(&hddMgrFsmIface.lock)) != EOK) {
                ret = ENOSYS;
                break;
            }
            value = eideReadModel(&hddMgrEide, data->identity.model, EIDE_MODEL_SIZE);
            if (value != EOK)
                data->identity.model[0] = 0;
            else
                size++;
            value = pthread_rwlock_unlock(&hddMgrFsmIface.lock);
            if ((ret = pthread_rwlock_wrlock(&hddMgrFsmIface.lock)) != EOK) {
                ret = ENOSYS;
                break;
            }
            value = eideReadSerial(&hddMgrEide, data->identity.serial, EIDE_SERIAL_SIZE);
            if (value != EOK)
                data->identity.serial[0] = 0;
            else
                size++;
            value = pthread_rwlock_unlock(&hddMgrFsmIface.lock);
            if ((ret = pthread_rwlock_wrlock(&hddMgrFsmIface.lock)) != EOK) {
                ret = ENOSYS;
                break;
            }
            value = eideReadFirmware(&hddMgrEide, data->identity.firmware, EIDE_FIRMWARE_SIZE);
            if (value != EOK)
                data->identity.firmware[0] = 0;
            else
                size++;
            value = pthread_rwlock_unlock(&hddMgrFsmIface.lock);
            ret = EOK;
            if (size != 3)
                ret = EIO;
            size = sizeof(data->identity);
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
            if (hddMgrProcCacheName(mgr, ctp->info.pid, ctp->info.nd, &flags) != NULL) {
                if (flags & STRATEGY_SUPERVISOR) {
                    errorLock = hddMgrLockMountpt(mgr);
#line 4550
                    assert(!errorLock);
                    value = hddMgrPrefixFind(mgr, data->setState.path, &flags);
                    errorLock = hddMgrUnlockMountpt(mgr);
#line 4555
                    assert(!errorLock);
                    if (value != EOK) {
                        ret = EINVAL;
                        break;
                    }
                }
                if (flags & STRATEGY_SUPPRESSED || flags & STRATEGY_ADVISORY) {
                    if ((ret = pthread_rwlock_wrlock(&hddMgrFsmIface.lock)) != EOK) {
                        pthread_rwlock_unlock(&hddMgrFsmIface.lock);
                        ret = ENOSYS;
                        break;
                    }
                    if (hddMgrFsmIface.requestValid != 0) {
                        ret = EAGAIN;
                    } else if (data->setState.release == 0) {
                        hddMgrFsmIface.requestValid = 1;
                        hddMgrFsmIface.request = 3;
                    }
                    value = pthread_rwlock_unlock(&hddMgrFsmIface.lock);
                } else {
                    ret = EPERM;
                }
            } else {
                ret = EINVAL;
            }
        }
        break;
    case DCMD_HB_HDDMGR_GETPATHINSCOPE:
        if (msg->i.nbytes == sizeof(data->path)) {
            value = hddMgrPathAttached(data->path.path);
            if (value > 0) {
                ret = value;
            } else {
                data->path.value = value == 0;
                size = sizeof(data->path);
                ret = EOK;
            }
        }
        break;
    case DCMD_HB_HDDMGR_GETDRIVESTATUS:
        if (msg->i.nbytes == sizeof(data->powerMode)) {
            memset(data, 0, sizeof(data->powerMode));
            ret = eideGetPowerMode(&hddMgrEide, (unsigned *)&value);
            data->powerMode.value = EIDE_PMODE_UNKNOWN;
            if (ret == EOK) {
                switch (value) {
                case EIDE_PMODE_ACTIVE:
                case EIDE_PMODE_IDLE:
                    data->powerMode.value = 0;
                    break;
                case EIDE_PMODE_STANDBY:
                    data->powerMode.value = 1;
                    break;
                }
            }
            size = sizeof(data->powerMode);
        }
        break;
    case DCMD_HB_HDDMGR_GETDRIVEREADY:
        if (msg->i.nbytes == sizeof(data->ready)) {
            memset(data, 0, sizeof(data->ready));
            ret = eideGetSmartStatus(&hddMgrEide, &value);
            data->ready.value = 1;
            if (ret == EOK)
                data->ready.value = value;
            size = sizeof(data->ready);
        }
        break;
    case DCMD_HB_HDDMGR_GETSMARTTHRESHOLDS:
        if (msg->i.nbytes == sizeof(data->sector)) {
            memset(data, 0, sizeof(data->sector));
            ret = eideReadSmartData(&hddMgrEide, data->sector, sizeof(data->sector));
            size = sizeof(data->sector);
        }
        break;
    case DCMD_HB_HDDMGR_GETSMARTDATA:
        if (msg->i.nbytes == sizeof(data->sector)) {
            memset(data, 0, sizeof(data->sector));
            ret = eideReadSmartThresholds(&hddMgrEide, data->sector, sizeof(data->sector));
            size = sizeof(data->sector);
        }
        break;
    case DCMD_HB_HDDMGR_GETSMARTLOG:
        if (msg->i.nbytes == sizeof(data->smartLog)) {
            value = data->smartLog.sector;
            memset(data, 0, sizeof(data->smartLog));
            ret = eideReadSmartLog(&hddMgrEide, value, data->smartLog.data, sizeof(data->smartLog.data));
            size = sizeof(data->smartLog);
        }
        break;
    case DCMD_HB_HDDMGR_EXECUTEDIAGNOSTICS:
        if (msg->i.nbytes == sizeof(data->diagnostics)) {
            value = data->diagnostics.test;
            memset(data, 0, sizeof(data->diagnostics));
            ret = EINVAL;
            switch (value) {
            case 0:
                ret = eideDiagnostics(&hddMgrEide, &data->diagnostics.result);
                break;
            case 1:
                ret = eideSmartDiagnostics(&hddMgrEide, 1, &data->diagnostics.result);
                break;
            case 2:
                ret = eideSmartDiagnostics(&hddMgrEide, 2, &data->diagnostics.result);
                break;
            case 3:
                ret = eideSmartDiagnostics(&hddMgrEide, 0x7f, &data->diagnostics.result);
                break;
            case 4:
                ret = eideSmartDiagnostics(&hddMgrEide, 4, &data->diagnostics.result);
                break;
            }
            size = sizeof(data->diagnostics);
        }
        break;
    case DCMD_HB_HDDMGR_LOADBITMAPS:
        if (msg->i.nbytes == sizeof(data->request)) {
            ret = helperLoadBitmaps((hddmgr_ctl_t *)data->request.value);
            size = sizeof(data->request);
        }
        break;
    case DCMD_HB_HDDMGR_GETPATHMOUNTINFO:
        if (msg->i.nbytes == sizeof(data->path)) {
            ret = helperRemount(0, &data->path.value, data->path.path);
            size = sizeof(data->path);
        }
        break;
    case DCMD_HB_HDDMGR_SETPATHMOUNTMODE:
        if (msg->i.nbytes == sizeof(data->path)) {
            ret = helperRemount(1, &data->path.value, data->path.path);
            size = sizeof(data->path);
        }
        break;
    case DCMD_HB_HDDMGR_TRIGGERDISKCHECK:
        if (msg->i.nbytes == sizeof(data->request)) {
            if (data->request.value != 0)
                hddMgrCtlStop(&hddMgrCheckCtl);
            size = sizeof(data->request);
            ret = EOK;
        }
        break;
    case DCMD_HB_HDDMGR_GETPARTITIONINFO:
        if (msg->i.nbytes == sizeof(data->partition)) {
            if (data->partition.index < 0) {
                ret = EINVAL;
                break;
            }
            size = msg->i.nbytes;
            data->partition.fs.blockSize = 0;
            data->partition.flags = 0;
            data->partition.fs.usedLow = 0;
            data->partition.fs.usedHigh = 0;
            data->partition.fs.availLow = 0;
            data->partition.fs.availHigh = 0;
            data->partition.fs.type[0] = 0;
            if ((ret = pthread_rwlock_rdlock(&hddMgrFsmState.lock)) != EOK) {
                ret = ENOSYS;
                break;
            }
            if (hddMgrFsmState.eepromRead == 0) {
                value = pthread_rwlock_unlock(&hddMgrFsmState.lock);
                hddMgrLogWarning(0, "DCMD_HB_HDDMGR_GETPARTITIONINFO : data not available");
                ret = EINPROGRESS;
                break;
            }
            value = HDDMGR_STATE_NOT_CHECKED;
            if (hddMgrCheckCtl.f36 != 0 && hddMgrFsmState.checksDone == 0) {
                value = HDDMGR_STATE_CHECKING;
                flags = hddMgrCheckCtl.mask;
            } else {
                flags = hddMgrFsmState.checkMask;
                value = hddMgrFsmState.checksDone ? HDDMGR_STATE_CHECKED : HDDMGR_STATE_NOT_CHECKED;
            }
            pthread_rwlock_unlock(&hddMgrFsmState.lock);
            if (hddMgrTraceLevel > 6) {
                if (value == HDDMGR_STATE_CHECKING)
                    hddMgrLogInfo(0, "Requesting dirty bits from chkfsys");
                else if (value == HDDMGR_STATE_CHECKED)
                    hddMgrLogInfo(0, "Requesting dirty bits, partition check performed ...");
                else
                    hddMgrLogInfo(0, "Requesting dirty bits, partition check not started yet ...");
            }
            ret = helperGetPartitionInfo(&data->partition, flags, value, &hddMgrCheckCtl);
            if (ret == EOK && data->partition.index != -1 &&
                (data->partition.flags & PARTITION_READ_ONLY || data->partition.flags & PARTITION_READ_WRITE)) {
                if (hddMgrTraceLevel > 6)
                    hddMgrLogInfo(0, "partition '%s' : get filesystem info", data->partition.name);
                ret = helperGetFSInfo(&data->partition);
            }
        }
        break;
    case DCMD_HB_HDDMGR_SETDEBUGMODE:
        if (msg->i.nbytes == sizeof(data->debugMode)) {
            if ((ret = pthread_rwlock_wrlock(&hddMgrFsmIface.lock)) != EOK) {
                ret = ENOSYS;
                break;
            }
            if (data->debugMode.value != 0)
                hddMgrFsmIface.debugEnable = 1;
            else
                hddMgrFsmIface.debugEnable = 0;
            value = pthread_rwlock_unlock(&hddMgrFsmIface.lock);
        }
        break;
    case DCMD_HB_HDDMGR_SETDEBUGSTATE:
        if (msg->i.nbytes == sizeof(data->debugState)) {
            if ((ret = pthread_rwlock_wrlock(&hddMgrFsmIface.lock)) != EOK) {
                ret = ENOSYS;
                break;
            }
            hddMgrFsmIface.debugState = fsmStateFromClient(data->debugState.state);
            hddMgrFsmIface.debugDelay = data->debugState.conditions;
            value = pthread_rwlock_unlock(&hddMgrFsmIface.lock);
        }
        break;
    case DCMD_HB_HDDMGR_SETDEBUGTEMP:
        if (msg->i.nbytes == sizeof(data->debugMode)) {
            if ((ret = pthread_rwlock_wrlock(&hddMgrFsmIface.lock)) != EOK) {
                ret = ENOSYS;
                break;
            }
            hddMgrFsmIface.debugTemp = data->debugMode.value;
            hddMgrFsmIface.debugTempValid = -1;
            size = sizeof(data->debugMode);
            value = pthread_rwlock_unlock(&hddMgrFsmIface.lock);
        }
        break;
    case DCMD_HB_HDDMGR_DEBUGUNSUPPORTED:
        if (msg->i.nbytes == sizeof(data->debugMode)) {
            size = sizeof(data->debugMode);
            ret = EINVAL;
        }
        break;
    case DCMD_HB_HDDMGR_DEBUGECHO:
        if (msg->i.nbytes == sizeof(data->echo)) {
            value = data->echo.value;
            size = sizeof(data->echo);
            ret = EOK;
        }
        break;
    default:
        ret = _RESMGR_DEFAULT;
        break;
    }
    errorLock = hddMgrRcvidListCheckRemove(ocb, ctp->rcvid, id);
    if (errorLock < 0) {
#line 4980
        assert(!(errorLock<0));
        hddMgrPulseCount++;
        return EINVAL;
    }
    if (errorLock & 2) {
        hddMgrLogInfo(0, "Devctl 0x%x already answered. (pid: %u, tid: %u, priority: %u). status <%s>", msg->i.dcmd,
                      info.pid, info.tid, info.priority, strerror(ret));
        return _RESMGR_NOREPLY;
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

static void hddMgrLogMsgInfo(const char *name, const struct _msg_info *info)
{
    hddMgrLogInfo(0, "%s message info: nd %d, srcnd %d, pid %d, tid %d, chid %d, scoid %d, coid %d, msglen %d, "
                     "srcmsglen %d, dstmsglen %d, priority %d, flags 0x%x, reserved: 0x%x",
                  name, info->nd, info->srcnd, info->pid, info->tid, info->chid, info->scoid, info->coid, info->msglen,
                  info->srcmsglen, info->dstmsglen, info->priority, info->flags, info->reserved);
}
