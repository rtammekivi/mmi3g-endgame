#include "mmeint.h"

struct ms_cache {
    char pad[52];
    char *location;
};

int qdb_statement(void *hdl, const char *fmt, ...);
char *qdb_geterrmsg(void *hdl);
uint64_t mmpl_get_time_now(void);
int sync_cancel_all(uint64_t msid);
int browse_cancel_msid(uint64_t msid);

int ms_cache_location_update(struct ms_cache *e, const char *loc) __asm__("FUN_08194060");
int ms_cancel_use(void **db, uint64_t msid) __asm__("FUN_08194140");
int slots_table_set_inactive(void *hdl, uint64_t msid) __asm__("FUN_08194240");
int slots_table_set_active(void *hdl, uint64_t slotid, uint64_t msid) __asm__("FUN_08194300");
int mediastores_entry_update_lastseen(void **db, uint64_t msid) __asm__("FUN_08194400");

int ms_cache_location_update(struct ms_cache *e, const char *loc)
{
    int changed;

    changed = 0;
    if (e->location != NULL) {
        if (loc != NULL) {
            if (strcmp(e->location, loc) != 0) {
                free(e->location);
                e->location = strdup(loc);
                if (e->location != NULL)
                    changed = 1;
                else
                    MME_LOG(1, "ms_cache_location_update", 360, 0, "Unable to duplicate location; out of memory.");
            }
        } else {
            free(e->location);
            e->location = NULL;
            changed = 1;
        }
    } else if (loc != NULL) {
        e->location = strdup(loc);
        if (e->location != NULL)
            changed = 1;
        else
            MME_LOG(1, "ms_cache_location_update", 376, 0, "Unable to duplicate location; out of memory.");
    }
    return changed;
}

int ms_cancel_use(void **db, uint64_t msid)
{
    char *err;

    sync_cancel_all(msid);
    if (browse_cancel_msid(msid) == -1)
        MME_LOG(2, "ms_cancel_use", 408, 0, "Could not cancel browsers %s", strerror(errno));
    if (qdb_statement(*db, "DELETE  FROM browse WHERE msid=%llu;", msid) == -1) {
        err = qdb_geterrmsg(*db);
        MME_LOG(171, "ms_cancel_use", 419, 0, "Error deleting browse entry for media store with ID %llu: (qdb error: %s)", msid, err ? err : "null");
        return -1;
    }
    return 0;
}

int slots_table_set_inactive(void *hdl, uint64_t msid)
{
    char *err;

    if (qdb_statement(hdl, "UPDATE slots   SET active = 0,       msid   = 0 WHERE msid   = %llu;", msid) == -1) {
        err = qdb_geterrmsg(hdl);
        MME_LOG(171, "slots_table_set_inactive", 446, 0, "Unable to set stots table entry inactive for media store with ID %llu: (qdb error: %s)", msid, err ? err : "null");
        return -1;
    }
    if (verbose > 2)
        MME_LOG(5, "slots_table_set_inactive", 449, 3, "Set slot inactive for media store with ID %llu.", msid);
    return 0;
}

int slots_table_set_active(void *hdl, uint64_t slotid, uint64_t msid)
{
    char *err;

    if (qdb_statement(hdl, "UPDATE slots   SET active = 1,       msid   = %llu WHERE slotid = %llu;", msid, slotid) == -1) {
        do { err = qdb_geterrmsg(hdl); mme_log(171, "slots_table_set_active", 476, 0, "Unable to set slots table row %llu active for media store with ID %llu: (qdb error: %s)", slotid, msid, err ? err : "null"); } while (0);
        return -1;
    }
    if (verbose > 2)
        MME_LOG(5, "slots_table_set_active", 480, 3, "Set slot %llu active for media store with ID %llu.", slotid, msid);
    return 0;
}

int mediastores_entry_update_lastseen(void **db, uint64_t msid)
{
    char *err;

    if (qdb_statement(*db, "UPDATE mediastores   SET lastseen  = %llu WHERE msid = %llu;", mmpl_get_time_now(), msid) == -1) {
        err = qdb_geterrmsg(*db);
        MME_LOG(171, "mediastores_entry_update_lastseen", 503, 0, "Unable to update lastseen for media store %llu: (qdb error: %s)", msid, err ? err : "null");
        return -1;
    }
    return 0;
}
