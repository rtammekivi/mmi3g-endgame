#include "sync.h"
#include <time.h>

#define SQL_ARG(p, i, t, l, d) { struct sql_arg *_a = (p); _a->idx = (i); _a->type = (t); _a->len = (l); _a->data = (d); }

int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
const char *mmpl_ms_sync_mask_flag_str(unsigned short flag);
unsigned short sync_flag_from_pass(unsigned pass);

extern short option_sync_stats;

struct mss_ops;

struct sync_pass_ctx {
    uint64_t msid;
    uint64_t storagetype;
    const char *mountpath;
    void *db;
    struct sync_thread *thread;
    struct mss_ops *mss;
};

struct mss_ops {
    char pad[36];
    int (*sync)(struct sync_pass_ctx *c, unsigned pass);
};

int mmpl_ms_set_unsynced(void *db, uint64_t msid, unsigned flags, uint64_t folderid, char recurse)
{
    struct sql_arg args[3];
    uint64_t mask;
    uint64_t limit;
    void *res;
    int rc;
    int done;
    int n;
    int i;
    uint64_t child;

    rc = 0;
    res = NULL;
    mask = flags & 7;
    if (folderid == 0) {
        SQL_ARG(&args[0], 1, 1, 8, &mask);
        SQL_ARG(&args[1], 2, 1, 8, &msid);
        rc = sql_exec(db, 2, "UPDATE folders   SET synced=(synced&(~?1)) WHERE folderid    IN (SELECT folderid          FROM folders         WHERE msid=?2           AND synced!=(synced&(~?1)));", args, 2, NULL);
        if (rc == -1)
            return rc;
        MME_VLOG(2, 5, "mmpl_ms_set_unsynced", 952, 3, "Set all folders as unsynced on media store %llu.", msid);
    } else {
        SQL_ARG(&args[0], 1, 1, 8, &mask);
        SQL_ARG(&args[1], 2, 1, 8, &folderid);
        rc = sql_exec(db, 3, "UPDATE folders   SET synced=(synced&(~?1)) WHERE folderid=?2;", args, 2, NULL);
        if (rc == -1)
            return rc;
        MME_VLOG(2, 5, "mmpl_ms_set_unsynced", 969, 3, "Set folder %llu as unsync'd.", folderid);
        if (recurse) {
            done = 0;
            do {
                limit = 512;
                SQL_ARG(&args[0], 1, 1, 8, &folderid);
                SQL_ARG(&args[1], 2, 1, 8, &mask);
                SQL_ARG(&args[2], 3, 1, 8, &limit);
                rc = sql_exec(db, 4, "SELECT folderid  FROM folders WHERE parentid=?1   AND synced!=(synced&(~?2)) LIMIT ?3;", args, 3, &res);
                if (rc == -1)
                    return rc;
                n = qdb_rows(res);
                if (n != 512)
                    done = 1;
                for (i = 0; i < n; i++) {
                    child = *(uint64_t *)qdb_cell(res, i, 0);
                    rc = mmpl_ms_set_unsynced(db, msid, flags, child, recurse);
                    if (rc == -1) {
                        done = 1;
                        break;
                    }
                }
                qdb_freeresult(res);
                res = NULL;
            } while (!done);
        }
    }
    return rc;
}


int mmpl_pls_delete_in_folder(void *db, uint64_t msid, uint64_t folderid);

int mmpl_folder_delete(void *db, uint64_t msid, uint64_t folderid)
{
    struct sql_arg args[3];
    void *res;
    int rc;
    int done;
    int count;
    int i;
    uint64_t rows;
    uint64_t child;

    rc = 0;
    done = 0;
    count = 0;
    res = NULL;
    MME_VLOG(4, 5, "mmpl_folder_delete", 1041, 5, "Deleting folder %llu on media store %llu.", folderid, msid);
    while (!done) {
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &msid;
        args[1].idx = 2;
        args[1].type = 1;
        args[1].len = 8;
        args[1].data = &folderid;
        args[2].idx = 3;
        args[2].type = 1;
        args[2].value = 512;
        args[2].len = 8;
        args[2].data = &args[2].value;
        rc = sql_exec(db, 50, "SELECT folderid FROM folders WHERE msid=?1 AND parentid=?2 LIMIT ?3;", args, 3, &res);
        if (rc == -1) {
            MME_LOG(2, "mmpl_folder_delete", 1057, 0, "Unable to select child folders of parent %llu on msid %llu:", folderid, msid);
            rc = -1;
            break;
        }
        rows = qdb_rows(res);
        if (rows != 512)
            done = 1;
        for (i = 0; i < rows; i++) {
            child = *(uint64_t *)qdb_cell(res, i, 0);
            rc = mmpl_folder_delete(db, msid, child);
            if (rc == -1) {
                done = 1;
                break;
            }
            count += rc;
        }
        qdb_freeresult(res);
        res = NULL;
    }
    if (rc == -1)
        return -1;
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &msid;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &folderid;
    if (sql_exec(db, 51, "DELETE FROM library WHERE fid IN (SELECT fid FROM library  WHERE msid=?1 AND folderid=?2);", args, 2, NULL) == -1) {
        MME_LOG(2, "mmpl_folder_delete", 1096, 0, "Unable to delete files in folder %llu", folderid);
        return -1;
    }
    MME_VLOG(4, 5, "mmpl_folder_delete", 1099, 5, "Deleted files in folder %llu.", folderid);
    rc = mmpl_pls_delete_in_folder(db, msid, folderid);
    if (rc == -1)
        return rc;
    MME_VLOG(4, 5, "mmpl_folder_delete", 1106, 5, "Deleted %d playlists in folder %llu.", rc, folderid);
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &msid;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &folderid;
    rc = sql_exec(db, 52, "DELETE FROM folders WHERE msid=?1 AND folderid=?2;", args, 2, NULL);
    if (rc == -1) {
        MME_LOG(2, "mmpl_folder_delete", 1115, 0, "Unable to delete folder %llu", folderid);
    } else {
        count++;
        MME_VLOG(4, 5, "mmpl_folder_delete", 1120, 5, "Deleted %d folders in folder %llu.", count, folderid);
    }
    return rc >= 0 ? count : rc;
}

