#include "mmeint.h"

int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
char *qdb_geterrmsg(void *hdl);
uint64_t qdb_rowchanges(void *hdl, void *res);
uint64_t qdb_last_insert_rowid(void *hdl, void *res);
uint64_t mmpl_get_time_now(void);
int convert_to_utf8(const char *in, char *out, unsigned short inlen, int outlen, const char *charset);

extern char option_undocumented_playlistdata_no_duplicate_fids;

static char *normalize(char *p)
{
    char *s;

again:
    if (p == NULL)
        return NULL;
    if (strncmp(p, "../", 3) == 0)
        return p + 3;
    s = strchr(p, '/');
    if (s == NULL)
        return NULL;
    s = normalize(s + 1);
    if (s == NULL)
        return NULL;
    strcpy(p, s);
    goto again;
}

int plss_normalize_path(char *path)
{
    int rc;

    rc = -1;
    if (path != NULL && normalize(path) == NULL)
        rc = 1;
    return rc;
}

static uint64_t find_fid(void *db, char *path, uint64_t msid)
{
    struct sql_arg args[2];
    struct sql_arg *a;
    void *res;
    char *name;
    char *p;
    int i;
    uint64_t fid;

    res = NULL;
    name = strrchr(path, '/');
    if (name == NULL || *++name == '\0')
        return 0;
    a = &args[0];
    a->idx = 1;
    a->type = 1;
    a->len = 8;
    a->data = &msid;
    a = &args[1];
    a->idx = 2;
    a->type = 3;
    a->len = strlen(name);
    a->data = name;
    if (sql_exec(db, 249, "SELECT fid, basepath  FROM library, folders WHERE library.msid = ?1   AND library.folderid = folders.folderid   AND (LOWER(library.filename) = LOWER(?2)        OR       library.filename = ?2) LIMIT 100;", args, 2, &res) == -1)
        return 0;
    if (qdb_rows(res) == 0) {
        qdb_freeresult(res);
        return 0;
    }
    if (qdb_rows(res) == 1) {
        fid = *(uint64_t *)qdb_cell(res, 0, 0);
        qdb_freeresult(res);
        return fid;
    }
    *name = '\0';
    for (p = path; p != NULL; p = strchr(p + 1, '/')) {
        for (i = 0; i < qdb_rows(res); i++) {
            if (strcmp(p, qdb_cell(res, i, 1)) == 0) {
                fid = *(uint64_t *)qdb_cell(res, i, 0);
                qdb_freeresult(res);
                return fid;
            }
        }
    }
    qdb_freeresult(res);
    return 0;
}

static int plss_concat_and_normalize(char *out, int size, const char *line, const char *dir)
{
    if (*line == '/')
        strncpy(out, line, size - 1);
    else if (strlen(line) > 1 && line[1] == ':')
        strncpy(out, line + 2, size - 1);
    else if (strncmp(line, "./", 2) == 0)
        snprintf(out, size - 1, "%s/%s", dir, line + 2);
    else
        snprintf(out, size - 1, "%s/%s", dir, line);
    if (plss_normalize_path(out + (*out == '/')) == -1) {
        MME_LOG(2, "plss_concat_and_normalize", 162, 0, "Error normalizing path '%s'", out);
        return -1;
    }
    return 0;
}

int plss_match_filename(void *db, const char *line, const char *dir, uint64_t *fid, uint64_t msid)
{
    char utf8[1537];
    char path[1537];

    if (line == NULL || dir == NULL || fid == NULL)
        return -1;
    if (verbose > 3)
        MME_LOG(5, "plss_match_filename", 179, 4, "matching \"%s\"", line);
    *fid = 0;
    utf8[0] = '\0';
    path[0] = '\0';
    if (convert_to_utf8(line, utf8, strlen(line), sizeof utf8, "iso8859-1") == 0) {
        if (plss_concat_and_normalize(path, sizeof path, utf8, dir) != 0)
            return 0;
        if (verbose > 3)
            MME_LOG(5, "plss_match_filename", 203, 4, "Matching UTF8 path \"%s\"", path);
        *fid = find_fid(db, path, msid);
        if (*fid != 0)
            return 0;
    }
    if (plss_concat_and_normalize(path, sizeof path, line, dir) != 0)
        return 0;
    if (verbose > 3)
        MME_LOG(5, "plss_match_filename", 216, 4, "Matching ISO path \"%s\"", path);
    *fid = find_fid(db, path, msid);
    return 0;
}

