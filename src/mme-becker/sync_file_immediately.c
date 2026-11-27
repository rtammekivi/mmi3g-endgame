#include "sync.h"
#include <alloca.h>
#include <libgen.h>
#include <sys/stat.h>

#define option_dynamic_columns ((char *)0x0823a620)

int sync_file_immediately(void **db, uint64_t msid, const char *filepath, uint64_t *fid)
{
    struct sync_pass1 f;
    struct stat64 st;
    struct sql_arg args[2];
    uint64_t folderid;
    void *res;
    char *copy;
    char *folder;
    char *base;
    int retried;
    int len;
    char *dir;
    int dlen;
    char *msg;
    int err;

    retried = 0;
    if (filepath == NULL || *filepath != '/' || fid == NULL || msid == 0 || db == NULL) {
        MME_LOG(2, "sync_file_immediately", 2970, 0, "Invalid data passed in");
        errno = EINVAL;
        return -1;
    }
    len = strlen(filepath);
    copy = alloca(len + 1);
    if (copy == NULL) {
        MME_LOG(1, "sync_file_immediately", 2978, 0, "Could not allocate memory for filepath_copy");
        return -1;
    }
    strncpy(copy, filepath, len);
    copy[len] = '\0';
    dir = dirname(copy);
    dlen = strlen(dir);
    folder = alloca(dlen + 2);
    if (folder == NULL) {
        MME_LOG(1, "sync_file_immediately", 2988, 0, "Could not allocate memory for folderpath");
        return -1;
    }
    strncpy(folder, dir, dlen);
    folder[dlen] = '\0';
    if (folder[dlen - 1] != '/')
        strcat(folder, (char *)0x08214e78);
    strncpy(copy, filepath, len);
    copy[len] = '\0';
    base = basename(copy);
    if (strncmp(base, ".", 2) == 0 || strncmp(folder, ".", 2) == 0) {
        MME_LOG(2, "sync_file_immediately", 3003, 0, "Invalid filepath: %s", filepath);
        errno = EINVAL;
        return -1;
    }
    sync_suspend_on_ms(msid, 1);
    if (sync_merge(1) == -1) {
        err = errno;
        MME_LOG(2, "sync_file_immediately", 3014, 0, "Could not merge sync buffer.  failing sync of filepath '%s'", filepath);
        sync_resume_on_ms(msid);
        errno = err;
        return -1;
    }
    if (mmpl_folderid_get_make(db, msid, folder, 0, &folderid) == -1) {
        err = errno;
        MME_LOG(2, "sync_file_immediately", 3026, 0, "Could not create folders for sync file immediately.  filepath='%s', msid=%llu, folderpath='%s'", filepath, msid, folder);
        sync_resume_on_ms(msid);
        errno = err;
        return -1;
    }
    if (folderid == 0) {
        err = errno;
        MME_LOG(2, "sync_file_immediately", 3036, 0, "Could not create folders for sync file immediately.  filepath='%s'", filepath);
        sync_resume_on_ms(msid);
        errno = err;
        return -1;
    }
    for (;;) {
        args[0].idx = 1;
        args[0].type = 3;
        args[0].len = strlen(base);
        args[0].data = base;
        args[1].idx = 2;
        args[1].type = 1;
        args[1].len = 8;
        args[1].data = &folderid;
        if (sql_exec(db, 27, "SELECT fid FROM library WHERE filename=?1 AND folderid=?2;", args, 2, &res) == -1) {
            err = errno;
            msg = qdb_geterrmsg(*db);
            MME_LOG(171, "sync_file_immediately", 3051, 0, "Could not find fid for filename %s (qdb error: %s)", base, msg ? msg : "null");
            sync_resume_on_ms(msid);
            errno = err;
            return -1;
        }
        if (qdb_rows(res) != 1 && !retried) {
            qdb_freeresult(res);
            memset(&f, 0, sizeof f);
            f.msid = msid;
            f.folderid = folderid;
            f.filename = strdup(base);
            if (*option_dynamic_columns) {
                stat64(filepath, &st);
                f.ino = st.st_ino;
            }
            if (sync_addFirstPassFile(&f) == -1) {
                err = errno;
                MME_LOG(2, "sync_file_immediately", 3075, 0, "Could not create fid for sync file immediately.  filepath='%s'", filepath);
                sync_resume_on_ms(msid);
                errno = err;
                return -1;
            }
            if (sync_merge(1) == -1) {
                err = errno;
                MME_LOG(2, "sync_file_immediately", 3085, 0, "Could not merge sync buffer.  failing sync of filepath '%s'", filepath);
                sync_resume_on_ms(msid);
                errno = err;
                return -1;
            }
            retried = 1;
            continue;
        }
        if (qdb_rows(res) != 1 && retried) {
            qdb_freeresult(res);
            MME_LOG(2, "sync_file_immediately", 3095, 0, "Could not create fid to sync immediately. It was inserted but not found. filepath=%s, folderid=%llu", filepath, folderid);
            sync_resume_on_ms(msid);
            errno = ENODATA;
            return -1;
        }
        *fid = *(uint64_t *)qdb_cell(res, 0, 0);
        qdb_freeresult(res);
        break;
    }
        sync_fid_immediately(db, *fid);
        sync_resume_on_ms(msid);
    return 0;
}
