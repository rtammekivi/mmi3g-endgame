#include "sync.h"
#include <errno.h>

struct sync_limit_event {
    int type;
    int pad;
    uint64_t msid;
    int status;
    int max;
};

int sync_max_lib_entries_get(void *db, uint64_t msid, struct sync_thread *t);
int bfs_trim_folder(struct sync_ctx *c, uint64_t folderid, char *path, int depth) __asm__("FUN_08171dc0");

int mss_bfsrecurse_folder_trim(struct sync_ctx *c, uint64_t folderid, const char *folder)
{
    char path[4000];
    struct sync_limit_event ev;
    struct sync_thread *t;
    int rc;

    if (!((struct sync_thread *)c->thread)->pad1f69) {
        if (snprintf(path, sizeof(path), "%s%s", c->mountpath, folder) < 0) {
            MME_LOG(1, "mss_bfsrecurse_folder_trim", 1413, 0, "Error building full path for folder \"%s\" on mount path \"%s\": %s (%d).", folder, c->mountpath, strerror(errno), errno);
            return 6;
        }
        rc = bfs_trim_folder(c, folderid, path, 1);
        if (rc & 0x80)
            return rc;
    }
    if (sync_max_lib_entries_get(c->db, c->msid, c->thread) == -1)
        return 0x86;
    t = c->thread;
    if ((unsigned)t->lib_entries >= (unsigned)t->max_lib_entries) {
        if (verbose > 0)
            mme_log(5, "mss_bfsrecurse_folder_trim", 1438, 1, "At sync limit of %u library entries for media store %llu.", t->max_lib_entries, c->msid);
        ev.type = 7;
        ev.msid = c->msid;
        ev.status = ((struct sync_thread *)c->thread)->status;
        ev.max = ((struct sync_thread *)c->thread)->max_lib_entries;
        ntfy_add_event(0, 2, 23, &ev, sizeof(ev));
        ((struct sync_thread *)c->thread)->lib_entries++;
        return 7;
    }
    if (verbose > 4)
        mme_log(5, "mss_bfsrecurse_folder_trim", 1458, 5, "Media store %llu has %u library entries; is limited to %u.", c->msid, ((struct sync_thread *)c->thread)->lib_entries, ((struct sync_thread *)c->thread)->max_lib_entries);
    return 0;
}
