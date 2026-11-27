#include "mmeint.h"
#include <sys/syspage.h>

int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
uint64_t qdb_rowchanges(void *hdl, void *res);
uint64_t qdb_last_insert_rowid(void *hdl, void *res);
int sql_lock(void *db, int mode);
int sql_commit(void *db);
int sql_rollback(void *db);

extern uint64_t mmpl_time_offset;

struct mmpl_pls {
    uint64_t plid;
    const char *name;
    int pad;
    uint64_t msid;
};

int mmpl_ms_getstoragetype(void *db, uint64_t msid)
{
    struct sql_arg args[1];
    void *res;
    int type;

    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &msid;
    if (sql_exec(db, 62, "SELECT storage_type  FROM mediastores WHERE msid=?1 LIMIT 1;", args, 1, &res) == -1) {
        MME_LOG(2, "mmpl_ms_getstoragetype", 1920, 0, "Error getting storage type for media store %llu", msid);
    } else {
        if (qdb_rows(res) == 1) {
            type = *(int *)qdb_cell(res, 0, 0);
            qdb_freeresult(res);
            return type;
        }
        qdb_freeresult(res);
    }
    return 0;
}

uint64_t mmpl_ms_getslotid(void *db, uint64_t msid)
{
    struct sql_arg args[1];
    void *res;
    uint64_t slotid;

    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &msid;
    if (sql_exec(db, 63, "SELECT slotid FROM mediastores WHERE msid=?1;", args, 1, &res) != -1) {
        if (qdb_rows(res) == 1) {
            slotid = *(uint64_t *)qdb_cell(res, 0, 0);
            qdb_freeresult(res);
            return slotid;
        }
        qdb_freeresult(res);
    }
    return 0;
}

int mmpl_ms_getslottype(void *db, uint64_t slotid)
{
    struct sql_arg args[1];
    void *res;
    int type;

    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &slotid;
    if (sql_exec(db, 64, "SELECT slottype FROM slots WHERE slotid=?1;", args, 1, &res) != -1) {
        if (qdb_rows(res) == 1) {
            type = *(int *)qdb_cell(res, 0, 0);
            qdb_freeresult(res);
            return type;
        }
        qdb_freeresult(res);
    }
    return 0;
}

int mmpl_ms_getslottypebypath(void *db, const char *path)
{
    struct sql_arg args[1];
    void *res;
    int type;

    args[0].idx = 1;
    args[0].type = 3;
    args[0].len = strlen(path);
    args[0].data = (void *)path;
    if (sql_exec(db, 45, "SELECT slottype FROM slots WHERE path=?1;", args, 1, &res) >= 0) {
        if (qdb_rows(res) == 1) {
            type = *(int *)qdb_cell(res, 0, 0);
            qdb_freeresult(res);
            return type;
        }
        qdb_freeresult(res);
    }
    return 0;
}

int mmpl_ms_folder_path_get(void *db, uint64_t msid, char *path, uint64_t folderid)
{
    struct sql_arg args[2];
    void *res;

    res = NULL;
    if (db == NULL) {
        errno = EINVAL;
        return -1;
    }
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &folderid;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &msid;
    if (sql_exec(db, 65, "SELECT basepath FROM folders WHERE folderid=?1 AND msid=?2 LIMIT 1;", args, 2, &res) == -1)
        return -1;
    if (qdb_rows(res) <= 0) {
        errno = ENODATA;
        qdb_freeresult(res);
        return -1;
    }
    if (path != NULL) {
        strncpy(path, qdb_cell(res, 0, 0), 255);
        path[255] = '\0';
    }
    qdb_freeresult(res);
    return 0;
}

uint64_t mmpl_ms_root_folder_id_get(void *db, uint64_t msid)
{
    struct sql_arg args[1];
    void *res;
    uint64_t id;

    res = NULL;
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &msid;
    if (sql_exec(db, 66, "SELECT folderid FROM folders WHERE msid=?1 AND parentid=0 LIMIT 1", args, 1, &res) == -1)
        return 0;
    if (qdb_rows(res) != 1) {
        MME_VLOG(-1, 3, "mmpl_ms_root_folder_id_get", 2058, 0, "Root folder for msid %llu not found.", msid);
        qdb_freeresult(res);
        return 0;
    }
    id = *(uint64_t *)qdb_cell(res, 0, 0);
    qdb_freeresult(res);
    return id;
}

uint64_t mmpl_ms_parent_id_get(void *db, uint64_t msid, uint64_t folderid)
{
    struct sql_arg args[2];
    void *res;
    uint64_t id;

    res = NULL;
    if (db == NULL) {
        errno = EINVAL;
        return -1;
    }
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &folderid;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &msid;
    if (sql_exec(db, 67, "SELECT parentid FROM folders WHERE folderid=?1 AND msid=?2 LIMIT 1;", args, 2, &res) != -1) {
        if (qdb_rows(res) == 1) {
            id = *(uint64_t *)qdb_cell(res, 0, 0);
            qdb_freeresult(res);
            return id;
        }
        qdb_freeresult(res);
        errno = ENOENT;
    }
    return 0;
}

uint64_t mmpl_pls_create(void **db, struct mmpl_pls *pls)
{
    struct sql_arg args[2];
    uint64_t id;

    if (strlen(pls->name) == 0) {
        errno = EINVAL;
        return 0;
    }
    args[0].idx = 1;
    args[0].type = 3;
    args[0].len = strlen(pls->name);
    args[0].data = (void *)pls->name;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &pls->msid;
    if (sql_exec(db, 68, "INSERT INTO playlist(name, msid) VALUES(?1, ?2);", args, 2, NULL) != -1) {
        id = qdb_last_insert_rowid(*db, 0);
        if (id != (uint64_t)-1)
            return id;
    }
    return 0;
}

