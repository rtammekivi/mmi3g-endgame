#include "mmeint.h"
#include <pthread.h>

struct mss_plugin {
    char pad[32];
    int (*caps)(void *db, uint64_t msid, uint64_t *caps);
};

struct ms_cache {
    char pad[40];
    struct mss_plugin *plugin;
};

struct mmdev_ms_info {
    char *a;
    int pad4[3];
    char *b;
    char *c;
};

extern pthread_mutex_t ms_cache_mux __asm__("d_0822bc20");
extern const char msg_lock_ms_cache[] __asm__("s_0820def0");

int ms_cache_find(uint64_t msid, struct ms_cache **out) __asm__("FUN_08193d00");
struct mss_plugin *getMssPluginByMsid(void *db, uint64_t msid);

int ms_is_capability_supported(void *db, uint64_t msid, unsigned cap)
{
    struct ms_cache *e;
    uint64_t caps;
    struct mss_plugin *plugin;

    caps = 0;
    if (pthread_mutex_lock(&ms_cache_mux) != 0) {
        MME_LOG(1, "ms_is_capability_supported", 2489, 0, msg_lock_ms_cache);
        return -1;
    }
    if (ms_cache_find(msid, &e) == 0)
        plugin = e->plugin;
    else
        plugin = getMssPluginByMsid(db, msid);
    pthread_mutex_unlock(&ms_cache_mux);
    if (plugin == NULL) {
        if (verbose > 0)
            MME_LOG(3, "ms_is_capability_supported", 2512, 1, "No MSS found for media store %llu; cannot determine capabilities.", msid);
        errno = ENOTSUP;
        return -1;
    }
    if (plugin->caps == NULL) {
        if (verbose > 0)
            MME_LOG(3, "ms_is_capability_supported", 2522, 1, "Media store %llu does not return capabilities; cannot determine capabilities.", msid);
        errno = ENOTSUP;
        return -1;
    }
    if (plugin->caps(db, msid, &caps) == -1) {
        if (verbose > 0)
            MME_LOG(3, "ms_is_capability_supported", 2530, 1, "Unable to get capbilities of media store %llu; cannot determine capabilities.", msid);
        errno = ENOTSUP;
        return -1;
    }
    if (((unsigned)caps & cap) == 0)
        return 0;
    return 1;
}

void mmdev_ms_info_free(struct mmdev_ms_info *i)
{
    free(i->a);
    free(i->b);
    free(i->c);
}
