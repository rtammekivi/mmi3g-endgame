#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <pthread.h>
#include <sys/statvfs.h>
#include "hddmgr.h"

void *helperDiskCheckThread(void *arg) __asm__("FUN_08048fac");

int helperPerformDiskChecks(void *arg, hddmgr_ctl_t *ctl) __asm__("FUN_08048db4");
int helperPerformDiskChecks(void *arg, hddmgr_ctl_t *ctl)
{
    pthread_attr_t attr;
    pthread_t tid;
    int ret;
    int err;

    ret = EOK;
    tid = -1;
    if (ctl == NULL)
        return EINVAL;
    if ((err = pthread_mutex_lock(&ctl->mutex)) != EOK) {
        hddMgrLogError(0, "helperPerformDiskChecks: error locking mutex <%s>", strerror(err));
        return EINVAL;
    }
    ctl->arg = arg;
    ctl->f0 = 0;
    ctl->f12[0] = 0;
    ctl->f12[1] = 0;
    ctl->f12[2] = 0;
    ctl->f12[3] = 0;
    ctl->f12[4] = 0;
    ctl->f12[5] = 0;
    ctl->state = 0;
    if ((err = pthread_mutex_unlock(&ctl->mutex)) != EOK) {
        hddMgrLogError(0, "helperPerformDiskChecks: error unlocking mutex <%s>", strerror(err));
        return EINVAL;
    }
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    if ((ret = pthread_create(&tid, &attr, helperDiskCheckThread, ctl)) != EOK)
        ctl->state = 7;
    return ret;
}

int helperGetDiskChecksState(hddmgr_ctl_t *ctl) __asm__("FUN_08048e90");
int helperGetDiskChecksState(hddmgr_ctl_t *ctl)
{
    int state;
    int err;

    if (ctl == NULL)
        return -1;
    if ((err = pthread_mutex_lock(&ctl->mutex)) != EOK) {
        hddMgrLogError(0, "helperGetDiskChecksState: error locking mutex <%s>", strerror(err));
        return -1;
    }
    state = ctl->state;
    if ((err = pthread_mutex_unlock(&ctl->mutex)) != EOK) {
        hddMgrLogError(0, "helperGetDiskChecksState: error unlocking mutex <%s>", strerror(err));
        return -1;
    }
    return state;
}

void *helperGetArg(hddmgr_ctl_t *ctl) __asm__("FUN_08048f10");
void *helperGetArg(hddmgr_ctl_t *ctl)
{
    if (ctl == NULL)
        return (void *)-1;
    return ctl->arg;
}

int helperSetDiskCheckThreadState(hddmgr_ctl_t *ctl, int state) __asm__("FUN_08048f28");
int helperSetDiskCheckThreadState(hddmgr_ctl_t *ctl, int state)
{
    int err;

    if (ctl == NULL)
        return -1;
    if ((err = pthread_mutex_lock(&ctl->mutex)) != EOK) {
        hddMgrLogError(0, "helperSetDiskCheckThreadState: error locking mutex <%s>", strerror(err));
        return -1;
    }
    ctl->state = state;
    if ((err = pthread_mutex_unlock(&ctl->mutex)) != EOK) {
        hddMgrLogError(0, "helperSetDiskCheckThreadState: error unlocking mutex <%s>", strerror(err));
        return -1;
    }
    return 0;
}

int helperLoadBitmaps(hddmgr_ctl_t *ctl) __asm__("FUN_0804975c");
int helperLoadBitmaps(hddmgr_ctl_t *ctl)
{
    int ret;
    hddmgr_t *mgr = &hddMgr;
    struct statvfs st;
    struct hddmgr_part *p;
    int loaded;

    ret = 0;
    loaded = 0;
    if (ctl == NULL)
        return 0;
    if (mgr->f4a8[0].parts == NULL) {
        hddMgrLogWarning(0, "No partitions to load the bitmap are specified.");
    } else {
        p = mgr->f4a8[0].parts;
        do {
            if (p->dir != NULL && *p->dir != 0) {
                ret = statvfs(p->dir, &st);
                if (ret != 0) {
                    hddMgrLogWarning(0, "Failed bitmap loading for <%s>, error: <%s>", p->dir, strerror(errno));
                } else {
                    hddMgrLogInfo(0, "Executed bitmap loading for <%s>", p->dir);
                    loaded++;
                }
            }
            p = p->next;
        } while (p != NULL);
        ret = (loaded == 0) * 2;
    }
    return ret;
}
