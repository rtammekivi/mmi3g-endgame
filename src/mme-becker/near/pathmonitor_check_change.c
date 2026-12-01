#include "mmeint.h"
#include <pthread.h>
#include <time.h>
#include <sched.h>
#include <fcntl.h>
#include <unistd.h>
#include <devctl.h>
#include <sys/stat.h>
#include <sys/neutrino.h>
#include <sys/procmgr.h>

struct pm_args {
    pthread_mutex_t *mux;
    char auto_sync;
};

struct pm_slot {
    char db[0x588];
    char auto_sync;
    uint64_t slotid;
    int *changed;
};

int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
int mmpl_connect(void *db, const char *name);
int mmpl_disconnect(void *db);

extern const char *mmedb;
extern int pathmonitor_prio;
extern char pm_mmpl[];
extern char shutdownFlag;
extern int pm_chid __asm__("d_0822bc40");
extern int pm_coid __asm__("d_0822bc44");
extern pthread_cond_t pm_cond __asm__("d_0822bc48");
extern pthread_mutex_t pm_mux __asm__("d_0822bc50");
extern int *pm_changed __asm__("d_0822bc58");
extern int pm_nslots __asm__("d_0822bc5c");
extern int pm_shutdown __asm__("d_0822bc60");
extern int pm_policy __asm__("d_08233618");
extern struct sched_param pm_param __asm__("d_0823361c");

struct fd_node {
    struct fd_node *next;
    int fd;
    char *path;
    int type;
    uint64_t msid;
};

extern struct fd_node *fd_node_head;

struct fd_node *fd_add_node(struct fd_node **head, int fd, const char *path, int type, uint64_t msid);
int fd_remove_node_by_msid(struct fd_node **head, uint64_t msid);
uint64_t ms_inserted(void *db, uint64_t slotid, const char *path, int a, const char *name, int b, int auto_sync);
int ms_ejected(void *db, uint64_t slotid, const char *path, uint64_t msid);
int mmpl_ms_getident(void *db, const char *path, int *type, int a, char *buf, int len);
int hbdrv_wait_for_eject(void);
void nsec2timespec(struct timespec *ts, uint64_t nsec);
int pm_cond_timedwait(pthread_cond_t *cond, pthread_mutex_t *mutex, const struct timespec *ts) __asm__("FUN_0819c1c0");
void *pm_slot_thread(void *arg) __asm__("FUN_0819c240");
int pm_receive(struct _pulse *msg) __asm__("FUN_0819cc00");
int pm_setup_slot_threads(void *db, char auto_sync) __asm__("FUN_0819cd80");

