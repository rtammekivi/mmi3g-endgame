#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <atomic.h>
#include <pthread.h>
#include <sys/mount.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include "hddmgr.h"
#include "confparser.h"
#include "fsm.h"

extern fsm_t hddMgrFsmState __asm__("d_0805691c");

void *helperDiskCheckThread(void *arg) __asm__("FUN_08048fac");

int helperPerformDiskChecks(unsigned mask, hddmgr_ctl_t *ctl)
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
    ctl->mask = mask;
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

unsigned helperGetArg(hddmgr_ctl_t *ctl)
{
    if (ctl == NULL)
        return -1;
    return ctl->mask;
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

int helperRemount(int set, unsigned *mode, const char *path) __asm__("FUN_08049818");
int helperRemount(int set, unsigned *mode, const char *path)
{
    struct stat st;
    hddmgr_t *mgr = &hddMgr;
    struct hddmgr_part *p;
    fsm_t *fsm = &hddMgrFsmState;
    int ret;
    unsigned bit = 1;
    unsigned flags;
    int mflags;
    int n;
    int err;

    if ((ret = path == NULL ? EINVAL : mode == NULL ? EINVAL : ENOENT) == EINVAL)
        return ret;
    ret = ENOENT;
    if (mgr->f4a8[0].parts != NULL) {
        p = mgr->f4a8[0].parts;
        do {
            if (p->dir != NULL && (n = strlen(p->dir)) != 0 && strncmp(path, p->dir, n) == 0) {
                ret = EOK;
                break;
            }
            bit <<= 1;
            p = p->next;
        } while (p != NULL);
    }
    if (ret != EOK)
        return ret;
    if (p == NULL)
        return EINVAL;
    n = 0;
    while (n < 3) {
        if (stat(p->dir, &st) == -1) {
            if (errno != ENOENT)
                hddMgrLogWarning(0, "helperProcessRemountRequest: stat on <%s> failed with <%s>", p->name,
                                 strerror(errno));
        } else {
            atomic_clr(&p->flags, 4);
            hddMgrLogInfo(0, "Present path <%s>", p->dir);
            break;
        }
        n++;
        ret = errno;
    }
    if (ret == ENOENT) {
        hddMgrLogWarning(0, "Not mounted path <%s>", p->dir);
        atomic_clr(&p->flags, 2);
    }
    flags = p->flags;
    if (set == 0) {
        *mode = flags & 1;
    } else if (set == 1) {
        n = *mode & 1;
        mflags = (p->mflags & ~_MOUNT_READONLY) | (n ^ 1);
        if (flags & 2)
            mflags |= _MOUNT_REMOUNT;
        ret = mount(p->name, p->dir, mflags, p->type, p->data, p->datalen);
        if (ret == -1) {
            hddMgrLogError(0, "Failed (re)mount of <%s> to <%s>, type <%s>, mode <%s>; with <%s>",
                           p->name != NULL ? p->name : "", p->dir != NULL ? p->dir : "",
                           p->type != NULL ? p->type : "", mflags & _MOUNT_READONLY ? "r/o" : "r/w", strerror(errno));
        } else {
            if (!(mflags & _MOUNT_REMOUNT))
                atomic_set(&p->flags, 2);
            if (!(mflags & _MOUNT_READONLY))
                atomic_set(&p->flags, 1);
            else
                atomic_clr(&p->flags, 1);
            hddMgrLogInfo(0, "%sMounted of <%s> to <%s>, type <%s>, mode <%s>", mflags & _MOUNT_REMOUNT ? "Re" : "",
                          p->name != NULL ? p->name : "", p->dir != NULL ? p->dir : "",
                          p->type != NULL ? p->type : "", mflags & _MOUNT_READONLY ? "r/o" : "r/w");
        }
        if (!(mflags & _MOUNT_REMOUNT) || (n & 1)) {
            if ((err = pthread_rwlock_wrlock(&fsm->lock)) != EOK) {
                hddMgrLogError(0, "Remount: Can't acquire write lock.");
                return err;
            }
            fsm->checkMask &= ~bit;
            if (n) {
                fsm->checkMask |= bit;
                if ((err = eepromWrite(fsm->checkMask)) != EOK)
                    hddMgrLogError(0, "ERROR <%s> writing EEPROM data (dirty bits update due remount request).",
                                   strerror(err));
            }
            pthread_rwlock_unlock(&fsm->lock);
        }
    } else {
        ret = EINVAL;
    }
    return ret;
}
