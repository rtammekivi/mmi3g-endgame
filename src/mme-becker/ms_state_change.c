#include "mmeint.h"
#include <pthread.h>

struct mss_plugin {
    char pad[48];
    int (*concurrency_limit)(uint64_t msid, const char *path);
};

struct ms_cache {
    struct ms_cache *next;
    int pad4;
    uint64_t msid;
    char *id;
    char *name;
    char *path;
    int pad28;
    int state;
    int pad36;
    struct mss_plugin *plugin;
    char *drvid;
};

extern pthread_mutex_t ms_cache_mux __asm__("d_0822bc20");
extern struct ms_cache *ms_cache_head __asm__("d_0822bc1c");
extern char auto_sync;
extern const char msg_lock_ms_cache[] __asm__("s_0820def0");
extern const char msg_ms_cache_entry[] __asm__("s_0820ef7c");
extern const char str_empty[] __asm__("s_0820efc0");
extern const char msg_ms_state_change_ctx[] __asm__("s_0820f1e8");

const char *mme_ms_state_str(int state);
int mme_mediastore_change(uint64_t msid, int oldstate, int newstate);
int ms_cache_find(uint64_t msid, struct ms_cache **e) __asm__("FUN_08193d00");
int ms_state_set(void *db, struct ms_cache *e, int state, int a, int b, int c, int auto_sync) __asm__("FUN_08196080");
void ms_unlocked(void *db, uint64_t msid) __asm__("FUN_08194140");

int ms_state_change(void *db, uint64_t msid, int state, int a, int b, char c)
{
    struct ms_cache *e;
    struct ms_cache *n;
    int old;
    int rc;

    e = NULL;
    if (pthread_mutex_lock(&ms_cache_mux) != 0) {
        MME_LOG(1, "ms_state_change", 3791, 0, msg_lock_ms_cache);
        return -1;
    }
    for (n = ms_cache_head; n != NULL; n = n->next)
        if (verbose > 5)
            MME_LOG(5, "ms_state_change", 3792, 6, msg_ms_cache_entry, n->msid, mme_ms_state_str(n->state),
                n->name ? n->name : str_empty, n->path ? n->path : str_empty,
                n->id ? n->id : str_empty, n->drvid ? n->drvid : str_empty);
    if (ms_cache_find(msid, &e) == -1) {
        pthread_mutex_unlock(&ms_cache_mux);
        if (verbose > 0)
            MME_LOG(3, "ms_state_change", 3802, 1, "No cache entry found for media store with ID %llu on state change notification.", msid);
        return -1;
    }
    old = e->state;
    rc = ms_state_set(db, e, state, a, b, c, auto_sync);
    pthread_mutex_unlock(&ms_cache_mux);
    if (old == 3 && rc == 0)
        ms_unlocked(db, msid);
    if (rc == 0 && mme_mediastore_change(msid, old, state) == -1)
        MME_LOG(2, "ms_state_change", 3832, 0, msg_ms_state_change_ctx);
    return rc;
}

int mme_ms_mountpath_get(uint64_t msid, char *buf, unsigned len)
{
    struct ms_cache *e;
    int n;

    if (pthread_mutex_lock(&ms_cache_mux) != 0) {
        MME_LOG(1, "mme_ms_mountpath_get", 3844, 0, msg_lock_ms_cache);
        return -1;
    }
    if (ms_cache_find(msid, &e) == -1) {
        pthread_mutex_unlock(&ms_cache_mux);
        return -1;
    }
    n = strlen(e->path);
    if (buf != NULL && len != 0) {
        strncpy(buf, e->path, n + 1 > len ? len : n + 1);
        buf[len - 1] = 0;
    }
    pthread_mutex_unlock(&ms_cache_mux);
    return n + 1;
}

int mme_ms_concurrency_limit_get(uint64_t msid)
{
    struct ms_cache *e;
    int rc;

    if (pthread_mutex_lock(&ms_cache_mux) != 0) {
        MME_LOG(1, "mme_ms_concurrency_limit_get", 3869, 0, msg_lock_ms_cache);
        return -1;
    }
    rc = ms_cache_find(msid, &e);
    if (rc == 0) {
        if (e->plugin != NULL) {
            if (e->plugin->concurrency_limit != NULL)
                rc = e->plugin->concurrency_limit(msid, e->path);
            else
                rc = 0;
        } else
            rc = 1;
    }
    pthread_mutex_unlock(&ms_cache_mux);
    return rc;
}
