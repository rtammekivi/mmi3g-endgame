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

int mss_bfsrecurse_sync_folder(struct sync_ctx *c, uint64_t folderid, const char *folder)
{
    char ent[168];
    int first;
    int result;
    char *path;
    int size;

    first = 1;
    result = 6;
    if (verbose > 3)
        MME_LOG(5, "mss_bfsrecurse_sync_folder", 265, 4, "Attempting folder sync on media store %llu folder \"%s\".", c->msid, folder);
    size = 4000;
    if ((path = malloc(size)) == 0) {
        MME_LOG(2, "mss_bfsrecurse_sync_folder", 281, 0, "Error allocating %d bytes for path buffer.", size);
        do {
            if (path)
                free(path);
        } while (0);
        return result;
    } else {
        snprintf(path, 3999, "%s%s", c->mountpath, folder);
        result = mss_bfsrecurse(c, path, 4000, ent, folderid, &first, 0);
    }
    do {
        if (path)
            free(path);
    } while (0);
    return result;
}
__asm__(".global s_081ff344\n\t.set s_081ff344, .LC6");
__asm__(".global s_081ff370\n\t.set s_081ff370, .LC7");
