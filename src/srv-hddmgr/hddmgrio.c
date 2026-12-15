#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <pthread.h>
#include <atomic.h>
#include "hddmgr.h"

extern hddmgr_t hddMgr __asm__("d_08057088");

void hddMgrEndProcess(int status) __asm__("FUN_08043258");
void hddMgrEndProcess(int status)
{
    slogf(HB_SLOG_CODE(2), _SLOG_INFO, "process terminated PID=%x", getpid());
    exit(status);
}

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
    mgr->f4a8[0].f8 = 0;
    mgr->f4a8[0].f10 = 0;
    mgr->f4a8[0].fc = 0;
    mgr->f4a8[0].f4 = 0;
    mgr->f4a8[0].f0 = -1;
    mgr->fcdc = 0;
    mgr->fcd8 = 0;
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
    mgr->fcec = ret;
    mgr->fce8 = ret;
    mgr->fce4 = ret;
    return EOK;
}
int hddMgrConfigure(int argc, char *argv[]) __asm__("FUN_08050444");
int hddMgrAttach(void) __asm__("FUN_080438a8");
int hddMgrRun(void *fsm) __asm__("FUN_080448a4");
extern char hddMgrFsm[] __asm__("d_08056860");

int main(int argc, char *argv[]) __asm__("FUN_0804319c");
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

int hddMgrInit(void)
{
    return hddMgrIoInit(&hddMgr);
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
