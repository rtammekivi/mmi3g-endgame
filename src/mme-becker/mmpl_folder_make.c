#include "mmeint.h"

int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
int sql_lock(void *db, int mode);
int sql_commit(void *db);
int sql_rollback(void *db);
uint64_t qdb_last_insert_rowid(void *hdl, void *res);
int ntfy_add_event(uint64_t ntfy, int c, int type, void *data, int size);

#define option_dynamic_columns ((char *)0x0823a620)

int mmpl_dvd_createfolder(void *db, uint64_t msid, const char *name, uint64_t parentid)
{
    char path[4000];
    struct sql_arg args[4];
    void *res;
    int rc;

    snprintf(path, sizeof(path), (const char *)0x0820ca58, name);
    args[0].idx = 1;
    args[0].type = 3;
    args[0].len = strlen(path);
    args[0].data = path;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &msid;
    rc = sql_exec(db, 94, "SELECT folderid  FROM folders WHERE basepath=?1   AND msid=?2 LIMIT 1;", args, 2, &res);
    if (rc == -1)
        return rc;
    if (qdb_rows(res) > 0) {
        qdb_freeresult(res);
        return 0;
    }
    qdb_freeresult(res);
    rc = sql_lock(db, 3);
    if (rc != -1) {
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &msid;
        args[1].idx = 2;
        args[1].type = 1;
        args[1].len = 8;
        args[1].data = &parentid;
        args[2].idx = 3;
        args[2].type = 3;
        args[2].len = strlen(name);
        args[2].data = (void *)name;
        args[3].idx = 4;
        args[3].type = 3;
        args[3].len = strlen(path);
        args[3].data = path;
        rc = sql_exec(db, 95, "INSERT INTO folders (msid, parentid, foldername, basepath) VALUES(?1, ?2, ?3, ?4);", args, 4, NULL);
    }
    if (rc != -1) {
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &parentid;
        rc = sql_exec(db, 96, "UPDATE folders SET foldercount=foldercount+1 WHERE folderid=?1;", args, 1, NULL);
    }
    if (rc != -1)
        sql_commit(db);
    else
        sql_rollback(db);
    if (rc == -1) {
        mme_log(2, "mmpl_dvd_createfolder", 3518, 0, "Error inserting \"%s\" into folders table for msid %llu:", path, msid);
        return -1;
    }
    return 0;
}

struct mmpl_fid_event {
    uint64_t fid;
    uint64_t msid;
    uint64_t zero;
    int type;
};

int mmpl_createdevfid(void **db, uint64_t msid, const char *title, int ftype, char notify, int type)
{
    struct sql_arg args[4];
    struct mmpl_fid_event ev;
    void *res;
    int rc;
    uint64_t fid;

    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &msid;
    rc = sql_exec(db, 127, "SELECT 1 FROM library WHERE msid=?1;", args, 1, &res);
    if (rc == -1)
        return rc;
    if (qdb_rows(res) > 0) {
        qdb_freeresult(res);
        return 0;
    }
    qdb_freeresult(res);
    rc = sql_lock(db, 3);
    if (rc != -1) {
        args[0].idx = 1;
        args[0].type = 1;
        args[0].value = ftype;
        args[0].len = 8;
        args[0].data = &args[0].value;
        args[1].idx = 2;
        args[1].type = 1;
        args[1].len = 8;
        args[1].data = &msid;
        do {
            if (title != NULL) {
                args[2].idx = 3;
                args[2].type = 3;
                args[2].len = strlen(title);
                args[2].data = (void *)title;
            } else {
                args[2].idx = 3;
                args[2].type = 6;
                args[2].len = 0;
                args[2].data = NULL;
            }
        } while (0);
        args[3].idx = 4;
        args[3].type = 1;
        args[3].len = 8;
        args[3].data = &msid;
        rc = sql_exec(db, 97, "INSERT INTO library(ftype, folderid, title, msid, copyright, accurate) VALUES(?1, (SELECT min(folderid) FROM folders WHERE msid=?2), ?3, ?4, 1, 1);", args, 4, NULL);
    }
    if (rc != -1) {
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &msid;
        rc = sql_exec(db, 98, "UPDATE folders SET filecount=filecount+1 WHERE folderid=(SELECT min(folderid) FROM folders WHERE msid=?1);", args, 1, NULL);
    }
    if (rc == -1) {
        sql_rollback(db);
        return rc;
    }
    sql_commit(db);
    if (notify) {
        fid = qdb_last_insert_rowid(*db, 0);
        if (fid == 0) {
            mme_log(2, "mmpl_createdevfid", 3579, 0, "Error getting file ID of DVD device: %s (%d).", strerror(errno), errno);
        } else {
            ev.fid = fid;
            ev.msid = msid;
            ev.zero = 0;
            ev.type = type;
            ntfy_add_event(0, 2, 19, &ev, sizeof(ev));
        }
    }
    return 0;
}