void *pm_slot_thread(void *arg)
{
    struct sql_arg args[1];
    struct stat64 st;
    struct stat64 mst;
    char mountpath[256];
    char ident[100];
    void *res;
    struct timespec ts;
    uint64_t msid;
    void *ires;
    int itype;
    struct pm_slot *t;
    struct fd_node *node;
    int fd;
    int mounted;
    const char *name;
    uint64_t slottype;
    const char *path;
    const char *dbident;
    int err;
    int rc;

    t = arg;
    res = NULL;
    node = NULL;
    fd = -1;
    mounted = 0;
    msid = -1;
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &t->slotid;
    if (sql_exec(t, 0x159, "SELECT slottype,name,path FROM slots WHERE slotid=?1 LIMIT 1;", args, 1, &res) == -1
        || qdb_rows(res) != 1) {
        MME_LOG(1, "pathmonitor_check_change", 432, 0, "Could not reload slot %llu information to monitor (%d)", t->slotid, errno);
        goto out;
    }
    slottype = *(uint64_t *)qdb_cell(res, 0, 0);
    name = qdb_cell(res, 0, 1);
    path = qdb_cell(res, 0, 2);
    if (slottype == 2)
        nsec2timespec(&ts, 333000000);
    else
        nsec2timespec(&ts, 2000000000);
    for (;;) {
        pthread_mutex_lock(&pm_mux);
        rc = 0;
        while (*t->changed == 0 && pm_shutdown == 0 && rc != ETIMEDOUT)
            rc = pm_cond_timedwait(&pm_cond, &pm_mux, &ts);
        if (pm_shutdown) {
            pthread_mutex_unlock(&pm_mux);
            goto out;
        }
        *t->changed = 0;
        pthread_mutex_unlock(&pm_mux);
        if (verbose > 8)
            MME_LOG(5, "pathmonitor_check_change", 462, 9, "Checking slot %llu %s %s", t->slotid, name ? name : "<no name>", path);
        if (fd == -1) {
            fd = open64(path, O_RDONLY);
            if (fd == -1) {
                if (verbose > 4)
                    MME_LOG(5, "pathmonitor_check_change", 466, 5, "Path '%s' could not be opened.", path);
                continue;
            }
            if (devctl(fd, 0x41000210, mountpath, sizeof mountpath, NULL) == ENODEV) {
                if (verbose > 4)
                    MME_LOG(5, "pathmonitor_check_change", 471, 5, "Path '%s' could not find mount point.", path);
            } else
                mounted = 1;
            if (verbose > 4)
                MME_LOG(5, "pathmonitor_check_change", 477, 5, "Path '%s' opened.", path);
            msid = ms_inserted(t, t->slotid, path, 0, name, 1, t->auto_sync);
            if (msid != 0) {
                if (verbose > 4)
                    MME_LOG(5, "pathmonitor_check_change", 480, 5, "Activation success path '%s' (%llu).", path, msid);
                node = fd_add_node(&fd_node_head, fd, path, t->slotid, msid);
                if (node == NULL)
                    MME_LOG(2, "pathmonitor_check_change", 484, 0, "fd_add_node() failure for '%s'.", path);
                if (verbose > 4)
                    MME_LOG(5, "pathmonitor_check_change", 486, 5, "Monitoring '%s' (%llu).", path, msid);
                continue;
            }
            if (verbose > 1)
                MME_LOG(3, "pathmonitor_check_change", 488, 2, "Path '%s' could not be activated.", path);
            close(fd);
            fd = -1;
            mounted = 0;
            continue;
        }
        if (slottype == 2 && hbdrv_wait_for_eject() == 1) {
            if (ms_ejected(t, t->slotid, path, msid) == -1)
                MME_LOG(2, "pathmonitor_check_change", 498, 0, "Ejection failure on path '%s'.", path);
            fd_remove_node_by_msid(&fd_node_head, msid);
            node = NULL;
            if (verbose > 1)
                MME_LOG(5, "pathmonitor_check_change", 505, 2, "Ejection on path '%s'.", path);
            close(fd);
            fd = -1;
            mounted = 0;
            continue;
        }
        if (fstat64(fd, &st) != -1)
            continue;
        err = errno;
        if (errno == EIO && mounted == 1 && stat64(mountpath, &mst) == -1 && verbose > 4)
            MME_LOG(5, "pathmonitor_check_change", 520, 5, "Could not stat '%s'.", mountpath);
        if (err != EBADF && mst.st_size != 0) {
            close(fd);
            fd = open64(path, O_RDONLY);
            if (fd != -1) {
                { register int k __asm__("r1"); __asm__("" : "=r"(k)); __asm__("" : : "r"(k)); }
                ires = NULL;
                args[0].idx = 1;
                args[0].type = 1;
                args[0].len = 8;
                args[0].data = &msid;
                if (sql_exec(t, 0x158, "SELECT identifier  FROM mediastores WHERE msid=?1   AND identifier NOTNULL LIMIT 1;", args, 1, &ires) == -1
                    || qdb_rows(ires) != 1) {
                    MME_LOG(2, "pathmonitor_check_change", 545, 0, "Unable to get info on media store ID %llu;assuming ejected.", msid);
                } else {
                    dbident = qdb_cell(ires, 0, 0);
                    if (mmpl_ms_getident(t, path, &itype, 0, ident, sizeof ident) != -1 && strcmp(ident, dbident) == 0) {
                        if (verbose > 0)
                            MME_LOG(3, "pathmonitor_check_change", 552, 1, "Ignoring fstat error '%s' on %s.", strerror(err), path);
                        if (ires != NULL)
                            qdb_freeresult(ires);
                        continue;
                    }
                }
                if (ires != NULL)
                    qdb_freeresult(ires);
            } else if (verbose > 2)
                MME_LOG(3, "pathmonitor_check_change", 561, 3, "Failed to reopen %s (%s) after fstat error '%s'.", path, strerror(errno), strerror(err));
        }
        if (ms_ejected(t, t->slotid, path, msid) == -1)
            MME_LOG(2, "pathmonitor_check_change", 566, 0, "Ejection failure on path '%s'.", path);
        fd_remove_node_by_msid(&fd_node_head, msid);
        node = NULL;
        if (verbose > 1)
            MME_LOG(5, "pathmonitor_check_change", 573, 2, "Ejection on path '%s'.", path);
        close(fd);
        fd = -1;
        mounted = 0;
    }
out:
    if (verbose > 1)
        MME_LOG(5, "pathmonitor_check_change", 583, 2, "Stopping monitor thread for slotid %llu.", t->slotid);
    if (fd != -1)
        close(fd);
    if (node != NULL)
        fd_remove_node_by_msid(&fd_node_head, node->msid);
    mmpl_disconnect(t);
    if (res != NULL)
        qdb_freeresult(res);
    free(t);
    return NULL;
}

