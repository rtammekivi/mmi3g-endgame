#include "mediacopier.h"

int mediacopier_enable(void)
{
    if (verbose > 0)
        MME_LOG(5, "mediacopier_enable", 594, 1, "called");
    mediacopier_continue();
    return 0;
}

int mediacopier_disable(void)
{
    if (verbose > 0)
        MME_LOG(5, "mediacopier_disable", 602, 1, "called");
    mediacopier_cancel(0);
    return 0;
}

int mediacopier_add(void **db, uint64_t dstmsid, const char *dstfolder, const char *dstfile, const char *statement, uint64_t encodeformatid)
{
    const char *folder = dstfolder;
    const char *file = dstfile;
    char *err;

    if (db == 0 || dstfolder == 0 || statement == 0)
        return -1;
    if (dstmsid == 0) {
        if (verbose > 0)
            MME_LOG(5, "mediacopier_add", 622, 1, "using default dstmsid = %llu", mediacopier_dstmsid);
        dstmsid = mediacopier_dstmsid;
    }
    if (*dstfolder == 0) {
        if (verbose > 0)
            MME_LOG(5, "mediacopier_add", 627, 1, "using default dstfolder = %s", mediacopier_dstfolder);
        folder = mediacopier_dstfolder;
    }
    if (encodeformatid == 0) {
        if (verbose > 0)
            MME_LOG(5, "mediacopier_add", 633, 1, "using default encodeformatid = %llu", mediacopier_encodeformatid);
        encodeformatid = mediacopier_encodeformatid;
    }
    if (*dstfile == 0 && encodeformatid != 1) {
        if (verbose > 0)
            MME_LOG(5, "mediacopier_add", 639, 1, "using default dstfilename = %s", mediacopier_dstfilename);
        file = mediacopier_dstfilename;
    }
    if (*statement == 0) {
        if (verbose > 0)
            MME_LOG(5, "mediacopier_add", 644, 1, "empty statement");
        return -1;
    }
    if (verbose > 0)
        MME_LOG(5, "mediacopier_add", 647, 1, "statement = %s", statement);
    if (!mmpl_ms_isactive(db, dstmsid)) {
        MME_LOG(2, "mediacopier_add", 651, 0, "Invalid destination msid (%llu)", dstmsid);
        errno = EINVAL;
        return -1;
    }
    if (sql_lock(db, 4) == -1)
        return -1;
    if (qdb_statement(*db, "INSERT INTO copyqueue(srcfid,srcmsid,destmsid,destfolderid,destfolder,destfilename,encodeformatid) SELECT lib.fid, lib.msid, %llu, %llu, '%q', '%q', %llu FROM (%s) AS lib2 INNER JOIN library lib ON lib.fid = lib2.fid", dstmsid, (uint64_t)0, folder, file, encodeformatid, statement) == -1) {
        err = qdb_geterrmsg(*db);
        MME_LOG(171, "mediacopier_add", 669, 0, "Failed, Adding to copyqueue: (qdb error: %s)", err ? err : "null");
        sql_rollback(db);
        return -1;
    }
    sql_commit(db);
    return 0;
}

int mediacopier_remove(void **db, const char *cqids)
{
    char *err;

    if (sql_lock(db, 4) == -1)
        return -1;
    if (qdb_statement(*db, "DELETE FROM copyqueue WHERE cqid IN (%s);", cqids) == -1) {
        err = qdb_geterrmsg(*db);
        MME_LOG(171, "mediacopier_remove", 688, 0, "Failed, Removing '%s' from copyqueue. %s\n (qdb error: %s)", cqids, strerror(errno), err ? err : "null");
        sql_rollback(db);
        return -1;
    }
    sql_commit(db);
    return 0;
}

uint64_t mediacopier_check_fid(void *db, uint64_t fid)
{
    uint64_t msid = 0;
    struct sql_arg arg;
    void *res;

    arg.idx = 1;
    arg.type = 1;
    arg.len = 8;
    arg.data = &fid;
    if (sql_exec(db, 190, "SELECT srcmsid FROM copyqueue WHERE srcfid=?1 LIMIT 1;", &arg, 1, &res) == -1)
        return 0;
    if (qdb_rows(res) > 0)
        msid = *(uint64_t *)qdb_cell(res, 0, 0);
    qdb_freeresult(res);
    return msid;
}

uint64_t mediacopier_get_copyfid(void *db, uint64_t fid)
{
    uint64_t copyfid;
    struct sql_arg arg;
    void *res;

    arg.idx = 1;
    arg.type = 1;
    arg.len = 8;
    arg.data = &fid;
    if (sql_exec(db, 189, "SELECT fid  FROM library WHERE fid=(SELECT copied_fid              FROM library_extra             WHERE fid = ?1             LIMIT 1) LIMIT 1;", &arg, 1, &res) != -1) {
        if (qdb_rows(res)) {
            copyfid = *(uint64_t *)qdb_cell(res, 0, 0);
            qdb_freeresult(res);
            return copyfid;
        }
        qdb_freeresult(res);
    }
    return 0;
}

int mediacopier_check_copyfid(void **db, uint64_t fid)
{
    int found = 0;
    struct sql_arg arg;
    void *res;

    if (fid == mediacopier_DestFid)
        return 1;
    arg.idx = 1;
    arg.type = 1;
    arg.len = 8;
    arg.data = &fid;
    if (qdb_statement(*db, "SELECT fid FROM library_extra WHERE copied_fid=?1 LIMIT 1;", &arg, 1, &res) == -1)
        return -1;
    if (qdb_rows(res) > 0)
        found = 1;
    qdb_freeresult(res);
    return found;
}

uint64_t mediacopier_set_priority(void *db, uint64_t fid)
{
    if (mediacopier_check_fid(db, fid) == 0) {
        if (verbose > 0)
            MME_LOG(5, "mediacopier_set_priority", 813, 1, "Priority fid %llu not in the copy queue", fid);
        return 0;
    }
    if (fid == mediacopier_CopyFid) {
        if (verbose > 0)
            MME_LOG(5, "mediacopier_set_priority", 819, 1, "Priority fid %llu is already ripping", fid);
        return mediacopier_DestFid;
    }
    if (mediacopier_Enabled) {
        if (verbose > 0)
            MME_LOG(5, "mediacopier_set_priority", 826, 1, "Priority ripping fid %llu must override current ripping fid %llu", fid, mediacopier_CopyFid);
        mediacopier_cancel(1);
        if (verbose > 0)
            MME_LOG(5, "mediacopier_set_priority", 832, 1, "Waiting for current copy to cancel...");
        mediacopier_cancel_block();
        if (verbose > 0)
            MME_LOG(5, "mediacopier_set_priority", 837, 1, "Cancel complete.");
    }
    mediacopier_PriorityFid = fid;
    mediacopier_copy_progress_set(0);
    mediacopier_continue();
    if (verbose > 0)
        MME_LOG(5, "mediacopier_set_priority", 850, 1, "Waiting for ripping of srcfid %llu to start...", fid);
    if (mediacopier_copy_progress_block() == -1) {
        if (verbose > 0)
            MME_LOG(5, "mediacopier_set_priority", 854, 1, "Error starting copy on fid %llu", fid);
        return 0;
    }
    if (verbose > 0)
        MME_LOG(5, "mediacopier_set_priority", 859, 1, "Started ripping srcfid %llu -> dstfid %llu", fid, mediacopier_DestFid);
    return mediacopier_DestFid;
}
