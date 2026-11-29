#include "mmeint.h"

struct sync_thread {
    char pad[16];
    uint64_t start;
};

int mss_syncplaylists(struct sync_ctx *c, uint64_t folderid);
int mmpl_folders_set_synced(void *db, uint64_t folderid, int synced, int recursive, uint64_t stamp);
unsigned id_list_build(char *buf, unsigned size, uint64_t *ids, unsigned n) __asm__("FUN_08171280");

int mss_fsrecurse_syncplaylists(struct sync_ctx *c)
{
    char *folder;
    uint64_t folderid;
    int rc;

    folder = sync_target_folder_get(c->thread);
    if (folder == 0) {
        if (verbose > 1)
            mme_log(5, "mss_fsrecurse_syncplaylists", 681, 2, "msid=%llu -- %s PASS --", c->msid, "Third");
        return mss_syncplaylists(c, 0);
    }
    folderid = mmpl_get_folderid(c->db, c->msid, folder);
    if (folderid == 0) {
        MME_LOG(2, "mss_fsrecurse_syncplaylists", 695, 0, "No folder ID found for \"%s\".", folder);
        return 6;
    }
    if (mmpl_folders_set_unsynced(c->db, folderid, 0, 4) != 0)
        return 6;
    rc = mss_syncplaylists(c, folderid);
    if (rc & 0x80)
        return rc;
    if (mmpl_folders_set_synced(c->db, folderid, 0, 4, ((struct sync_thread *)c->thread)->start) != 0)
        return 6;
    return 0;
}

unsigned id_list_build(char *buf, unsigned size, uint64_t *ids, unsigned n)
{
    char tmp[24];
    char *p;
    unsigned i;
    int len;
    char *s;

    p = buf;
    i = 0;
    if (n) {
        len = sprintf(p, "%llu", ids[i++]);
        p += len;
    }
    for (; i < n; i++) {
        len = snprintf(tmp, sizeof(tmp), "%llu", ids[i]);
        s = buf - 2;
        if ((unsigned)(p - s + len) > size)
            break;
        *p++ = ',';
        memcpy(p, tmp, len + 1);
        p += len;
    }
    return i;
}