int pm_receive(struct _pulse *msg)
{
    struct _msg_info info;
    uint64_t timeout;
    int rc;

    rc = -4;
    timeout = 2000000000;
    if (pm_chid == 0)
        goto out;
    if (msg == NULL)
        goto out;
    goto test;
    for (;;) {
        TimerTimeout(CLOCK_REALTIME, _NTO_TIMEOUT_RECEIVE, NULL, &timeout, NULL);
        rc = MsgReceive(pm_chid, msg, sizeof *msg, &info);
        if (rc < 0) {
            if (errno == ETIMEDOUT) {
                rc = -2;
                goto out;
            }
            MME_LOG(2, "pathmonitor_receive_message", 616, 0, "MsgReceive error: %d", errno);
        } else if (rc == 0) {
            if (msg->code == 1) {
                rc = -1;
                goto out;
            }
            if (msg->code == 4) {
                rc = -3;
                goto out;
            }
        } else {
            if (info.pid == getpid())
                goto out;
            MsgError(rc, EBADMSG);
        }
test:
        if (shutdownFlag)
            break;
    }
    rc = -3;
out:
    return rc;
}

int pm_setup_slot_threads(void *db, char auto_sync)
{
    pthread_attr_t attr;
    void *res;
    struct pm_slot *t;
    int i;

    res = NULL;
    if (sql_exec(db, 0, "SELECT slotid,slottype FROM slots ORDER BY slotid;", NULL, 0, &res) == -1) {
        MME_LOG(2, "pathmonitor_setup_slot_threads", 655, 0, "Could not query paths to monitor: ");
        return -1;
    }
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    pm_nslots = qdb_rows(res);
    pm_changed = malloc(pm_nslots * sizeof *pm_changed);
    if (pm_changed == NULL) {
        MME_LOG(2, "pathmonitor_setup_slot_threads", 669, 0, "Could not create slot changed array");
        qdb_freeresult(res);
        return -1;
    }
    for (i = 0; i < pm_nslots; i++) {
        t = malloc(sizeof *t);
        if (t == NULL) {
            free(pm_changed);
            qdb_freeresult(res);
            return -1;
        }
        if (mmpl_connect(t, mmedb) == -1) {
            MME_LOG(1, "pathmonitor_setup_slot_threads", 690, 0, "Could not connect to MME database\n");
            free(t);
            free(pm_changed);
            qdb_freeresult(res);
            return -1;
        }
        t->slotid = *(uint64_t *)qdb_cell(res, i, 0);
        t->auto_sync = auto_sync;
        t->changed = &pm_changed[i];
        if (pthread_create(NULL, &attr, pm_slot_thread, t) != 0) {
            MME_LOG(2, "pathmonitor_setup_slot_threads", 702, 0, "Could not create thread %d to monitor", i);
            free(t);
            free(pm_changed);
            qdb_freeresult(res);
            mmpl_disconnect(t);
            return -1;
        }
    }
    qdb_freeresult(res);
    return 0;
}

