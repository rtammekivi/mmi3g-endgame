#include <alloca.h>
#include <unistd.h>
#include <sys/stat.h>
#include "mmeint.h"

int qdb_rows(void *res);
int qdb_cell_length(void *res, int row, int col);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
int sql_lock(void *db, int mode);
int sql_commit(void *db);
int sql_rollback(void *db);
uint64_t mmpl_files_num_get(void **db, uint64_t id, char bymsid);
uint64_t mmpl_playlists_num_get(void **db, uint64_t id, char bymsid);
uint64_t mmpl_folders_num_get(void **db, uint64_t id, char bymsid);
uint64_t mmpl_get_rootfolderid(void *db, uint64_t msid);
uint64_t mmpl_mk_folder(void **db, uint64_t msid, const char *name, uint64_t parentid, const char *path, uint64_t *inode);
int mme_ms_mountpath_get(uint64_t msid, char *buf, int size);

extern char option_dynamic_columns[2];

#define SQL_ARG(p, i, t, l, d) { struct sql_arg *_a = (p); _a->idx = (i); _a->type = (t); _a->len = (l); _a->data = (d); }

#define MIN(a, b) ((a) < (b) ? (a) : (b))

int mmpl_languages_get(void *db, char **codes, unsigned max)
{
    void *res;
    int rc;
    int i;

    rc = sql_exec(db, 101, "SELECT lang_code FROM languages;", NULL, 0, &res);
    if (rc == -1)
        return rc;
    if (qdb_rows(res) != 1) {
        qdb_freeresult(res);
        mme_log(2, "mmpl_languages_get", 3763, 0, "Unable to get language codes: No valid results.");
        return -1;
    }
    for (i = 0; i < MIN(qdb_rows(res), max); i++) {
        rc = qdb_cell_length(res, 0, i);
        if (rc != 0)
            strncpy(codes[i], qdb_cell(res, 0, i), 6);
        else
            codes[i] = NULL;
    }
    rc = qdb_rows(res);
    qdb_freeresult(res);
    return rc;
}

int mmpl_language_find(void *db, const char *code)
{
    struct sql_arg args[1];
    void *res;
    int rows;

    args[0].idx = 1;
    args[0].type = 3;
    args[0].len = strlen(code);
    args[0].data = (void *)code;
    if (sql_exec(db, 102, "SELECT lang_code FROM languages WHERE lang_code=?1 LIMIT 1;", args, 1, &res) == -1)
        return -1;
    rows = qdb_rows(res);
    qdb_freeresult(res);
    return rows;
}

int mmpl_locale_set(void *db, const char *locale)
{
    char lang[3];
    struct sql_arg args[1];
    int rc;

    lang[0] = locale[0];
    lang[1] = locale[1];
    lang[2] = 0;
    rc = sql_lock(db, 3);
    if (rc != -1)
        rc = sql_exec(db, 103, "UPDATE languages SET active=0 WHERE active=1;", NULL, 0, NULL);
    if (rc != -1) {
        SQL_ARG(&args[0], 1, 3, strlen(lang), lang);
        rc = sql_exec(db, 104, "UPDATE languages SET active=1 WHERE lang_code=?1;", args, 1, NULL);
    }
    if (rc != -1)
        rc = sql_exec(db, 105, "UPDATE library_genres SET genre=(SELECT unknown_genre FROM languages WHERE active=1) WHERE genre_id=1;", NULL, 0, NULL);
    if (rc != -1)
        rc = sql_exec(db, 106, "UPDATE library_artists SET artist=(SELECT unknown_artist FROM languages WHERE active=1) WHERE artist_id=1;", NULL, 0, NULL);
    if (rc != -1)
        rc = sql_exec(db, 107, "UPDATE library_albums SET album=(SELECT unknown_album FROM languages WHERE active=1) WHERE album_id=1;", NULL, 0, NULL);
    if (rc != -1)
        rc = sql_exec(db, 108, "UPDATE library_composers SET composer=(SELECT unknown_composer FROM languages WHERE active=1) WHERE composer_id=1;", NULL, 0, NULL);
    if (rc != -1)
        rc = sql_exec(db, 109, "UPDATE library_categories SET category=(SELECT unknown_category FROM languages WHERE active=1) WHERE category_id=1;", NULL, 0, NULL);
    if (rc != -1)
        rc = sql_exec(db, 110, "UPDATE library_languages SET language=(SELECT unknown_language FROM languages WHERE active=1) WHERE language_id=1;", NULL, 0, NULL);
    if (rc != -1)
        rc = sql_exec(db, 111, "UPDATE library_conductors SET conductor=(SELECT unknown_conductor FROM languages WHERE active=1) WHERE conductor_id=1;", NULL, 0, NULL);
    if (rc != -1)
        rc = sql_exec(db, 112, "UPDATE library_soloists SET soloist=(SELECT unknown_soloist FROM languages WHERE active=1) WHERE soloist_id=1;", NULL, 0, NULL);
    if (rc != -1)
        rc = sql_exec(db, 113, "UPDATE library_ensembles SET ensemble=(SELECT unknown_ensemble FROM languages WHERE active=1) WHERE ensemble_id=1;", NULL, 0, NULL);
    if (rc != -1)
        rc = sql_exec(db, 114, "UPDATE library_opus SET opus=(SELECT unknown_opus FROM languages WHERE active=1) WHERE opus_id=1;", NULL, 0, NULL);
    if (rc == -1) {
        sql_rollback(db);
        mme_log(2, "mmpl_locale_set", 3892, 0, "Unable to set current locale.");
        return rc;
    }
    sql_commit(db);
    if (verbose > 0)
        mme_log(5, "mmpl_locale_set", 3896, 1, "Set locale to '%s'.", locale);
    return 0;
}

