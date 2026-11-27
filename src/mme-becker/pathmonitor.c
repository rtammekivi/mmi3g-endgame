#include "mmeint.h"
#include <pthread.h>
#include <time.h>
#include <sched.h>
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

void *pm_slot_thread(void *arg) __asm__("FUN_0819c240");
int pm_receive(struct _pulse *msg) __asm__("FUN_0819cc00");
int pm_setup_slot_threads(void *db, char auto_sync) __asm__("FUN_0819cd80");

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
