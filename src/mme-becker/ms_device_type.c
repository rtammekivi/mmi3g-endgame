#include "mmeint.h"

struct mss_plugin {
    char pad[32];
    int (*sync_flags)(void *db, uint64_t msid, uint64_t *flags);
};

struct ms_cache {
    struct ms_cache *next;
    int pad4;
    uint64_t msid;
    char pad16[24];
    struct mss_plugin *plugin;
    char pad44[12];
    unsigned storage_type;
};

int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
int storage_type_purgeable(unsigned short type);

extern char prune_on_ejection_enabled;

int ms_has_permanent_entries(void *db, uint64_t msid) __asm__("FUN_081953c0");
int ms_delete_on_ejection(void *db, struct ms_cache *e) __asm__("FUN_08195460");

int ms_device_type_get(void *db, uint64_t msid, short *type)
{
    struct sql_arg args[1];
    void *res;
    int rc;

    *type = 0;
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &msid;
    rc = sql_exec(db, 0xda, "SELECT slottype  FROM slots WHERE msid=?1 LIMIT 1;", args, 1, &res);
    if (rc != -1) {
        if (qdb_rows(res) == 1) {
            *type = *(short *)qdb_cell(res, 0, 0);
        } else {
            if (verbose > 0)
                MME_LOG(3, "ms_device_type_get", 1142, 1, "Unable to get slot type for media store with ID %llu: no slots table entry found.", msid);
            rc = -1;
        }
        qdb_freeresult(res);
    }
    return rc;
}

int ms_has_permanent_entries(void *db, uint64_t msid)
{
    struct sql_arg args[1];
    void *res;
    int found;

    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &msid;
    if (sql_exec(db, 0xee, "SELECT 1  FROM library_extra WHERE permanent=1   AND fid IN       (SELECT fid          FROM library         WHERE msid=?1) LIMIT 1;", args, 1, &res) == -1)
        return 0;
    found = qdb_rows(res) != 0;
    qdb_freeresult(res);
    return found == 1;
}

int ms_delete_on_ejection(void *db, struct ms_cache *e)
{
    uint64_t flags;

    if (e->plugin != NULL && e->plugin->sync_flags != NULL) {
        flags = 0;
        if (e->plugin->sync_flags(db, e->msid, &flags) != -1 && (flags & 0x1000)) {
            if (verbose > 1)
                MME_LOG(5, "ms_delete_on_ejection", 1207, 2, "Capabilities of media store %llu indicate deletion on ejection.", e->msid);
            return 1;
        }
    }
    if (prune_on_ejection_enabled && storage_type_purgeable(e->storage_type) && ms_has_permanent_entries(db, e->msid) == 0)
        return 1;
    return 0;
}
