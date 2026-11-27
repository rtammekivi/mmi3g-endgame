#include <alloca.h>
#include "mmeint.h"

struct ms_cache {
    char pad[16];
    char *id;
    char *name;
    char *path;
    char pad28[16];
    char *drvid;
    char *mssname;
    char *location;
};

extern const char str_none[] __asm__("s_0820ef74");

int qdb_rows(void *res);
int qdb_freeresult(void *res);
void *qdb_cell(void *res, int row, int col);
int ms_delete(void **db, uint64_t msid);
int ms_id_instance_get(const char *id) __asm__("FUN_08194a60");
int ms_id_instance_set(char **id, int instance) __asm__("FUN_08194ac0");
int ms_instance_id_adjust(struct ms_cache *e) __asm__("FUN_081971e0");

int ms_active_find(void **db, struct ms_cache *e, uint64_t *out) __asm__("FUN_081972a0");

int ms_active_find(void **db, struct ms_cache *e, uint64_t *out)
{
    struct sql_arg args[3];
    void *res;
    void *res2;
    uint64_t msid;
    int state;
    char *mountpath;
    char *location;
    int nrows;
    char *s;
    int n;
    int inst;
    int i;
    int rc;
    uint64_t dmsid;
    char *did;

    msid = 0;
    state = 1;
    mountpath = NULL;
    location = NULL;
    args[0].idx = 1;
    args[0].type = 3;
    args[0].len = strlen(e->id);
    args[0].data = e->id;
    args[1].idx = 2;
    args[1].type = 3;
    args[1].len = strlen(e->mssname);
    args[1].data = e->mssname;
    if (sql_exec(db, 0xe6, "SELECT msid, driver_identifier, active, available, mountpath, location  FROM mediastores WHERE identifier=?1   AND mssname=?2 LIMIT 1;", args, 2, &res) == -1) {
        MME_LOG(2, "ms_active_find", 2737, 0, "Unable to look for media store entry with identifier \"%s\":", e->id);
        return -1;
    }
    if (qdb_rows(res) == 0) {
        qdb_freeresult(res);
        if (e->drvid == NULL)
            goto done;
        args[0].idx = 1;
        args[0].type = 3;
        args[0].len = strlen(e->drvid);
        args[0].data = e->drvid;
        if (sql_exec(db, 0xe7, "SELECT msid, identifier, active, available, mountpath, location  FROM mediastores WHERE driver_identifier=?1 LIMIT 1;", args, 1, &res) == -1) {
            MME_LOG(2, "ms_active_find", 2755, 0, "Unable to find media store entry for driver-based ID \"%s\":", e->drvid);
            return -1;
        }
        if (qdb_rows(res) == 0) {
            qdb_freeresult(res);
            goto done;
        }
        msid = *(uint64_t *)qdb_cell(res, 0, 0);
        if (*(uint64_t *)qdb_cell(res, 0, 2) == 1)
            state = 3;
        else if (*(uint64_t *)qdb_cell(res, 0, 3) == 1)
            state = 2;
        if (qdb_cell(res, 0, 4) != NULL) {
            n = strlen(qdb_cell(res, 0, 4)) + 1;
            mountpath = alloca(n);
            if (mountpath != NULL)
                memcpy(mountpath, qdb_cell(res, 0, 4), n);
            else
                MME_LOG(1, "ms_active_find", 2780, 0, "Unable to allocate space for mountpath.");
        }
        if (qdb_cell(res, 0, 5) != NULL) {
            n = strlen(qdb_cell(res, 0, 5)) + 1;
            location = alloca(n);
            if (location != NULL)
                memcpy(location, qdb_cell(res, 0, 5), n);
            else
                MME_LOG(1, "ms_active_find", 2790, 0, "Unable to allocate space for location.");
        }
        if (qdb_cell(res, 0, 1) != NULL) {
            if (verbose >= 0)
                MME_LOG(3, "ms_active_find", 2799, 0, "Found media store with drive-based ID \"%s\" but with identifier of \"%s\"; over-writing identifier.", e->drvid, e->id);
        } else if (verbose > 1)
            MME_LOG(5, "ms_active_find", 2803, 2, "Found existing media store entry with ID %llu at path \"%s\".", msid, e->path);
        qdb_freeresult(res);
        args[0].idx = 1;
        args[0].type = 3;
        args[0].len = strlen(e->id);
        args[0].data = e->id;
        args[1].idx = 2;
        args[1].type = 3;
        args[1].len = strlen(e->mssname);
        args[1].data = e->mssname;
        args[2].idx = 3;
        args[2].type = 3;
        args[2].len = strlen(e->drvid);
        args[2].data = e->drvid;
        if (sql_exec(db, 0xe8, "UPDATE mediastores   SET identifier=?1,       mssname=?2 WHERE driver_identifier=?3;", args, 3, NULL) == -1)
            MME_LOG(2, "ms_active_find", 2822, 0, "Unable to update identifier of media store with driver-based ID of \"%s\":", e->drvid);
        goto done;
    }
    msid = *(uint64_t *)qdb_cell(res, 0, 0);
    s = qdb_cell(res, 0, 1);
    if (*(uint64_t *)qdb_cell(res, 0, 2) == 1)
        state = 3;
    else if (*(uint64_t *)qdb_cell(res, 0, 3) == 1)
        state = 2;
    if (qdb_cell(res, 0, 4) != NULL) {
        n = strlen(qdb_cell(res, 0, 4)) + 1;
        mountpath = alloca(n);
        if (mountpath != NULL)
            memcpy(mountpath, qdb_cell(res, 0, 4), n);
        else
            MME_LOG(1, "ms_active_find", 2849, 0, "Unable to allocate space for mountpath.");
    }
    if (qdb_cell(res, 0, 5) != NULL) {
        n = strlen(qdb_cell(res, 0, 5)) + 1;
        location = alloca(n);
        if (location != NULL)
            memcpy(location, qdb_cell(res, 0, 5), n);
        else
            MME_LOG(1, "ms_active_find", 2859, 0, "Unable to allocate space for location.");
    }
    if (e->drvid != NULL) {
        if (s != NULL && strcmp(s, e->drvid) == 0) {
            if (verbose > 1)
                MME_LOG(5, "ms_active_find", 2872, 2, "Found existing media store entry with ID %llu at path \"%s\".", msid, e->path);
        } else {
            args[0].idx = 1;
            args[0].type = 3;
            args[0].len = strlen(e->drvid);
            args[0].data = e->drvid;
            args[1].idx = 2;
            args[1].type = 3;
            args[1].len = strlen(e->id);
            args[1].data = e->id;
            if (sql_exec(db, 0xe9, "SELECT msid, identifier, available  FROM mediastores WHERE driver_identifier=?1   AND identifier!=?2   AND identifier NOTNULL;", args, 2, &res2) == -1)
                MME_LOG(2, "ms_active_find", 2894, 0, "Error attempting to find existing media store with duplicate driver-based ID of \"%s\":", e->drvid);
            else {
                nrows = qdb_rows(res2);
                for (i = 0; i < nrows; i++) {
                    dmsid = *(uint64_t *)qdb_cell(res2, i, 0);
                    did = qdb_cell(res2, i, 1);
                    if (*(uint64_t *)qdb_cell(res2, i, 2) != 0)
                        MME_LOG(2, "ms_active_find", 2923, 0, "Found available media store with ID %llu with matching driver-based ID of \"%s\".", dmsid, e->drvid);
                    else {
                        if (verbose > 2)
                            MME_LOG(5, "ms_active_find", 2930, 3, "Deleting existing media store entry with ID %llu and identifier \"%s\"; found as duplicate to media store at path \"%s\".", dmsid, did ? did : str_none, e->path);
                        ms_delete(db, dmsid);
                    }
                }
                qdb_freeresult(res2);
            }
            inst = ms_id_instance_get(e->id);
            if (inst == -1) {
                MME_LOG(2, "ms_active_find", 2943, 0, "Unable to get media store instance value from identifier.");
                qdb_freeresult(res);
                return -1;
            }
            if (inst != 0 && (rc = ms_id_instance_set(&e->drvid, inst)) == -1) {
                qdb_freeresult(res);
                return -1;
            }
            args[0].idx = 1;
            args[0].type = 3;
            args[0].len = strlen(e->drvid);
            args[0].data = e->drvid;
            args[1].idx = 2;
            args[1].type = 3;
            args[1].len = strlen(e->id);
            args[1].data = e->id;
            if (sql_exec(db, 0xea, "UPDATE mediastores   SET driver_identifier=?1 WHERE identifier=?2;", args, 2, NULL) == -1)
                MME_LOG(2, "ms_active_find", 2970, 0, "Unable to update driver-based ID of media store with identifier of \"%s\":", e->id);
        }
    }
    qdb_freeresult(res);
done:
    if (msid == 0) {
        if (verbose > 2)
            MME_LOG(5, "ms_active_find", 2982, 3, "No media store entry found.");
        return 0;
    }
    if (verbose > 2)
        MME_LOG(5, "ms_active_find", 2984, 3, "Found media store with ID %llu.", msid);
    if (state != 1 && ((mountpath != NULL && strcmp(mountpath, e->path) != 0) || (location != NULL && e->location != NULL && strcmp(location, e->location) != 0))) {
        if (verbose > 4)
            MME_LOG(5, "ms_active_find", 3002, 5, "Media store %llu has mountpath \"%s\"; inserted is \"%s\".", msid, mountpath, e->path);
        if ((rc = ms_instance_id_adjust(e)) == -1)
            return rc;
        return ms_active_find(db, e, out);
    }
    *out = msid;
    return 0;
}

__asm__(".global s_0820f6f8\n\t.set s_0820f6f8, .LC5");
__asm__(".global s_0820f720\n\t.set s_0820f720, .LC6");
__asm__(".global s_0820fb34\n\t.set s_0820fb34, .LC20");
