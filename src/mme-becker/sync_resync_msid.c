#include "sync.h"

int mmpl_ms_folder_path_get(void *db, uint64_t msid, char *path, uint64_t folderid);
int ms_sync_start(void *db, uint64_t msid, const char *folder, const char *file, int flag, int id, uint64_t fid);

int sync_resync_msid(void *db, uint64_t msid, uint64_t folderid, int flag)
{
    char path[256];

    if (folderid != 0) {
        if (mmpl_ms_folder_path_get(db, msid, path, folderid) < 0) {
            MME_LOG(2, "sync_resync_msid", 2436, 0, "Unable to get path for folder %llu on msid %llu: %s (%d).", folderid, msid, strerror(errno), errno);
            return -1;
        }
    } else {
        path[0] = 0;
    }
    return ms_sync_start(db, msid, path, NULL, flag, 0, 0);
}