int mmpl_get_ftype(const char *name)
{
    struct {
        int type;
        const char *name;
    } types[] = {
        { 1, "audio" },
        { 2, "video" },
        { 3, "audiovideo" },
        { 4, "photo" },
        { 5, "device" },
        { 0, NULL },
    };
    int i;

    for (i = 0; types[i].type != 0 && types[i].name != NULL; i++) {
        if (strcmpi(name, types[i].name) == 0)
            return types[i].type;
    }
    return 0;
}

int mmpl_fid_get_accurate(void *db, uint64_t fid)
{
    struct sql_arg args[1];
    void *res;
    uint64_t accurate;
    int rc;

    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &fid;
    rc = sql_exec(db, 115, "SELECT accurate FROM library WHERE fid=?1 LIMIT 1;", args, 1, &res);
    if (rc == -1)
        return rc;
    if (qdb_rows(res) != 1) {
        MME_LOG(2, "mmpl_fid_get_accurate", 3955, 0, "Could not get 'accurate' for file %llu.", fid);
        qdb_freeresult(res);
        return -1;
    }
    accurate = *(uint64_t *)qdb_cell(res, 0, 0);
    qdb_freeresult(res);
    return accurate;
}

int mmpl_is_folder_or_ms_new(void **db, uint64_t id, char bymsid)
{
    int n;

    if (id == 0) {
        errno = EINVAL;
        return -1;
    }
    n = mmpl_files_num_get(db, id, bymsid);
    if (n < 0)
        return n;
    if (n > 0)
        return 0;
    n = mmpl_playlists_num_get(db, id, bymsid);
    if (n < 0)
        return n;
    if (n > 0)
        return 0;
    n = mmpl_folders_num_get(db, id, bymsid);
    if (n < 0)
        return n;
    if (n > bymsid)
        return 0;
    return 1;
}

int mmpl_folderid_get_make(void *db, uint64_t msid, const char *path, const char *name, uint64_t *folderid)
{
    char fullpath[4000];
    struct stat64 st;
    char *save;
    uint64_t parentid;
    char *folder_path;
    char *p;
    char *tok;
    char *next;
    char *src;
    uint64_t *ino;
    uint64_t id;
    int rc;

    parentid = 0;
    p = (char *)path;
    rc = strlen(path);
    if (path[0] != '/' || path[rc - 1] != '/') {
        p = alloca(rc + 4);
        if (p == NULL) {
            mme_log(1, "mmpl_folderid_get_make", 4036, 0, "Unable to allocate space for corrected path.");
            return -1;
        }
        if (path[0] != '/') {
            p[0] = '/';
            p[1] = 0;
        } else {
            p[0] = 0;
        }
        strcat(p, path);
        if (path[rc - 1] != '/')
            strcat(p, (const char *)0x0820b0e4);
    }
    id = mmpl_get_folderid(db, msid, p);
    if (id != 0) {
        *folderid = id;
        return 0;
    }
    rc = mme_ms_mountpath_get(msid, fullpath, sizeof(fullpath));
    if (rc < 0)
        return rc;
    rc--;
    memccpy(fullpath + rc, p, 0, sizeof(fullpath) - 1 - rc);
    fullpath[sizeof(fullpath) - 1] = 0;
    rc = eaccess(fullpath, R_OK);
    if (rc == -1) {
        mme_log(2, "mmpl_folderid_get_make", 4073, 0, "Failed to access fullpath %s", fullpath);
        return -1;
    }
    folder_path = strdup(p);
    if (folder_path == NULL) {
        mme_log(1, "mmpl_folderid_get_make", 4084, 0, "Could not allocate folder_path.  errno=%d", errno);
        return -1;
    }
    *(short *)fullpath = *(const short *)0x0820b0e4;
    src = folder_path;
    tok = NULL;
    id = mmpl_get_rootfolderid(db, msid);
    while (id != 0) {
        parentid = id;
        tok = strtok_r(src, (const char *)0x0820b0e4, &save);
        if (tok == NULL) {
            MME_LOG(2, "mmpl_folderid_get_make", 4105, 0, "Path \"%s\" badly formed.", path);
            rc = -1;
            break;
        }
        src = NULL;
        strcat(fullpath, tok);
        strcat(fullpath, (const char *)0x0820b0e4);
        id = mmpl_get_folderid(db, msid, fullpath);
    }
    if (rc == 0) {
        while (tok != NULL) {
            next = strtok_r(NULL, (const char *)0x0820b0e4, &save);
            ino = NULL;
            if (option_dynamic_columns[1]) {
                stat64(fullpath, &st);
                ino = &st.st_ino;
            }
            id = mmpl_mk_folder(db, msid, next == NULL ? (name != NULL ? name : tok) : tok, parentid, fullpath, ino);
            if (id == 0) {
                rc = -1;
                break;
            }
            tok = next;
            if (tok != NULL) {
                strcat(fullpath, tok);
                strcat(fullpath, (const char *)0x0820b0e4);
                parentid = id;
            }
        }
    }
    free(folder_path);
    if (rc == 0)
        *folderid = id;
    return rc;
}
