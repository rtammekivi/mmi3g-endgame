#include "mmeint.h"

struct mss_plugin {
    char pad[32];
    int (*sync_flags)(void *db, uint64_t msid, uint64_t *flags);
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
};

int ntfy_add_event(uint64_t ntfy, int type, int event, void *data, int len);
int mmpl_ms_sync(void *db, uint64_t msid, const char *mountpath, const char *folder, const char *file, int id, int flag, uint64_t fid);

int ms_attempt_sync(void *db, char autosync, struct ms_cache *e, int *busy) __asm__("FUN_08194900");

int ms_attempt_sync(void *db, char autosync, struct ms_cache *e, int *busy)
{
    uint64_t flags;
    int sync;

    sync = 1;
    flags = 0;
    if (e->plugin == NULL) {
        MME_LOG(2, "ms_attempt_sync", 713, 0, "Media store with ID %llu has no MSS.", e->msid);
    } else if (e->plugin->sync_flags != NULL && e->plugin->sync_flags(db, e->msid, &flags) != -1 && (flags & 8)) {
        if (verbose > 2)
            MME_LOG(5, "ms_attempt_sync", 729, 3, "Media store %llu at \"%s\" cannot be automatically synchronized.", e->msid, e->path);
        sync = 0;
    }
    if (*busy == 0 && autosync && sync) {
        int flag = 0x4007;
        const char *folder = "";
        mmpl_ms_sync(db, e->msid, e->path, folder, NULL, 0, flag, 0);
    } else
        ntfy_add_event(0, 2, 30, &e->msid, 8);
    return 0;
}

__asm__(".global s_0820e678\n\t.set s_0820e678, .LC3");
