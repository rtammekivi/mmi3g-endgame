#include "sync.h"
#include <libgen.h>

int sql_exec_uint64(void *db, int flags, const char *sql, struct sql_arg *args, int nargs, uint64_t *out);
int sql_lock(void *db, int mode);
int sql_commit(void *db);
int sync_directed(void *db, uint64_t msid, const char *folder, const char *file, uint64_t fid, int flag);

int sync_file(void *db, uint64_t fid, uint64_t msid, const char *path)
{
    struct sql_arg arg;
    uint64_t folderid;
    char *dir;
    char *tmp;
    char *base;
    char *folder;
    int rc;

    if (verbose > 3)
        MME_LOG(5, "sync_file", 2526, 4, "Got sync file request for old fid %llu, new msid %llu, file \"%s\".", fid, msid, path ? path : (char *)0x08213ffc);
    if (msid == 0 || path == NULL) {
        if (fid == 0) {
            errno = EINVAL;
            return -1;
        }
        arg.idx = 1;
        arg.type = 1;
        arg.len = 8;
        arg.data = &fid;
        rc = sql_exec_uint64(db, 23, "SELECT folderid FROM library WHERE fid=?1 LIMIT 1;", &arg, 1, &folderid);
        if (rc == -1) {
            MME_LOG(2, "sync_file", 2549, 0, "Unable to get folder for file ID %llu:", fid);
            return -1;
        }
        if (rc == 0) {
            MME_LOG(2, "sync_file", 2553, 0, "File ID %llu not found.", fid);
        } else {
            rc = sql_lock(db, 3);
            if (rc != -1) {
                arg.idx = 1;
                arg.type = 1;
                arg.len = 8;
                arg.data = &fid;
                rc = sql_exec(db, 24, "UPDATE library_extra   SET copied_fid=0 WHERE copied_fid=?1;", &arg, 1, NULL);
            }
            if (rc != -1) {
                arg.idx = 1;
                arg.type = 1;
                arg.len = 8;
                arg.data = &fid;
                rc = sql_exec(db, 25, "DELETE FROM library WHERE fid=?1;", &arg, 1, NULL);
            }
            if (rc != -1) {
                arg.idx = 1;
                arg.type = 1;
                arg.len = 8;
                arg.data = &folderid;
                rc = sql_exec(db, 26, "UPDATE folders   SET filecount=filecount-1,       signature='' WHERE folderid=?1", &arg, 1, NULL);
            }
            if (rc == -1) {
                MME_LOG(2, "sync_file", 2596, 0, "Error deleting file entry with fid %llu:", fid);
                return -1;
            }
            sql_commit(db);
            return 0;
        }
        errno = EINVAL;
        return -1;
    }
    if (msid == 0 || path == NULL) {
        errno = EINVAL;
        return -1;
    }
    dir = strdup(path);
    tmp = strdup(path);
    base = basename(tmp);
    folder = dirname(dir);
    if (folder == dir && strcmp(dir, (char *)0x08214e78) != 0)
        strcat(dir, (char *)0x08214e78);
    else
        folder = (char *)0x08214e78;
    if (verbose > 3)
        MME_LOG(5, "sync_file", 2625, 4, "Syncing new file \"%s\" in folder \"%s\".", base, folder);
    rc = sync_directed(db, msid, folder, base, fid, 1);
    free(dir);
    free(tmp);
    return rc;
}
