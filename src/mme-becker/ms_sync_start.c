#include "sync.h"

int mmpl_ms_isactive(void *db, uint64_t msid);
int mmpl_ms_getmountpath_bymsid(void *db, uint64_t msid, char *path, int size);
int mmpl_ms_sync(void *db, uint64_t msid, const char *mountpath, const char *folder, const char *file, int id, int flag, uint64_t fid);

int ms_sync_start(void *db, uint64_t msid, const char *folder, const char *file, int flag, int id, uint64_t fid)
{
    char mountpath[256];
    int rc;

    rc = -1;
    do {
        if (mmpl_ms_isactive(db, msid) == 0) {
            MME_LOG(2, "ms_sync_start", 2401, 0, "Unable to synchronize msid %llu; not active.", msid);
            errno = EAGAIN;
            break;
        }
        rc = mmpl_ms_getmountpath_bymsid(db, msid, mountpath, sizeof mountpath);
        if (rc < 0) {
            MME_LOG(2, "ms_sync_start", 2410, 0, "Unable to get mountpath for msid %llu: %s (%d).", msid, strerror(errno), errno);
            break;
        }
        rc = mmpl_ms_sync(db, msid, mountpath, folder, file, id, flag, fid);
    } while (0);
    return rc;
}
