#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <atomic.h>
#include <pthread.h>
#include <sched.h>
#include <signal.h>
#include <spawn.h>
#include <unistd.h>
#include <sys/mount.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <sys/wait.h>
#include "hddmgr.h"
#include "confparser.h"
#include "fsm.h"

#define PART_CHECK 1
#define PART_FORMAT 2
#define PART_CHECK_COMMAND 4
#define PART_FORMAT_COMMAND 8

extern int hddMgrOpenCount __asm__("d_08056880");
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

static char *chkfsysArgv[4] = { "chkfsys", "-PPruqsm" };
static char *dinitArgv[5] = { "dinit", "-q", "-h" };

void *helperDiskCheckThread(void *arg)
{
    hddmgr_ctl_t *ctl = arg;
    hddmgr_t *mgr = &hddMgr;
    struct hddmgr_part *p = NULL;
    int checkErrors = 0;
    int formatErrors = 0;
    unsigned mask = 0;
    int fds[3] = {0, 1, 2};
    struct inheritance inherit;
    int pending;
    int status;
    unsigned todo;
    unsigned bit = 1;
    int ret;
    pid_t pid;
    int err;
    int failed;

    if (ctl == NULL)
        return (void *)EINVAL;
    if ((err = pthread_mutex_lock(&ctl->mutex)) != EOK) {
        hddMgrLogError(0, "helperPerformDiskChecksThread: error locking mutex <%s>", strerror(err));
        return (void *)EINVAL;
    }
    ctl->state = 1;
    mask = ctl->mask;
    todo = mask;
    if (mask == 0)
        ctl->state = 6;
    if (mgr->f4a8[0].parts == NULL) {
        hddMgrLogWarning(0, "No paths to mount are specified - skipping partitions checks.");
        ctl->state = 6;
        todo = 0;
    }
    pthread_mutex_unlock(&ctl->mutex);
    if (todo == 0)
        return (void *)EOK;
    atomic_set((unsigned *)&ctl->f36, 1);
    memset(&inherit, 0, sizeof(inherit));
    sigfillset(&inherit.sigdefault);
    inherit.flags = SPAWN_CHECK_SCRIPT | SPAWN_SETSIGDEF;
    if (hddMgrCfg.checkPriority != -1) {
        if (hddMgrCfg.checkPriority <= sched_get_priority_max(SCHED_RR) &&
            hddMgrCfg.checkPriority >= sched_get_priority_min(SCHED_RR)) {
            inherit.param.sched_priority = hddMgrCfg.checkPriority;
            inherit.flags += SPAWN_EXPLICIT_SCHED;
            hddMgrLogInfo(0, "Running Checking processes with explicit priority %d", inherit.param.sched_priority);
        } else {
            hddMgrLogError(0, "Checking process invalid priority specified <%d>", hddMgrCfg.checkPriority);
        }
    }
    ctl->f40 = 1;
    pending = -1;
    ret = hddMgrWaitForPartitions(hddMgrCfg.partitionsTimeout, &pending);
    if (pending == -1)
        hddMgrLogError(0, "helperPerformDiskChecksThread: waiting for partitions failed with <%s>", strerror(ret));
    else if (pending > 0)
        hddMgrLogError(0, "helperPerformDiskChecksThread: waiting for <%d> partitions timed out.", pending);
    ret = hddMgrMountPartitions(1, NULL, &mask);
    if (ret == EOK) {
        atomic_set(&ctl->mask, mask);
        if (helperSetDiskCheckThreadState(ctl, 2) != 0)
            return (void *)EINVAL;
    }
    if (helperSetDiskCheckThreadState(ctl, 3) != 0)
        return (void *)EINVAL;
    hddMgrLogInfo(0, "Disk checking/Initializing: waiting for trigger ...");
    while (ctl->stop == 0) {
        if (ctl->f0) {
            helperSetDiskCheckThreadState(ctl, 6);
            return (void *)EINTR;
        }
        ret = usleep(50000);
    }
    for (p = mgr->f4a8[0].parts; p != NULL; p = p->next) {
        hddMgrLogInfo(0, "helperPerformDiskChecksThread: partition <%s>", p->dir);
        if ((bit & todo) && p->name != NULL) {
            hddMgrLogError(0, "Dirty bit is set for <%s>", p->name);
            status = 0;
            failed = 0;
            if (p->options & PART_CHECK) {
                if (helperSetDiskCheckThreadState(ctl, 4) != 0)
                    return (void *)EINVAL;
                if (p->options & PART_CHECK_COMMAND) {
                    hddMgrOpenCount = 0;
                    inherit.flags &= ~SPAWN_SEARCH_PATH;
                    if (strlen(p->checkPath) == strlen(p->checkArgv[0]))
                        inherit.flags |= SPAWN_SEARCH_PATH;
                    pid = spawnp(p->checkPath, 3, fds, &inherit, p->checkArgv, NULL);
                } else {
                    chkfsysArgv[2] = p->name;
                    hddMgrOpenCount = 0;
                    inherit.flags |= SPAWN_SEARCH_PATH;
                    pid = spawnp("chkfsys", 3, fds, &inherit, chkfsysArgv, NULL);
                }
                if (pid <= 0) {
                    hddMgrLogError(0, "Failed launching chkfsys for <%s>, error <%s>", p->name, strerror(errno));
                    bit <<= 1;
                    continue;
                }
                atomic_set((unsigned *)&ctl->f12[0], bit);
                while (hddMgrOpenCount == 0) {
                    if (ctl->f0) {
                        helperSetDiskCheckThreadState(ctl, 6);
                        return (void *)EINTR;
                    }
                    usleep(50000);
                }
                do {
                    ret = waitpid(pid, &status, WEXITED | WUNTRACED | WNOHANG);
                } while (ret == -1 && errno == EINTR);
                if (ret <= 0) {
                    if (ret == 0)
                        errno = ENOENT;
                    hddMgrLogError(0, "Failed waiting for chkfsys, error <%s>", strerror(errno));
                    atomic_set((unsigned *)&ctl->f12[2], bit);
                } else if (WEXITSTATUS(status) == 0) {
                    hddMgrLogWarning(0, "chkfsys <%s> was passed/recovered.", p->name);
                    todo &= ~bit;
                    atomic_set((unsigned *)&ctl->f12[1], bit);
                    atomic_clr(&ctl->mask, bit);
                } else {
                    hddMgrLogError(0, "chkfsys of <%s> failed to recover.", p->name);
                    failed = 1;
                    checkErrors++;
                    atomic_set((unsigned *)&ctl->f12[2], bit);
                }
            } else {
                todo &= ~bit;
            }
            if (failed && (p->options & PART_FORMAT) && (todo & bit)) {
                if (helperSetDiskCheckThreadState(ctl, 5) != 0)
                    return (void *)EINVAL;
                hddMgrLogError(0, "Launching Formatting of <%s>", p->name);
                if (p->options & PART_FORMAT_COMMAND) {
                    hddMgrOpenCount = 0;
                    inherit.flags &= ~SPAWN_SEARCH_PATH;
                    if (strlen(p->mountPath) == strlen(p->mountArgv[0]))
                        inherit.flags |= SPAWN_SEARCH_PATH;
                    pid = spawnp(p->mountPath, 3, fds, &inherit, p->mountArgv, NULL);
                } else {
                    dinitArgv[3] = p->name;
                    hddMgrOpenCount = 0;
                    inherit.flags |= SPAWN_SEARCH_PATH;
                    pid = spawnp("dinit", 3, fds, &inherit, dinitArgv, NULL);
                }
                if (pid <= 0) {
                    hddMgrLogError(0, "Failed launching dinit for <%s>, error <%s>", p->name, strerror(errno));
                    bit <<= 1;
                    continue;
                }
                atomic_set((unsigned *)&ctl->f12[3], bit);
                while (hddMgrOpenCount == 0) {
                    if (ctl->f0) {
                        helperSetDiskCheckThreadState(ctl, 6);
                        return (void *)EINTR;
                    }
                    usleep(50000);
                }
                do {
                    ret = waitpid(pid, &status, WEXITED | WUNTRACED | WNOHANG);
                } while (ret == -1 && errno == EINTR);
                if (ret <= 0) {
                    atomic_set((unsigned *)&ctl->f12[5], bit);
                    if (ret == 0)
                        errno = ENOENT;
                    hddMgrLogError(0, "Failed waiting for dinit, error <%s>", strerror(errno));
                } else if (WEXITSTATUS(status) != 0) {
                    atomic_set((unsigned *)&ctl->f12[5], bit);
                    hddMgrLogError(0, "dinit of <%s> failed.", p->name);
                    formatErrors++;
                } else {
                    hddMgrLogWarning(0, "dinit <%s> was passed.", p->name);
                    todo &= ~bit;
                    atomic_set((unsigned *)&ctl->f12[4], bit);
                    atomic_clr(&ctl->mask, bit);
                }
            }
            mask = todo;
            ret = hddMgrMountPartitions(1, NULL, &mask);
            if (ret == EOK) {
                todo |= mask;
                atomic_set(&ctl->mask, todo);
            }
        }
        bit <<= 1;
    }
    if (helperSetDiskCheckThreadState(ctl, formatErrors || checkErrors ? 7 : 8) != 0)
        return (void *)EINVAL;
    return (void *)ret;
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
                           p->name != NULL ? p->name : noName, p->dir != NULL ? p->dir : noName,
                           p->type != NULL ? p->type : noName, mflags & _MOUNT_READONLY ? "r/o" : "r/w", strerror(errno));
        } else {
            if (!(mflags & _MOUNT_REMOUNT))
                atomic_set(&p->flags, 2);
            if (!(mflags & _MOUNT_READONLY))
                atomic_set(&p->flags, 1);
            else
                atomic_clr(&p->flags, 1);
            hddMgrLogInfo(0, "%sMounted of <%s> to <%s>, type <%s>, mode <%s>", mflags & _MOUNT_REMOUNT ? "Re" : noName,
                          p->name != NULL ? p->name : noName, p->dir != NULL ? p->dir : noName,
                          p->type != NULL ? p->type : noName, mflags & _MOUNT_READONLY ? "r/o" : "r/w");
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