uint64_t mmpl_get_rootfolderid(void *db, uint64_t msid)
{
    struct sql_arg args[1];
    void *res;
    uint64_t id;

    id = 0;
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &msid;
    if (sql_exec(db, 99, "SELECT folderid FROM folders WHERE msid=?1 AND parentid=0 LIMIT 1;", args, 1, &res) == -1) {
        mme_log(2, "mmpl_get_rootfolderid", 3608, 0, "Error reading root folder id from folders table");
        return 0;
    }
    if (qdb_rows(res) > 0)
        id = *(uint64_t *)qdb_cell(res, 0, 0);
    qdb_freeresult(res);
    return id;
}

uint64_t mmpl_get_folderid(void *db, uint64_t msid, const char *folder)
{
    struct sql_arg args[2];
    void *res;
    uint64_t id;

    id = 0;
    if (db == NULL || msid == 0 || folder == NULL) {
        errno = EINVAL;
        return 0;
    }
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &msid;
    args[1].idx = 2;
    args[1].type = 3;
    args[1].len = strlen(folder);
    args[1].data = (void *)folder;
    if (sql_exec(db, 100, "SELECT folderid FROM folders WHERE msid=?1 AND basepath=?2 LIMIT 1;", args, 2, &res) == -1)
        return 0;
    if (qdb_rows(res) > 0)
        id = *(uint64_t *)qdb_cell(res, 0, 0);
    else
        errno = ENODATA;
    qdb_freeresult(res);
    return id;
}

uint64_t mmpl_mk_folder(void **db, uint64_t msid, const char *name, uint64_t parentid, const char *path, uint64_t *inode)
{
    struct sql_arg args[5];
    uint64_t ino;
    uint64_t id;
    int rc;

    ino = inode != NULL ? *inode : 0;
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &parentid;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &msid;
    do {
        if (name != NULL) {
            args[2].idx = 3;
            args[2].type = 3;
            args[2].len = strlen(name);
            args[2].data = (void *)name;
        } else {
            args[2].idx = 3;
            args[2].type = 6;
            args[2].len = 0;
            args[2].data = NULL;
        }
    } while (0);
    args[3].idx = 4;
    args[3].type = 3;
    args[3].len = strlen(path);
    args[3].data = (void *)path;
    args[4].idx = 5;
    args[4].type = 1;
    args[4].len = 8;
    args[4].data = &ino;
    if (db == NULL || msid == 0 || path == NULL) {
        errno = EINVAL;
        return 0;
    }
    if (name != NULL) {
        if (option_dynamic_columns[1])
            rc = sql_exec(db, 41, "INSERT INTO folders (msid, parentid, foldername, basepath, inode) VALUES(?2, ?1, ?3, ?4, ?5);", args, 5, NULL);
        else
            rc = sql_exec(db, 40, "INSERT INTO folders (msid, parentid, foldername, basepath) VALUES(?2, ?1, ?3, ?4);", args, 4, NULL);
    } else {
        if (parentid != 0) {
            MME_LOG(2, "mmpl_mk_folder", 3692, 0, "Invalid request to make folder. Empty foldername and parentid=%llu.", parentid);
            errno = EINVAL;
            return 0;
        } else if (option_dynamic_columns[1])
            rc = sql_exec(db, 43, "INSERT INTO folders (msid, parentid, basepath, inode) VALUES(?2, ?1, ?4, ?5);", args, 5, NULL);
        else
            rc = sql_exec(db, 42, "INSERT INTO folders (msid, parentid, basepath) VALUES(?2, ?1, ?4);", args, 4, NULL);
    }
    if (rc == -1)
        return 0;
    id = qdb_last_insert_rowid(*db, 0);
    if (parentid != 0)
        sql_exec(db, 44, "UPDATE folders   SET foldercount=foldercount+1,signature='' WHERE folderid=?1;", args, 1, NULL);
    if (id == 0)
        mme_log(2, "mmpl_mk_folder", 3733, 0, "Could not create folder entry, unknown error");
    else
        return id;
    return 0;
}
