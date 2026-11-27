#include "mmeint.h"

struct ievent_ms {
    int type;
    int pad4;
    uint64_t msid;
    int old_state;
    int new_state;
};

struct ievent {
    const char *name;
    unsigned short version;
    unsigned short type;
    unsigned char priority;
    int (*raise)(void *hdl, struct ievent_ms *ev, int *result);
    void *reserved;
};

extern unsigned prune_max_mediastores;

int sql_exec_uint64(void *db, int flags, const char *sql, struct sql_arg *args, int nargs, uint64_t *out);
int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
int ms_delete(void *db, uint64_t msid);
int mmpl_lib_rmExtraFields(void *db);

static int prune_mediastores(void *hdl, struct ievent_ms *ev, int *result)
{
    struct sql_arg args[2];
    uint64_t count;
    void *res;
    uint64_t msid;
    int rc;
    int n;
    int i;

    *result = 0;
    if (prune_max_mediastores == 0 || ev->new_state != 3)
        return 1;
    rc = sql_exec_uint64(hdl, 0x154, "SELECT count(msid)  FROM mediastores;", NULL, 0, &count);
    if (rc == -1)
        return -1;
    if (rc == 0)
        return 1;
    n = count - prune_max_mediastores;
    if (n <= 0) {
        MME_VLOG(0, 5, "prune_mediastores", 62, 1, "No need to prune; have not exceeded maximum mediastores.");
        return 1;
    }
    MME_VLOG(0, 5, "prune_mediastores", 67, 1, "Deleting %d mediastores (have %llu; limited to %u).", n, count, prune_max_mediastores);
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &ev->msid;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].value = n;
    args[1].len = 8;
    args[1].data = &args[1].value;
    sql_exec(hdl, 0x153, "SELECT msid  FROM mediastores WHERE msid!=?1   AND available=0 ORDER BY lastseen LIMIT ?2;", args, 2, &res);
    if (res == NULL)
        return -1;
    if (qdb_rows(res) < n) {
        qdb_freeresult(res);
        *result = 1;
        MME_VLOG(0, 3, "prune_mediastores", 89, 1, "Too many mediastores available, can't make room for new msid %llu.", ev->msid);
        return 1;
    }
    for (i = 0; i < n; i++) {
        msid = *(uint64_t *)qdb_cell(res, i, 0);
        MME_VLOG(0, 5, "prune_mediastores", 97, 1, "Deleting mediastore %llu.", msid);
        if (ms_delete(hdl, msid) == -1) {
            qdb_freeresult(res);
            *result = 1;
            MME_VLOG(0, 3, "prune_mediastores", 105, 1, "Unable to delete media store with ID %llu, can't make room for new msid %llu.", msid, ev->msid);
            return 1;
        }
    }
    qdb_freeresult(res);
    mmpl_lib_rmExtraFields(hdl);
    return 1;
}

const struct ievent mme_ievents_ms_statechange_prune_mediastores = {"ms_statechange", 0x100, 3, 0x32, prune_mediastores, NULL};
