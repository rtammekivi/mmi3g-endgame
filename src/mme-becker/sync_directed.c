#include "sync.h"
#include <pthread.h>

#define sync_directed_mutex (*(pthread_mutex_t *)0x0822bcf4)
#define sync_directed_id (*(int *)0x0822bcf0)

int sync_directed_supported(void *db, uint64_t msid) __asm__("FUN_081a3b00");
int ms_sync_start(void *db, uint64_t msid, const char *folder, const char *file, int flag, int id, uint64_t fid);

int sync_directed(void *db, uint64_t msid, const char *folder, const char *file, uint64_t fid, int flag)
{
    int rc;
    int id;

    if (sync_directed_supported(db, msid) != 1) {
        if (verbose > 0)
            MME_LOG(3, "sync_directed", 2467, 1, "Directed synchronization not supported on media store %llu.", msid);
        errno = ENOTSUP;
        return -1;
    }
    rc = pthread_mutex_lock(&sync_directed_mutex);
    if (rc != 0) {
        MME_LOG(1, "sync_directed", 2477, 0, "Unable to take mutex: %s (%d).", strerror(rc), rc);
        errno = rc;
        return -1;
    }
    if (++sync_directed_id <= 0)
        sync_directed_id = 1;
    id = sync_directed_id;
    pthread_mutex_unlock(&sync_directed_mutex);
    if (ms_sync_start(db, msid, folder, file, flag, id, fid) == -1)
        return -1;
    return id;
}
