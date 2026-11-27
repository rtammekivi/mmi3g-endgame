#include <alloca.h>
#include "mmeint.h"

struct ms_cache {
    char pad[8];
    uint64_t msid;
    char *id;
    char *name;
    char *path;
    char pad28[16];
    char *drvid;
    char *mssname;
    char *location;
};

#define str_null ((const char *)0x0820e060)
extern const char str_none[] __asm__("s_0820ef74");
extern const char msg_no_mountpath_mem[] __asm__("s_0820f6f8");
extern const char msg_no_location_mem[] __asm__("s_0820f720");
extern const char msg_mountpath_differs[] __asm__("s_0820fb34");

char *qdb_geterrmsg(void *hdl);
int qdb_rows(void *res);
int qdb_freeresult(void *res);
void *qdb_cell(void *res, int row, int col);
uint64_t ms_create(void **db, struct ms_cache *e);
int ms_instance_id_adjust(struct ms_cache *e) __asm__("FUN_081971e0");

int ms_available(void **db, struct ms_cache *e) __asm__("FUN_08197dc0");

int ms_available(void **db, struct ms_cache *e)
{
    struct sql_arg args[2];
    void *res;
    void *res2;
    int state;
    char *location;
    uint64_t msid;
    char *mountpath;
    char *err;
    int n;
    struct sql_arg *a;

    if (e->drvid == NULL) {
        MME_LOG(2, "ms_available", 3076, 0, "Media store at \"%s\" has no driver-based ID, but is not active.", e->path);
        if (e->location != NULL) {
            args[0].idx = 1;
            args[0].type = 3;
            args[0].len = strlen(e->path);
            args[0].data = e->path;
            a = &args[1];
            a->idx = 2;
            a->type = 3;
            a->len = strlen(e->location);
            a->data = e->location;
            if (sql_exec(db, 0xdb, "SELECT msid, name, identifier  FROM mediastores WHERE mountpath=?1   AND driver_identifier ISNULL   AND location=?2 LIMIT 1;", args, 2, &res) == -1) {
                err = qdb_geterrmsg(*db);
                MME_LOG(171, "ms_available", 3103, 0, "Unable to find media store entry at \"%s:%s\": (qdb error: %s)", e->path, e->location, err ? err : str_null);
                return -1;
            }
            if (qdb_rows(res) == 0) {
                if (verbose > 2)
                    MME_LOG(5, "ms_available", 3109, 3, "No existing media store entry at \"%s:%s\".", e->path, e->location);
                qdb_freeresult(res);
                return -1;
            }
            e->msid = *(uint64_t *)qdb_cell(res, 0, 0);
            if (qdb_cell(res, 0, 1) != NULL && (e->name = strdup(qdb_cell(res, 0, 1))) == NULL)
                MME_LOG(2, "ms_available", 3118, 0, "Unable to allocate name of media store with ID %llu.", e->msid);
            if (qdb_cell(res, 0, 2) != NULL && (e->id = strdup(qdb_cell(res, 0, 2))) == NULL)
                MME_LOG(2, "ms_available", 3125, 0, "Unable to allocate identifier of media store with ID %llu.", e->msid);
            qdb_freeresult(res);
            if (verbose > 2)
                MME_LOG(5, "ms_available", 3134, 3, "Found media store entry with ID %llu, name \"%s\" and identifier \"%s\" at \"%s:%s\".", e->msid, e->name ? e->name : str_none, e->id ? e->id : str_none, e->path, e->location);
            return 0;
        } else {
            MME_LOG(2, "ms_available", 3139, 0, "Media store at \"%s\" has no driver-based ID, and has no location.", e->path);
            return -1;
        }
    }
    state = 1;
    mountpath = NULL;
    location = NULL;
    args[0].idx = 1;
    args[0].type = 3;
    args[0].len = strlen(e->drvid);
    args[0].data = e->drvid;
    if (sql_exec(db, 0xdc, "SELECT msid, active, available, mountpath, location  FROM mediastores WHERE driver_identifier=?1 LIMIT 1;", args, 1, &res2) == -1) {
        err = qdb_geterrmsg(*db);
        MME_LOG(171, "ms_available", 3162, 0, "Unable to find media store entry for driver-based ID \"%s\": (qdb error: %s)", e->drvid, err ? err : str_null);
        return -1;
    }
    if (qdb_rows(res2) == 0) {
        qdb_freeresult(res2);
        e->msid = ms_create(db, e);
        if (e->msid == 0)
            return -1;
        return 1;
    }
    msid = *(uint64_t *)qdb_cell(res2, 0, 0);
    if (*(uint64_t *)qdb_cell(res2, 0, 1) == 1)
        state = 3;
    else if (*(uint64_t *)qdb_cell(res2, 0, 2) == 1)
        state = 2;
    if (qdb_cell(res2, 0, 3) != NULL) {
        n = strlen(qdb_cell(res2, 0, 3)) + 1;
        mountpath = alloca(n);
        if (mountpath != NULL)
            memcpy(mountpath, qdb_cell(res2, 0, 3), n);
        else
            MME_LOG(1, "ms_available", 3198, 0, msg_no_mountpath_mem);
    }
    if (qdb_cell(res2, 0, 4) != NULL) {
        n = strlen(qdb_cell(res2, 0, 4)) + 1;
        location = alloca(n);
        if (location != NULL)
            memcpy(location, qdb_cell(res2, 0, 4), n);
        else
            MME_LOG(1, "ms_available", 3208, 0, msg_no_location_mem);
    }
    qdb_freeresult(res2);
    if (state != 1 && ((mountpath != NULL && strcmp(mountpath, e->path) != 0) || (location != NULL && e->location != NULL && strcmp(location, e->location) != 0))) {
        if (verbose > 4)
            MME_LOG(5, "ms_available", 3230, 5, msg_mountpath_differs, msid, mountpath, e->path);
        if (ms_instance_id_adjust(e) == -1)
            return -1;
        return ms_available(db, e);
    }
    e->msid = msid;
    return 0;
}