int plss_get_playlist_info(void *db, uint64_t plid, char *file, int filesize, char *dir, int dirsize, uint64_t *msid)
{
    struct sql_arg args[1];
    void *res;
    int rc;
    int rows;

    rc = -1;
    if (db != NULL && file != NULL && filesize != 0 && dir != NULL && dirsize != 0 && msid != NULL) {
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &plid;
        rc = sql_exec(db, 248, "SELECT C.mountpath || B.basepath || A.filename,       A.msid,       B.basepath  FROM playlists A, folders B, mediastores C WHERE A.plid = ?1   AND A.folderid = B.folderid   AND A.msid = C.msid;", args, 1, &res);
        if (rc == 0) {
            rc = -1;
            rows = qdb_rows(res);
            if (rows == 1) {
                strncpy(file, qdb_cell(res, 0, 0), filesize);
                *msid = *(uint64_t *)qdb_cell(res, 0, 1);
                strncpy(dir, qdb_cell(res, 0, 2), dirsize);
                dir[strlen(dir) - 1] = '\0';
                rc = 0;
            }
            qdb_freeresult(res);
        }
    }
    return rc;
}

int plss_get_playlist_filename(void *db, uint64_t plid, char *buf, int size)
{
    struct sql_arg args[1];
    void *res;
    int rc;

    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &plid;
    rc = sql_exec(db, 247, "SELECT filename  FROM playlists WHERE plid=?1   AND ownership=1 LIMIT 1;", args, 1, &res);
    if (rc == -1)
        return rc;
    rc = -1;
    if (qdb_rows(res) == 1) {
        strncpy(buf, qdb_cell(res, 0, 0), size);
        rc = 0;
    }
    qdb_freeresult(res);
    return rc;
}

int plss_insert_playlistdata(void *db, uint64_t plid, uint64_t msid, uint64_t fid)
{
    struct sql_arg args[3];
    struct sql_arg *a0;
    struct sql_arg *a1;
    struct sql_arg *a2;

    a0 = &args[0];
    a0->idx = 1;
    a0->type = 1;
    a0->len = 8;
    a0->data = &plid;
    a1 = &args[1];
    a1->idx = 2;
    a1->type = 1;
    a1->len = 8;
    a1->data = &fid;
    a2 = &args[2];
    a2->idx = 3;
    a2->type = 1;
    a2->len = 8;
    a2->data = &msid;
    if (option_undocumented_playlistdata_no_duplicate_fids)
        return sql_exec(db, 245, "INSERT INTO playlistdata(fid, plid, msid) SELECT fid, ?1 AS plid, ?3 AS msid   FROM (SELECT ?2 AS fid)  WHERE fid NOT IN        (SELECT fid FROM playlistdata WHERE plid=?1 AND fid=?2);", args, 3, NULL);
    return sql_exec(db, 244, "INSERT INTO playlistdata(plid, fid, msid) VALUES( ?1, ?2, ?3);", args, 3, NULL);
}

int plss_delete_playlistdata(void *db, uint64_t plid)
{
    struct sql_arg args[1];

    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &plid;
    return sql_exec(db, 246, "DELETE  FROM playlistdata WHERE plid=?1;", args, 1, NULL);
}

int plss_inaccuratize_playlists(void **db, uint64_t msid, char bymsid, uint64_t id)
{
    struct sql_arg args[2];
    struct sql_arg *a1;
    void *res;
    uint64_t plid;
    int rc;
    int rows;
    int i;
    char *err;

    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &id;
    if (bymsid)
        rc = sql_exec(db, 250, "SELECT plid  FROM playlists WHERE msid=?1   AND ownership=1   AND accurate=1;", args, 1, &res);
    else
        rc = sql_exec(db, 251, "SELECT plid  FROM playlists WHERE folderid=?1   AND ownership=1   AND accurate=1;", args, 1, &res);
    if (rc == -1)
        return rc;
    a1 = &args[1];
    a1->idx = 2;
    a1->type = 1;
    a1->len = 8;
    a1->data = &msid;
    rows = qdb_rows(res);
    for (i = 0; i < rows; i++) {
        plid = *(uint64_t *)qdb_cell(res, i, 0);
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &plid;
        rc = sql_exec(db, 252, "UPDATE playlists   SET accurate=0 WHERE plid=?1   AND plid=(SELECT plid               FROM playlistdata              WHERE plid=?1                AND (fid=0                     OR fid NOT IN (SELECT fid                                      FROM library                                     WHERE msid=?2))              LIMIT 1);", args, 2, NULL);
        if (rc == -1) {
            do {
                err = qdb_geterrmsg(*db);
                mme_log(171, "plss_inaccuratize_playlists", 383, 0, "Could not mark playlist with ID %llu inaccurate: (qdb error: %s)", plid, err ? err : "null");
            } while (0);
        }
    }
    qdb_freeresult(res);
    return rc;
}