void *pathmonitor(void *arg)
{
    struct pm_args *args;
    struct sigevent ev;
    struct _pulse msg;
    int status;
    int rc;
    int i;

    status = 0;
    args = arg;
    if (pthread_getschedparam(pthread_self(), &pm_policy, &pm_param) != 0) {
        MME_LOG(2, "pathmonitor", 731, 0, "Could not get scheduling parameters");
        return NULL;
    }
    if (pathmonitor_prio != 0) {
        pm_param.sched_priority = pathmonitor_prio;
        rc = pthread_setschedparam(pthread_self(), pm_policy, &pm_param);
        if (rc != 0)
            MME_LOG(1, "pathmonitor", 742, 0, "Could not set priority %d, %s", pathmonitor_prio, strerror(rc));
    }
    if (mmpl_connect(pm_mmpl, mmedb) == -1) {
        MME_LOG(1, "pathmonitor", 748, 0, "Could not connect to MME database\n");
        return NULL;
    }
    pm_chid = ChannelCreate(0);
    pm_coid = ConnectAttach(0, 0, pm_chid, _NTO_SIDE_CHANNEL, 0);
    if (pathmonitor_prio != 0)
        SIGEV_PULSE_INIT(&ev, pm_coid, pathmonitor_prio, 1, 0);
    else
        SIGEV_PULSE_INIT(&ev, pm_coid, SIGEV_PULSE_PRIO_INHERIT, 1, 0);
    rc = pthread_mutex_lock(args->mux);
    if (rc != 0) {
        MME_LOG(1, "pathmonitor", 769, 0, "Unable to take path monitor thread mutex: %s (%d).", strerror(rc), rc);
        goto done;
    }
    rc = pthread_mutex_unlock(args->mux);
    if (rc != 0) {
        MME_LOG(1, "pathmonitor", 775, 0, "Unable to release path monitor thread mutex: %s (%d).", strerror(rc), rc);
        goto done;
    }
    if (pm_setup_slot_threads(pm_mmpl, args->auto_sync) == -1) {
        MME_LOG(1, "pathmonitor", 780, 0, "Unable to create pathmonitor threads\n");
        goto done;
    }
    mmpl_disconnect(pm_mmpl);
    procmgr_event_notify(PROCMGR_EVENT_PATHSPACE, &ev);
    goto test;
    for (;;) {
        status = pm_receive(&msg);
        switch (status) {
        case -1:
            pthread_mutex_lock(&pm_mux);
            for (i = 0; i < pm_nslots; i++)
                pm_changed[i] = 1;
            pthread_mutex_unlock(&pm_mux);
            pthread_cond_broadcast(&pm_cond);
            break;
        case -3:
            if (verbose > 2)
                MME_LOG(5, "pathmonitor", 803, 3, "Received shutdown request.");
            pthread_mutex_lock(&pm_mux);
            pm_shutdown = 1;
            pthread_mutex_unlock(&pm_mux);
            pthread_cond_broadcast(&pm_cond);
            break;
        case -2:
            break;
        case -4:
            break;
        }
test:
        if (status == -3)
            break;
    }
done:
    ConnectDetach(pm_coid);
    pm_coid = -1;
    ChannelDestroy(pm_chid);
    pm_chid = -1;
    if (verbose > 4)
        MME_LOG(5, "pathmonitor", 827, 5, "Monitor thread done.");
    return NULL;
}
