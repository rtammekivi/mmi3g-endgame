#include "sync.h"
#include <pthread.h>

struct sync_prio_folder {
    struct sync_prio_folder *next;
    int pad4;
    uint64_t folderid;
    uint64_t msid;
    char attempted;
};

#define sync_prio_mutex (*(pthread_mutex_t *)0x08233698)
#define sync_prio_folders (*(struct sync_prio_folder **)0x0822bcd8)
#define sync_prio_max_depth (*(unsigned *)0x0822ba18)

int sql_exec_uint64(void *db, int flags, const char *sql, struct sql_arg *args, int nargs, uint64_t *out);
int ms_is_capability_supported(void *db, uint64_t msid, int cap);

int sync_prioritized_supported(void *db, uint64_t msid) __asm__("FUN_081a3ae0");
int sync_prioritized_supported(void *db, uint64_t msid)
{
    return ms_is_capability_supported(db, msid, 16);
}

int sync_directed_supported(void *db, uint64_t msid) __asm__("FUN_081a3b00");
int sync_directed_supported(void *db, uint64_t msid)
{
    return ms_is_capability_supported(db, msid, 4);
}

int sync_set_prioritized_folderid(void *db, uint64_t folderid)
{
    struct sql_arg arg;
    uint64_t msid;
    struct sync_prio_folder *p;
    struct sync_prio_folder *prev;
    int rc;

    prev = NULL;
    arg.idx = 1;
    arg.type = 1;
    arg.len = 8;
    arg.data = &folderid;
    rc = sql_exec_uint64(db, 22, "SELECT msid FROM folders WHERE folderid=?1 LIMIT 1;", &arg, 1, &msid);
    if (rc == -1) {
        MME_LOG(2, "sync_set_prioritized_folderid", 2290, 0, "Unable to get media store ID for folder with ID %llu:", folderid);
        return -1;
    }
    if (rc == 0) {
        if (verbose > 0)
            MME_LOG(3, "sync_set_prioritized_folderid", 2297, 1, "No media store found for folder ID %llu.", folderid);
        errno = EINVAL;
        return -1;
    }
    if (sync_prioritized_supported(db, msid) != 1) {
        MME_LOG(2, "sync_set_prioritized_folderid", 2305, 0, "Prioritized folders not supported on media store %llu.", msid);
        return -1;
    }
    rc = pthread_mutex_lock(&sync_prio_mutex);
    if (rc != 0) {
        errno = rc;
        return -1;
    }
    rc = 0;
    for (p = sync_prio_folders; p != NULL; prev = p, p = p->next) {
        if (p->msid == msid) {
            p->folderid = folderid;
            p->attempted = 0;
            break;
        }
    }
    if (p == NULL) {
        p = malloc(sizeof *p);
        if (p == NULL) {
            rc = -1;
        } else {
            p->next = NULL;
            p->msid = msid;
            p->folderid = folderid;
            p->attempted = 0;
            if (prev != NULL)
                prev->next = p;
            else
                sync_prio_folders = p;
        }
    }
    pthread_mutex_unlock(&sync_prio_mutex);
    return rc;
}

uint64_t sync_get_prioritized_folderid(uint64_t msid, unsigned depth)
{
    struct sync_prio_folder *p;
    struct sync_prio_folder *prev;
    uint64_t folderid;

    prev = NULL;
    folderid = 0;
    if (pthread_mutex_lock(&sync_prio_mutex) != 0)
        return 0;
    for (p = sync_prio_folders; p != NULL; prev = p, p = p->next) {
        if (p->msid == msid) {
            if (depth < sync_prio_max_depth) {
                folderid = p->folderid;
                if (prev != NULL)
                    prev->next = p->next;
                else
                    sync_prio_folders = p->next;
                free(p);
            } else if (!p->attempted) {
                if (verbose >= 0)
                    MME_LOG(3, "sync_get_prioritized_folderid", 2376, 0, "Unable to select prioritized folder %llu for media store %llu due to recursion depth of %u.", p->folderid, msid, depth);
                p->attempted = 1;
            }
            break;
        }
    }
    pthread_mutex_unlock(&sync_prio_mutex);
    return folderid;
}
