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
            rc = -1;
        } else if (option_dynamic_columns[1])
            rc = sql_exec(db, 43, "INSERT INTO folders (msid, parentid, basepath, inode) VALUES(?2, ?1, ?4, ?5);", args, 5, NULL);
        else
            rc = sql_exec(db, 42, "INSERT INTO folders (msid, parentid, basepath) VALUES(?2, ?1, ?4);", args, 4, NULL);
    }
    if (rc != -1) {
        id = qdb_last_insert_rowid(*db, 0);
        if (parentid != 0)
            sql_exec(db, 44, "UPDATE folders   SET foldercount=foldercount+1,signature='' WHERE folderid=?1;", args, 1, NULL);
        if (id != 0)
            return id;
        mme_log(2, "mmpl_mk_folder", 3733, 0, "Could not create folder entry, unknown error");
    }
    return 0;
}
