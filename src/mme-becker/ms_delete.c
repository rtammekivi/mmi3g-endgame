#include "mmeint.h"

struct ms_statechange {
    uint64_t msid;
    int old_state;
    int new_state;
    unsigned short device_type;
    unsigned short storage_type;
    char rsvd[68];
};

int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
uint64_t qdb_rowchanges(void *hdl, void *res);
int db_cleanup_work(void);
int storage_type_purgeable(unsigned short type);
int ntfy_add_event(uint64_t id, int cls, int type, void *data, int len);
int ms_purgeable(void *db, uint64_t msid, unsigned short storage_type) __asm__("FUN_08199980");

extern const char msg_statechange_event_failed[] __asm__("s_0820e574");

int ms_delete(void *db, uint64_t msid)
{
    struct sql_arg args[1];

    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &msid;
    sql_exec(db, 0xdd, "UPDATE mediastores   SET identifier = NULL,       driver_identifier = NULL WHERE msid=?1   AND available=0   AND msid NOT IN       (SELECT msid          FROM library,library_extra         WHERE library.fid = library_extra.fid           AND library.msid = ?1           AND library_extra.permanent = 1         LIMIT 1)", args, 1, NULL);
    if (qdb_rowchanges(*(void **)db, NULL) == 1) {
        if (db_cleanup_work() != -1)
            return 0;
    } else {
        MME_LOG(2, "ms_delete", 3930, 0, "Could not mark mediastore %llu for deletion", msid);
        errno = EBUSY;
    }
    return -1;
}

int ms_purgeable(void *db, uint64_t msid, unsigned short storage_type)
{
    return (char)storage_type_purgeable(storage_type);
}

int ms_api_delete(void *db, int flags)
{
    struct ms_statechange ev;
    struct sql_arg args[1];
    void *res;
    int rows;
    int deleted;
    int rc;
    int i;

    deleted = 0;
    if (flags & 1)
        rc = sql_exec(db, 0xde, "SELECT msid, storage_type  FROM mediastores WHERE available=0", NULL, deleted, &res);
    else
        rc = sql_exec(db, 0xdf, "SELECT msid, storage_type  FROM mediastores WHERE available=0   AND msid NOT IN   (SELECT msid      FROM library,library_extra     WHERE library.fid = library_extra.fid       AND library_extra.permanent = 1)", NULL, 0, &res);
    if (rc == -1)
        return -1;
    ev.old_state = 1;
    ev.new_state = 0;
    ev.device_type = 0;
    rows = qdb_rows(res);
    for (i = 0; i < rows; i++) {
        ev.msid = *(uint64_t *)qdb_cell(res, i, 0);
        ev.storage_type = *(unsigned short *)qdb_cell(res, i, 1);
        if (!ms_purgeable(db, ev.msid, ev.storage_type))
            continue;
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &ev.msid;
        sql_exec(db, 0xe0, "UPDATE mediastores   SET identifier=NULL,       driver_identifier=NULL WHERE msid=?1", args, 1, NULL);
        if (qdb_rowchanges(*(void **)db, NULL) != 1) {
            MME_LOG(2, "ms_api_delete", 4030, 0, "Could not mark mediastore %llu for deletion", ev.msid);
            continue;
        }
        deleted++;
        if (verbose > 1)
            MME_LOG(5, "ms_api_delete", 4036, 2, "Marking media store %llu for deletion by user request.", ev.msid);
        if (ntfy_add_event(0, 2, 40, &ev, sizeof ev) == -1 && verbose > 0)
            MME_LOG(3, "ms_api_delete", 4044, 1, msg_statechange_event_failed, ev.msid);
    }
    qdb_freeresult(res);
    if (deleted)
        db_cleanup_work();
    return 0;
}
