#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <pthread.h>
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

void hddMgrThreadBuffDestroy(void *buf) __asm__("FUN_08043404");
void hddMgrThreadBuffDestroy(void *buf)
{
    free(buf);
    if (pthread_setspecific(hddMgr.threadBuffKey, NULL) != EOK)
        hddMgrLogError(0, "Failed to set thread_buff_ptr_key to NULL for thread #%d.", pthread_self());
}

int hddMgrIoInit(hddmgr_t *mgr) __asm__("FUN_08043454");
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
