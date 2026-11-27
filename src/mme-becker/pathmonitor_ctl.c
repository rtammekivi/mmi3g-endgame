#include "mmeint.h"
#include <pthread.h>
#include <time.h>
#include <sys/stat.h>
#include <sys/neutrino.h>

struct fd_node {
    struct fd_node *next;
    int fd;
};

struct pm_args {
    void *hdl;
    char auto_sync;
};

extern pthread_mutex_t fd_node_mux;
extern struct fd_node *fd_node_head;
extern char auto_sync;
extern int pm_chid __asm__("d_0822bc40");
extern int pm_coid __asm__("d_0822bc44");
extern pthread_attr_t pm_attr __asm__("d_08233644");
extern struct pm_args pm_args __asm__("d_08233690");

struct fd_node *fd_find_node_by_path(struct fd_node *n, const char *path) __asm__("FUN_0819bc60");
struct fd_node *fd_find_node_by_msid(struct fd_node *n, uint64_t msid) __asm__("FUN_0819bcc0");
int pm_cond_timedwait(pthread_cond_t *cond, pthread_mutex_t *mutex, const struct timespec *ts) __asm__("FUN_0819c1c0");
void *pathmonitor(void *arg);

int pathmonitor_mountpath_valid(const char *path)
{
    struct fd_node *n;
    struct stat64 st;
    int fd;

    pthread_mutex_lock(&fd_node_mux);
    n = fd_find_node_by_path(fd_node_head, path);
    if (n == NULL) {
        pthread_mutex_unlock(&fd_node_mux);
        return -1;
    }
    fd = n->fd;
    pthread_mutex_unlock(&fd_node_mux);
    if (fstat64(fd, &st) == -1)
        return -1;
    return 0;
}

int pathmonitor_mediastore_mountpath_valid(uint64_t msid)
{
    struct fd_node *n;
    struct stat64 st;
    int fd;

    pthread_mutex_lock(&fd_node_mux);
    n = fd_find_node_by_msid(fd_node_head, msid);
    if (n == NULL) {
        pthread_mutex_unlock(&fd_node_mux);
        return -1;
    }
    fd = n->fd;
    pthread_mutex_unlock(&fd_node_mux);
    if (fstat64(fd, &st) == -1)
        return -1;
    return 0;
}

int pathmonitor_start(void *hdl)
{
    int rc;

    if (pm_chid != -1) {
        if (verbose > 0)
            MME_LOG(3, "pathmonitor_start", 329, 1, "Device detection already running. ");
        errno = EEXIST;
    } else if (conf_get_element("Devices/ipm") == NULL) {
        if (verbose > 1)
            MME_LOG(5, "pathmonitor_start", 345, 2, "Unable to get \"Devices/ipm\" configuration element: %s (%d).", strerror(errno), errno);
    } else {
        pthread_attr_init(&pm_attr);
        pthread_attr_setdetachstate(&pm_attr, PTHREAD_CREATE_DETACHED);
        pm_args.auto_sync = auto_sync;
        pm_args.hdl = hdl;
        rc = pthread_create(NULL, &pm_attr, pathmonitor, &pm_args);
        if (rc == 0)
            return 0;
        errno = rc;
        MME_LOG(2, "pathmonitor_start", 360, 0, "Unable to start path monitor thread: %s (%d)", strerror(rc), errno);
    }
    return -1;
}

int pathmonitor_stop(void)
{
    if (MsgSendPulse(pm_coid, sched_get_priority_max(SCHED_FIFO), 4, 0) == -1) {
        MME_LOG(2, "pathmonitor_stop", 375, 0, "Unable to terminate monitor thread: %s (%d).", strerror(errno), errno);
        return -1;
    }
    return 0;
}

int pm_cond_timedwait(pthread_cond_t *cond, pthread_mutex_t *mutex, const struct timespec *ts)
{
    uint64_t ns;
    int rc;

    ns = (uint64_t)(unsigned)ts->tv_sec * 1000000000 + ts->tv_nsec;
    rc = TimerTimeout_r(CLOCK_MONOTONIC, _NTO_TIMEOUT_CONDVAR, NULL, &ns, NULL);
    if (rc == 0)
        rc = pthread_cond_wait(cond, mutex);
    return rc;
}
