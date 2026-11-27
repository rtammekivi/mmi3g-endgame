#include "sync.h"
#include <pthread.h>
#include <sched.h>

struct sync_merge_data {
    pthread_mutex_t mutex;
    pthread_cond_t cond;
};

union sync_count_event {
    unsigned type;
    struct {
        uint64_t f0;
        uint64_t f8;
        uint64_t f16;
    } u;
};

extern struct sync_merge_data sync_merge_data __asm__("d_08233c70");
extern uint64_t sync_pass_total __asm__("d_08233c28");
extern uint64_t sync_pass_checked __asm__("d_08233c30");
extern unsigned prune_db_syncinterval;
extern int sync_prio;
extern int pathmonitor_prio;

int sync_mergeinternal(void) __asm__("FUN_081a1700");
int ievent_raise(void *hdl, unsigned *event, int *action);
int sync_cancel_all(uint64_t msid);

void *sync_background_manager(void *arg)
{
    struct sched_param param;
    int policy;
    int rc;

    rc = pthread_getschedparam(pthread_self(), &policy, &param);
    if (rc != 0) {
        MME_LOG(2, "sync_background_manager", 1103, 0, "sync_background_manager Could not get scheduling parameters, %s", strerror(rc));
        exit(1);
    }
    param.sched_priority = (sync_prio ?: pathmonitor_prio ?: param.sched_priority) + 1;
    rc = pthread_setschedparam(pthread_self(), policy, &param);
    if (rc != 0 && verbose >= 0)
        MME_LOG(3, "sync_background_manager", 1120, 0, "Could not set priority %d, %s", sync_prio, strerror(rc));
    for (;;) {
        if (pthread_mutex_lock(&sync_merge_data.mutex) != 0) {
            MME_LOG(2, "sync_background_manager", 1126, 0, "Could not lock mutex");
            break;
        }
        if (pthread_cond_wait(&sync_merge_data.cond, &sync_merge_data.mutex) != 0) {
            MME_LOG(2, "sync_background_manager", 1130, 0, "Problem waiting on condition");
            break;
        }
        if (verbose > 3)
            MME_LOG(5, "sync_background_manager", 1134, 4, "Sync merge background processing started.");
        sync_mergeinternal();
        if (verbose > 3)
            MME_LOG(5, "sync_background_manager", 1136, 4, "Sync merge background processing ended.");
        if (pthread_mutex_unlock(&sync_merge_data.mutex) != 0) {
            MME_LOG(2, "sync_background_manager", 1139, 0, "Could not unlock mutex");
            break;
        }
    }
    return NULL;
}

int sync_check_count(void *hdl, unsigned count)
{
    union sync_count_event ev;
    int action;
    int rc;

    rc = 0;
    sync_pass_total += count;
    if (sync_pass_total - sync_pass_checked >= prune_db_syncinterval) {
        sync_pass_checked = sync_pass_total;
        ev.u.f0 = 0;
        ev.u.f16 = 0;
        ev.type = 4;
        ev.u.f8 = 0;
        ievent_raise(hdl, &ev.type, &action);
        if (action) {
            sync_cancel_all(0);
            rc = -1;
        }
    }
    return rc;
}