int mmpl_pls_delete(void *db, uint64_t plid)
{
    struct sql_arg args[1];

    if (plid != 0) {
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &plid;
        if (sql_exec(db, 69, "DELETE FROM playlists where plid=?1;", args, 1, NULL) != -1)
            return 1;
    } else {
        errno = EINVAL;
    }
    return -1;
}

int mmpl_pls_delete_in_folder(void **db, uint64_t msid, uint64_t folderid)
{
    struct sql_arg args[2];
    int rc;
    int ret;

    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &msid;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &folderid;
    rc = sql_lock(db, 4);
    if (rc != -1)
        rc = sql_exec(db, 70, "DELETE  FROM playlistdata WHERE plid IN       (SELECT plid          FROM playlists         WHERE msid=?1           AND folderid=?2);", args, 2, NULL);
    if (rc != -1)
        rc = sql_exec(db, 71, "DELETE FROM playlists WHERE msid=?1 AND folderid=?2;", args, 2, NULL);
    if (rc == -1) {
        sql_rollback(db);
        ret = rc;
    } else {
        sql_commit(db);
        ret = qdb_rowchanges(*db, 0);
    }
    return ret;
}

int mmpl_vacuum(void *db)
{
    return 0;
}

uint64_t mmpl_get_time_now(void)
{
    return SYSPAGE_ENTRY(qtime)->nsec + mmpl_time_offset;
}

int mmpl_lib_rmExtraFields(void *db)
{
    if (sql_exec(db, 72, "DELETE FROM library_artists WHERE artist_id NOT IN (SELECT DISTINCT artist_id FROM library) AND artist_id <> 1;", NULL, 0, NULL) == -1)
        return -1;
    if (sql_exec(db, 73, "DELETE FROM library_albums WHERE album_id NOT IN (SELECT DISTINCT album_id FROM library) AND album_id <> 1;", NULL, 0, NULL) == -1)
        return -1;
    if (sql_exec(db, 74, "DELETE FROM library_genres WHERE genre_id NOT IN (SELECT DISTINCT genre_id FROM library) AND genre_id <> 1;", NULL, 0, NULL) == -1)
        return -1;
    if (sql_exec(db, 75, "DELETE FROM library_categories WHERE category_id NOT IN (SELECT DISTINCT category_id FROM library) AND category_id <> 1;", NULL, 0, NULL) == -1)
        return -1;
    if (sql_exec(db, 76, "DELETE FROM library_languages WHERE language_id NOT IN (SELECT DISTINCT language_id FROM library) AND language_id <> 1;", NULL, 0, NULL) == -1)
        return -1;
    if (sql_exec(db, 77, "DELETE FROM library_composers WHERE composer_id NOT IN (SELECT DISTINCT composer_id FROM library) AND composer_id <> 1;", NULL, 0, NULL) == -1)
        return -1;
    if (sql_exec(db, 78, "DELETE FROM library_conductors WHERE conductor_id NOT IN (SELECT DISTINCT conductor_id FROM library) AND conductor_id <> 1;", NULL, 0, NULL) == -1)
        return -1;
    if (sql_exec(db, 79, "DELETE FROM library_soloists WHERE soloist_id NOT IN (SELECT DISTINCT soloist_id FROM library) AND soloist_id <> 1;", NULL, 0, NULL) == -1)
        return -1;
    if (sql_exec(db, 80, "DELETE FROM library_ensembles WHERE ensemble_id NOT IN (SELECT DISTINCT ensemble_id FROM library) AND ensemble_id <> 1;", NULL, 0, NULL) == -1)
        return -1;
    if (sql_exec(db, 81, "DELETE FROM library_opus WHERE opus_id NOT IN (SELECT DISTINCT opus_id FROM library) AND opus_id <> 1;", NULL, 0, NULL) == -1)
        return -1;
    MME_VLOG(4, 5, "mmpl_lib_rmExtraFields", 2313, 5, "Removed extra fields");
    return 0;
}

int mmpl_lib_isplayable(void *db, uint64_t fid)
{
    struct sql_arg args[1];
    void *res;
    int rc;
    int playable;

    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &fid;
    rc = sql_exec(db, 82, "SELECT playable FROM library_extra WHERE fid = ?1;", args, 1, &res);
    if (rc != -1) {
        if (qdb_rows(res) != 0) {
            playable = qdb_cell(res, 0, 0) != NULL;
            qdb_freeresult(res);
            return playable;
        } else {
            MME_LOG(2, "mmpl_lib_isplayable", 2333, 0, "invalid fid %lld", fid);
            qdb_freeresult(res);
            return -1;
        }
    }
    return rc;
}

int mmpl_lib_setplayable(void *db, uint64_t fid, int playable)
{
    struct sql_arg args[2];

    args[0].idx = 1;
    args[0].type = 1;
    args[0].value = playable;
    args[0].len = 8;
    args[0].data = &args[0].value;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &fid;
    return sql_exec(db, 83, "UPDATE library_extra SET playable = ?1 WHERE fid = ?2;", args, 2, NULL);
}

int mmpl_lib_setprotected(void *db, uint64_t fid, int prot)
{
    struct sql_arg args[2];

    args[0].idx = 1;
    args[0].type = 1;
    args[0].value = prot;
    args[0].len = 8;
    args[0].data = &args[0].value;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &fid;
    return sql_exec(db, 84, "UPDATE library SET protected = ?1 WHERE fid = ?2;", args, 2, NULL);
}
