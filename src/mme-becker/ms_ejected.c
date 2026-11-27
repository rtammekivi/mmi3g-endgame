#include "mmeint.h"
#include <pthread.h>
#include <devctl.h>

struct mmdev_handler {
    const char *name;
    char pad4[20];
    int (*get_state)(void *db, const char *path, uint64_t msid, int *state, char *location, int size);
};

struct ms_cache {
    struct ms_cache *next;
    int pad4;
    uint64_t msid;
    char *id;
    char *name;
    char *path;
    char *mountpath;
    int state;
    struct mmdev_handler *mmdev;
};

extern pthread_mutex_t ms_cache_mux __asm__("d_0822bc20");
extern const char msg_lock_ms_cache[] __asm__("s_0820def0");

int ms_cache_find(uint64_t msid, struct ms_cache **out) __asm__("FUN_08193d00");
int ms_state_change_internal(void *db, struct ms_cache *e, int newstate, const char *location, const char *mountpath, char startup, char autosync) __asm__("FUN_08196080");
int ms_cancel_use(void *db, uint64_t msid) __asm__("FUN_08194140");
int mme_mediastore_change(uint64_t msid, int oldstate, int newstate);

int ms_devctl_path(int fd, char *path, int size) __asm__("FUN_081967e0");

int ms_devctl_path(int fd, char *path, int size)
{
    int rc;
    size_t len;

    rc = devctl(fd, 0x41000212, path, size, NULL);
    if (rc == 0) {
        len = strlen(path);
        if (len != 0 && path[len - 1] == '/') {
            path[len - 1] = rc;
            return 0;
        }
    }
    return -1;
}

int ms_ejected(void *db, uint64_t slotid, const char *path, uint64_t msid)
{
    char location[128];
    struct ms_cache *e;
    int newstate;
    int oldstate;
    const char *mountpath;
    int rc;

    mountpath = path;
    newstate = 1;
    if (verbose > 1)
        MME_LOG(5, "ms_ejected", 2393, 2, "Media store at \"%s\" with ID %llu is being ejected.", mountpath, msid);
    if (msid == 0) {
        errno = EINVAL;
        return -1;
    }
    if (pthread_mutex_lock(&ms_cache_mux) != 0) {
        MME_LOG(1, "ms_ejected", 2400, 0, msg_lock_ms_cache);
        return -1;
    }
    if ((rc = ms_cache_find(msid, &e)) == -1) {
        pthread_mutex_unlock(&ms_cache_mux);
        MME_LOG(2, "ms_ejected", 2409, 0, "No cache entry found for media store with ID %llu on ejection notification.", msid);
        return -1;
    }
    oldstate = e->state;
    location[0] = 0;
    if (e->mountpath != NULL && strcmp(path, e->mountpath) == 0) {
        if (verbose > 2)
            MME_LOG(5, "ms_ejected", 2432, 3, "Media store ejected at mount path of \"%s\".", e->path);
        mountpath = e->mountpath;
    }
    if (e->mmdev != NULL && e->mmdev->get_state != NULL && (rc = e->mmdev->get_state(db, mountpath, msid, &newstate, location, sizeof location)) == -1) {
        if (verbose > 0)
            MME_LOG(3, "ms_ejected", 2447, 1, "mmdev handler \"%s\" returned error getting state for media store with ID %llu at \"%s\".", e->mmdev->name, msid, mountpath);
        pthread_mutex_unlock(&ms_cache_mux);
        return -1;
    }
    rc = ms_state_change_internal(db, e, newstate, location, mountpath, 0, 0);
    pthread_mutex_unlock(&ms_cache_mux);
    if (oldstate == 3 && rc == 0)
        ms_cancel_use(db, msid);
    if (rc == 0 && mme_mediastore_change(msid, oldstate, newstate) == -1)
        MME_LOG(2, "ms_ejected", 2474, 0, "Error informing control contexts about media store state change.");
    return rc;
}

__asm__(".global s_0820f1e8\n\t.set s_0820f1e8, .LC5");
