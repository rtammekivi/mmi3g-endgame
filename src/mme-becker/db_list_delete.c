#include "mmeint.h"

int qdb_statement(void *hdl, const char *fmt, ...);
char *qdb_geterrmsg(void *hdl);
int mmpl_folder_delete(void *db, uint64_t msid, uint64_t folderid);

struct mmpl_db {
    void *hdl;
};

typedef int (*id_list_fn)(struct mmpl_db *db, const char *list);

unsigned id_list_build(char *buf, unsigned size, uint64_t *ids, unsigned n) __asm__("FUN_08171280");
int id_list_apply(struct mmpl_db *db, uint64_t *ids, unsigned n, id_list_fn fn) __asm__("FUN_08171340");
int db_list_files_delete(struct mmpl_db *db, const char *list) __asm__("FUN_081713e0");
int db_files_delete(struct mmpl_db *db, uint64_t *ids, unsigned n) __asm__("FUN_081714a0");
int db_list_playlists_delete(struct mmpl_db *db, const char *list) __asm__("FUN_081714c0");
int db_list_playlists_invalidate(struct mmpl_db *db, const char *list) __asm__("FUN_08171580");
int db_playlists_delete(struct mmpl_db *db, uint64_t *ids, unsigned n) __asm__("FUN_08171640");
int db_folders_delete(void *db, uint64_t msid, uint64_t *ids, unsigned n) __asm__("FUN_08171700");

int id_list_apply(struct mmpl_db *db, uint64_t *ids, unsigned n, id_list_fn fn)
{
    char buf[2048];
    unsigned done;

    done = 0;
    if (n) {
        do {
            done += id_list_build(buf, sizeof(buf), ids + done, n - done);
            if (fn(db, buf) == -1)
                goto fail;
        } while (done < n);
    }
    return 0;
fail:
    return -1;
}

int db_list_files_delete(struct mmpl_db *db, const char *list)
{
    char *err;

    if (qdb_statement(db->hdl, "DELETE FROM library WHERE fid IN (%s);", list) == -1) {
        do {
            err = qdb_geterrmsg(db->hdl);
            mme_log(171, "db_list_files_delete", 194, 0, "Unable to delete files with IDs in \"%s\": (qdb error: %s)", list, err ? err : "null");
        } while (0);
        return -1;
    }
    if (verbose > 4)
        mme_log(5, "db_list_files_delete", 197, 5, "Deleted files in (%s).", list);
    return 0;
}

int db_files_delete(struct mmpl_db *db, uint64_t *ids, unsigned n)
{
    return id_list_apply(db, ids, n, db_list_files_delete);
}

int db_list_playlists_delete(struct mmpl_db *db, const char *list)
{
    char *err;

    if (qdb_statement(db->hdl, "DELETE FROM playlists WHERE plid IN(%s);", list) == -1) {
        do {
            err = qdb_geterrmsg(db->hdl);
            mme_log(171, "db_list_playlists_delete", 234, 0, "Unable to delete playlists in %s: (qdb error: %s)", list, err ? err : "null");
        } while (0);
        return -1;
    }
    if (verbose > 4)
        mme_log(5, "db_list_playlists_delete", 237, 5, "Deleted playlists in (%s).", list);
    return 0;
}

int db_list_playlists_invalidate(struct mmpl_db *db, const char *list)
{
    char *err;

    if (qdb_statement(db->hdl, "UPDATE playlists   SET accurate=0 WHERE plid IN(%s);", list) == -1) {
        do {
            err = qdb_geterrmsg(db->hdl);
            mme_log(171, "db_list_playlists_invalidate", 261, 0, "Unable to mark playlists in %s inaccurate: (qdb error: %s)", list, err ? err : "null");
        } while (0);
        return -1;
    }
    if (verbose > 4)
        mme_log(5, "db_list_playlists_invalidate", 264, 5, "Marked playlists in (%s) as inaccurate.", list);
    return 0;
}

int db_playlists_delete(struct mmpl_db *db, uint64_t *ids, unsigned n)
{
    struct sql_arg arg;
    uint64_t id;
    unsigned i;

    if (id_list_apply(db, ids, n, db_list_playlists_invalidate) == -1)
        return -1;
    arg.idx = 1;
    arg.type = 1;
    arg.len = 8;
    arg.data = &id;
    for (i = 0; i < n; i++) {
        id = ids[i];
        if (sql_exec(db, 281, "DELETE FROM playlistdata WHERE plid=?1;", &arg, 1, 0) == -1)
            return -1;
    }
    return id_list_apply(db, ids, n, db_list_playlists_delete);
}

int db_folders_delete(void *db, uint64_t msid, uint64_t *ids, unsigned n)
{
    unsigned i;

    for (i = 0; i < n; i++)
        if (mmpl_folder_delete(db, msid, ids[i]) == -1)
            return -1;
    return 0;
}
