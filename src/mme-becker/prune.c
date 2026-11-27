#include "mmeint.h"

struct mme_db {
    void *hdl;
};

extern unsigned prune_max_dbbytes;
extern unsigned option_sync_buffer;

int qdb_getdbsize(void *hdl, const char *db, int *pagesize, int *pages, int *freepages);
int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
uint64_t qdb_rowchanges(void *hdl, void *res);
int ms_delete(struct mme_db *db, uint64_t msid);
int mmpl_vacuum(struct mme_db *db);
int mmpl_lib_rmExtraFields(struct mme_db *db);
int prune_delete_chunk(struct mme_db *db, unsigned max);

static int prune_database_greater_than_limit(struct mme_db *db)
{
    int pagesize;
    int pages;
    int freepages;

    if (prune_max_dbbytes != 0) {
        if (qdb_getdbsize(db->hdl, NULL, &pagesize, &pages, &freepages) == -1) {
            MME_LOG(1, "prune_database_greater_than_limit", 41, 0, "Could not query database size");
            return -1;
        }
        if ((unsigned)(pagesize * pages) > prune_max_dbbytes)
            return 1;
    }
    return 0;
}

int prune(struct mme_db *db)
{
    void *res;
    int first;
    int rc;
    int rows;

    first = 1;
    for (;;) {
        if (prune_database_greater_than_limit(db) != 1)
            return 0;
        while (prune_delete_chunk(db, option_sync_buffer * 4) > 0) {
            if (prune_database_greater_than_limit(db) != 0)
                return 0;
            mmpl_vacuum(db);
            if (prune_database_greater_than_limit(db) != 0)
                return 0;
        }
        if (sql_exec(db, 323, "SELECT msid  FROM mediastores WHERE available = 0   AND msid NOT IN    (SELECT msid       FROM library_extra      WHERE library_extra.permanent!=0) ORDER BY lastseen LIMIT 1;", NULL, 0, &res) == -1) {
            MME_LOG(2, "prune", 115, 0, "Could not get unavailable mediastores to prune");
            return -1;
        }
        rows = qdb_rows(res);
        if (rows == 1) {
            if (verbose > 0)
                MME_LOG(5, "prune", 122, 1, "Deleting msid %llu to free database space", *(uint64_t *)qdb_cell(res, 0, 0));
            first = 0;
            ms_delete(db, *(uint64_t *)qdb_cell(res, 0, 0));
            prune_delete_chunk(db, option_sync_buffer);
            qdb_freeresult(res);
        } else {
            qdb_freeresult(res);
            if (!first) {
                mme_log(2, "prune", 145, 0, "Nothing unavailable to prune.  Cannot free database space");
                return -1;
            }
            first = 0;
        }
        if ((rc = prune_database_greater_than_limit(db)) != 1)
            return rc;
        mmpl_vacuum(db);
        if ((rc = prune_database_greater_than_limit(db)) != 1)
            return rc;
        mmpl_lib_rmExtraFields(db);
        if ((rc = prune_database_greater_than_limit(db)) != 1)
            return rc;
        mmpl_vacuum(db);
    }
}

int prune_delete_chunk(struct mme_db *db, unsigned max)
{
    struct sql_arg arg;
    uint64_t chunk;
    uint64_t n;
    unsigned total;

    chunk = 200;
    total = 0;
    arg.idx = 1;
    arg.type = 1;
    arg.len = 8;
    arg.data = &chunk;
    do {
        if (sql_exec(db, 324, "DELETE  FROM library WHERE fid IN   (SELECT fid      FROM library     WHERE library.msid IN           (SELECT msid              FROM mediastores             WHERE identifier ISNULL               AND driver_identifier ISNULL)     LIMIT ?1);", &arg, 1, NULL) == -1)
            return -1;
        n = qdb_rowchanges(db->hdl, NULL);
        total += n;
        if (verbose > 4)
            MME_LOG(5, "prune_delete_chunk", 226, 5, "Deleted %llu library entries", n);
        if (total >= max)
            return total;
    } while (n == chunk);
    do {
        if (sql_exec(db, 325, "DELETE  FROM folders WHERE folderid IN (SELECT folderid    FROM folders   WHERE msid IN         (SELECT msid            FROM mediastores           WHERE identifier ISNULL             AND driver_identifier ISNULL)     AND folderid NOT IN   (SELECT folderid      FROM library)   LIMIT ?1);", &arg, 1, NULL) == -1)
            return -1;
        n = qdb_rowchanges(db->hdl, NULL);
        total += n;
        if (verbose > 4)
            MME_LOG(5, "prune_delete_chunk", 255, 5, "Deleted %llu folder entries", n);
        if (total >= max)
            return total;
    } while (n == chunk);
    do {
        if (sql_exec(db, 326, "DELETE  FROM playlistdata WHERE oid IN       (SELECT oid          FROM playlistdata         WHERE plid IN               (SELECT plid                  FROM playlists                 WHERE msid IN                       (SELECT msid                          FROM mediastores                          WHERE identifier ISNULL                            AND driver_identifier ISNULL))         LIMIT ?1);", &arg, 1, NULL) == -1)
            return -1;
        n = qdb_rowchanges(db->hdl, NULL);
        total += n;
        if (verbose > 4)
            MME_LOG(5, "prune_delete_chunk", 283, 5, "Deleted %llu playlistdata entries", n);
        if (total >= max)
            return total;
    } while (n == chunk);
    do {
        if (sql_exec(db, 327, "DELETE  FROM playlists WHERE plid IN (SELECT plid    FROM playlists   WHERE msid IN         (SELECT msid            FROM mediastores           WHERE identifier ISNULL             AND driver_identifier ISNULL)   LIMIT ?1);", &arg, 1, NULL) == -1)
            return -1;
        n = qdb_rowchanges(db->hdl, NULL);
        total += n;
        if (verbose > 4)
            MME_LOG(5, "prune_delete_chunk", 308, 5, "Deleted %llu playlist entries", n);
        if (total >= max)
            return total;
    } while (n == chunk);
    if (sql_exec(db, 328, "DELETE  FROM mediastores WHERE identifier ISNULL   AND driver_identifier ISNULL;", NULL, 0, NULL) == -1)
        return -1;
    n = qdb_rowchanges(db->hdl, NULL);
    total += n;
    if (verbose > 4)
        MME_LOG(5, "prune_delete_chunk", 325, 5, "Deleted %llu msid entries", n);
    return total;
}
