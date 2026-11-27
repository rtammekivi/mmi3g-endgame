#include "mmeint.h"

int mss_fsrecurse_sync_metadata(struct sync_ctx *c)
{
    char *folder;
    uint64_t folderid;

    if (sync_thread_is_cancelled(c->thread))
        return 0x85;
    folder = sync_target_folder_get(c->thread);
    if (folder == 0) {
        if (verbose > 1)
            mme_log(5, "mss_fsrecurse_sync_metadata", 217, 2, "msid=%llu -- Second PASS --", c->msid);
        folderid = mmpl_ms_root_folder_id_get(c->db, c->msid);
        if (folderid == 0) {
            mme_log(2, "mss_fsrecurse_sync_metadata", 225, 0, "No root folder ID found for media store %llu.", c->msid);
            return 6;
        }
    } else {
        folderid = mmpl_get_folderid(c->db, c->msid, folder);
        if (folderid == 0) {
            mme_log(2, "mss_fsrecurse_sync_metadata", 235, 0, "No folder ID found for \"%s\".", folder);
            return 6;
        }
    }
    if (mmpl_folders_set_unsynced(c->db, folderid, 0, 2) != 0)
        return 6;
    return mss_bfs_sync_pass2(c, folderid, 1);
}