int mmpl_ms_sync_pass(struct sync_pass_ctx *c, unsigned pass, unsigned short *syncflags, unsigned short *fullsyncflags, char full)
{
    struct sql_arg args[4];
    struct timespec start;
    void *res;
    struct timespec end;
    int timed;
    int rc;
    unsigned short flag;
    uint64_t elapsed;

    timed = 0;
    rc = 4;
    flag = sync_flag_from_pass(pass);
    res = NULL;
    if (option_sync_stats) {
        if (clock_gettime(CLOCK_REALTIME, &start) == -1)
            MME_LOG(2, "mmpl_ms_sync_pass", 1143, 0, "Could not get the time: %s (%d).", strerror(errno), errno);
        else
            timed = 1;
    }
    if (c->mss->sync) {
        rc = c->mss->sync(c, pass);
        if (pass < 2)
            sync_merge(1);
    }
    if (rc != 0) {
        MME_LOG(2, "mmpl_ms_sync_pass", 1160, 0, "sync failed while parsing data for %s", mmpl_ms_sync_mask_flag_str(flag));
        return rc;
    }
    if (full && c->thread->pad1f69 == 0 && pass == 0 && (c->thread->flags & 0x1000)) {
        MME_VLOG(2, 5, "mmpl_ms_sync_pass", 1170, 3, "Clearing invalid copied_fid columns.");
        if (sql_exec(c->db, 53, "UPDATE library_extra   SET copied_fid=0 WHERE fid    IN (SELECT fid          FROM library_extra         WHERE copied_fid!=0           AND copied_fid        NOT IN (SELECT fid                  FROM library_extra));", NULL, 0, NULL) == -1)
            MME_LOG(2, "mmpl_ms_sync_pass", 1188, 0, "Unable to clear copied_fid fields");
        else
            MME_VLOG(2, 5, "mmpl_ms_sync_pass", 1190, 3, "Done clearing invalid copied_fid columns.");
    }
    args[0].idx = 1;
    args[0].type = 1;
    args[0].value = flag;
    args[0].len = 8;
    args[0].data = &args[0].value;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &c->msid;
    if (sql_exec(c->db, 6, "SELECT synced  FROM folders WHERE (synced & ?1) != ?1   AND msid=?2 LIMIT 1;", args, 2, &res) == -1)
        return 6;
    if (qdb_rows(res) == 0)
        *fullsyncflags |= flag;
    qdb_freeresult(res);
    res = NULL;
    *syncflags |= flag;
    args[0].idx = 1;
    args[0].type = 1;
    args[0].value = *syncflags;
    args[0].len = 8;
    args[0].data = &args[0].value;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].value = *fullsyncflags;
    args[1].len = 8;
    args[1].data = &args[1].value;
    args[2].idx = 3;
    args[2].type = 1;
    args[2].len = 8;
    args[2].data = c->thread->pad10;
    args[3].idx = 4;
    args[3].type = 1;
    args[3].len = 8;
    args[3].data = &c->msid;
    if (sql_exec(c->db, 5, "UPDATE mediastores   SET syncflags=?1,   fullsyncflags=?2,       last_sync=?3 WHERE msid=?4;", args, 4, NULL) == -1)
        return 6;
    if (timed) {
        if (clock_gettime(CLOCK_REALTIME, &end) == -1) {
            MME_LOG(2, "mmpl_ms_sync_pass", 1240, 0, "Could not get the time: %s (%d).", strerror(errno), errno);
        } else {
            elapsed = timespec2nsec(&end) - timespec2nsec(&start);
            MME_VLOG(-1, 5, "mmpl_ms_sync_pass", 1248, 0, "Completed %s sync of msid %llu in %llu.%03llu seconds.", mmpl_ms_sync_mask_flag_str(flag), c->msid, elapsed / 1000000000, elapsed % 1000000000 / 1000000);
        }
    }
    return 0;
}
