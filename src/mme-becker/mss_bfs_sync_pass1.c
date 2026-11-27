#define _LARGEFILE64_SOURCE 1
#include <alloca.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include "sync.h"

extern const char msg_error_allocating_d_bytes_for_path_bu[] __asm__("s_081ff344");
extern const char fmt_s_s[] __asm__("s_081ff370");

static int how_process_file(const char *name, int *type) __asm__("FUN_0816cfa0");

int mss_bfs_sync_folder_pass1(struct sync_ctx *c, const char *folder)
{
    uint64_t folderid;
    int r;

    if (verbose > 1)
        mme_log(5, "mss_bfs_sync_folder_pass1", 311, 2, "Attempting directed sync on media store %llu folder \"%s\".", c->msid, folder);
    if (mmpl_folderid_get_make(c->db, c->msid, folder, 0, &folderid) == -1) {
        mme_log(2, "mss_bfs_sync_folder_pass1", 319, 0, "Unable to make folders for path \"%s\".", folder);
        return 6;
    }
    if (mmpl_folders_set_unsynced(c->db, folderid, 0, 1) == -1)
        return 6;
    r = mss_bfsrecurse_folder_trim(c, folderid, folder);
    if (r & 0x80)
        return r;
    return mss_bfsrecurse_sync_folder(c, folderid, folder);
}

int mss_bfs_sync_device_pass1(struct sync_ctx *c)
{
    struct sql_arg args[2];
    char ent[168];
    uint64_t folderid;
    int first;
    char *path;
    int size;
    int r;

    first = 1;
    path = 0;
    r = 6;
    if (verbose > 1)
        mme_log(5, "mss_bfs_sync_device_pass1", 355, 2, "msid=%llu -- First PASS --", c->msid);
    if (mmpl_folderid_get_make(c->db, c->msid, "/", 0, &folderid) == -1) {
        mme_log(1, "mss_bfs_sync_device_pass1", 365, 0, "Could not get root folderid for msid %llu.", c->msid);
        goto done;
    }
    args[0].idx = 1;
    args[0].type = 1;
    args[0].value = 1;
    args[0].len = 8;
    args[0].data = &args[0].value;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &folderid;
    if (sql_exec(c->db, 0x10b, "UPDATE folders   SET synced=(synced&(~?1)) WHERE folderid=?2;", args, 2, 0) == -1)
        goto done;
    size = 4000;
    if ((path = malloc(size)) == 0) {
        mme_log(2, "mss_bfs_sync_device_pass1", 392, 0, msg_error_allocating_d_bytes_for_path_bu, size);
        goto done;
    }
    snprintf(path, 3999, "%s/", c->mountpath);
    r = mss_bfsrecurse_folder_trim(c, folderid, "");
    if (r & 0x80)
        goto done;
    r = mss_bfsrecurse(c, path, 4000, ent, folderid, &first, 0);
    if (r & 0x80)
        mme_log(2, "mss_bfs_sync_device_pass1", 410, 0, "Failed sync during first pass on msid=%llu.", c->msid);
done:
    if (path)
        free(path);
    return r;
}

static int how_process_file(const char *name, int *type)
{
    char *ext;
    int t;

    if ((ext = mme_util_getextension(name)) == 0) {
        MME_VLOG(3, 5, "how_process_file", 445, 4, "SKIP FILE (no extension) -- %s --", name);
        return 1;
    }
    t = mme_util_decodeextension(ext);
    if (type)
        *type = t;
    if (t == 0) {
        if (mme_util_playlistextension(ext))
            return 3;
        MME_VLOG(3, 5, "how_process_file", 463, 4, "SKIP FILE (unsupported extension)-- %s --", name);
        return 1;
    }
    return 2;
}

struct sql_stmt {
    const char *sql;
    int idx;
    int nargs;
};

struct sync_file_event {
    uint64_t fid;
    uint64_t msid;
    uint64_t last_sync;
    int status;
    int pad;
};

#define option_dynamic_columns ((char *)0x0823a620)

int sql_exec_uint64(void *db, int flags, const char *sql, struct sql_arg *args, int nargs, uint64_t *out);
int sql_exec_atomic(void *db, int lock, struct sql_stmt *stmts, unsigned n, struct sql_arg *args);
int sync_max_lib_entries_get(void *db, uint64_t msid, struct sync_thread *t);
int mss_bfsrecurse_sync_file_1(struct sync_ctx *c, const char *path, const char *file, struct stat64 *st, int type, uint64_t folderid, int *added) __asm__("FUN_0816efe0");
int mss_bfsrecurse_sync_file_2(struct sync_ctx *c, const char *path, uint64_t fid) __asm__("FUN_0816fa40");
int mss_syncplaylists(struct sync_ctx *c, uint64_t folderid);

int mss_sync_file(struct sync_ctx *c, const char *folder, const char *file)
{
    struct sql_arg args[6];
    struct stat64 st;
    char path[4000];
    uint64_t folderid;
    uint64_t fid = 0;
    uint64_t oldfid;
    uint64_t oldfolderid;
    int type;
    int added;
    int rc = 0;
    int newfile;
    int r;
    int fd;
    char *err;

    if (verbose > 3)
        MME_LOG(5, "mss_sync_file", 488, 4, "Syncing file \"%s%s\" on media store %llu; old file ID %llu.", folder, file, c->msid, ((struct sync_thread *)c->thread)->id);
    if ((r = mmpl_folderid_get_make(c->db, c->msid, folder, 0, &folderid)) != 0) {
        MME_LOG(2, "mss_sync_file", 496, 0, "Unable to make folders for path \"%s\".", folder);
        return 6;
    }
    snprintf(path, 3999, "%s%s%s", c->mountpath, folder, file);
    fd = open64(path, O_RDONLY);
    if (fd == -1) {
        MME_LOG(2, "mss_sync_file", 509, 0, "File \"%s\" not accessible: (%s) %d.", path, strerror(errno), errno);
        return 2;
    }
    r = fstat64(fd, &st);
    close(fd);
    if (r == -1) {
        MME_LOG(2, "mss_sync_file", 517, 0, "Unable to get stat for \"%s\": (%s) %d.", path, strerror(errno), errno);
        return 2;
    }
    if ((st.st_mode & S_IFMT) != S_IFREG) {
        MME_LOG(2, "mss_sync_file", 525, 0, "Invalid file type for \"%s\".", path);
        errno = EINVAL;
        return 4;
    }
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = c;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &folderid;
    args[2].idx = 3;
    args[2].type = 3;
    args[2].len = strlen(file);
    args[2].data = (void *)file;
    if (sql_exec_uint64(c->db, 0x10f, "SELECT fid  FROM library WHERE msid=?1   AND folderid=?2   AND filename=?3 LIMIT 1;", args, 3, &fid) == -1)
        return 6;
    oldfid = ((struct sync_thread *)c->thread)->id;
    if (oldfid != 0) {
        if (fid != 0) {
            MME_LOG(2, "mss_sync_file", 561, 0, "File \"%s\" at \"%s\" is already in database (fid %llu).", file, folder, fid);
            errno = EINVAL;
            return 6;
        }
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &oldfid;
        args[1].idx = 2;
        args[1].type = 3;
        args[1].len = strlen(file);
        args[1].data = (void *)file;
        if ((r = sql_exec_uint64(c->db, 0x110, "SELECT folderid  FROM library WHERE fid=?1 LIMIT 1;", args, 1, &oldfolderid)) == -1)
            return 6;
        if (r == 0) {
            MME_LOG(2, "mss_sync_file", 591, 0, "Folder ID for file ID %llu not found.", oldfid);
            errno = EINVAL;
            return 6;
        }
        if (oldfolderid != folderid) {
            struct sql_stmt stmts[3];

            args[2].idx = 3;
            args[2].type = 1;
            args[2].len = 8;
            args[2].data = &folderid;
            args[3].idx = 4;
            args[3].type = 1;
            args[3].len = 8;
            args[3].data = c;
            args[4].idx = 5;
            args[4].type = 1;
            args[4].len = 8;
            args[4].data = &oldfolderid;
            if (option_dynamic_columns[0]) {
                args[5].idx = 6;
                args[5].type = 1;
                args[5].value = st.st_ino;
                args[5].len = 8;
                args[5].data = &args[5].value;
                stmts[0].sql = "UPDATE library SET folderid=?3,msid=?4,filename=?2,inode=?6 WHERE fid=?1;";
                stmts[0].idx = 0x112;
                stmts[0].nargs = 6;
            } else {
                stmts[0].sql = "UPDATE library SET folderid=?3,msid=?4,filename=?2 WHERE fid=?1;";
                stmts[0].idx = 0x112;
                stmts[0].nargs = 4;
            }
            stmts[1].sql = "UPDATE folders SET filecount=filecount-1 WHERE folderid=?5;";
            stmts[1].idx = 0x114;
            stmts[1].nargs = 5;
            stmts[2].sql = "UPDATE folders SET filecount=filecount+1 WHERE folderid=?3;";
            stmts[2].idx = 0x113;
            stmts[2].nargs = 3;
            r = sql_exec_atomic(c->db, 3, stmts, 3, args);
        } else {
            r = sql_exec(c->db, 0x10c, "UPDATE library   SET filename=?2 WHERE fid=?1;", args, 2, 0);
        }
        if (r < 0) {
            err = qdb_geterrmsg(*(void **)c->db);
            MME_LOG(0xab, "mss_sync_file", 650, 0, "Error updating sync'd file %llu: (qdb error: %s)", oldfid, err ? err : "null");
            return 6;
        }
    } else {
        added = 1;
        newfile = 0;
        if (how_process_file(file, &type) != 2)
            return 4;
        if (fid == 0) {
            if (verbose > 2)
                MME_LOG(5, "mss_sync_file", 673, 3, "File \"%s\" in folder %llu on media store %llu not found in library.", file, folderid, c->msid);
            newfile = 1;
        } else if (verbose > 2)
            MME_LOG(5, "mss_sync_file", 677, 3, "File \"%s\" found in library with file ID %llu.", file, fid);
        if ((r = sync_max_lib_entries_get(c->db, c->msid, c->thread)) == -1)
            return 0x86;
        rc = mss_bfsrecurse_sync_file_1(c, path, file, &st, type, folderid, &added);
        if (rc != 0 && rc != 7)
            return rc;
        sync_merge(1);
        if (newfile) {
            if (sql_exec(c->db, 0x10d, "UPDATE folders   SET filecount=filecount+1 WHERE folderid=?2;", args, 2, 0) == -1 && verbose > 0)
                MME_LOG(3, "mss_sync_file", 717, 1, "Filecount for folder ID %llu is not accurate.", folderid);
            if ((r = sql_exec_uint64(c->db, 0x111, "SELECT fid  FROM library WHERE msid=?1   AND folderid=?2   AND filename=?3 LIMIT 1;", args, 3, &fid)) == -1)
                return 6;
            if (r == 0) {
                MME_LOG(2, "mss_sync_file", 741, 0, "File \"%s\" in folder %llu on media store %llu not found in library.", file, folderid, c->msid);
                return 6;
            }
        }
        if (added == 1) {
            struct sync_file_event ev;

            ev.fid = fid;
            ev.msid = c->msid;
            ev.last_sync = *(uint64_t *)((struct sync_thread *)c->thread)->pad10;
            ev.status = ((struct sync_thread *)c->thread)->status;
            ntfy_add_event(0, 2, 19, &ev, 32);
        }
        rc = mss_bfsrecurse_sync_file_2(c, path, fid);
    }
    return rc;
}

#define THREAD(c) ((struct sync_thread *)(c)->thread)
#define SYNC_FLAG_SET(c, f) do { THREAD(c)->flags |= (f); } while (0)
#define SYNC_FLAG_CLR(c, f) do { THREAD(c)->flags &= ~(f); } while (0)

int sync_priority_folder(struct sync_ctx *c, uint64_t folderid, int size, uint64_t current, void *ent, int *first, int depth)
{
    struct sql_arg args[1];
    char *path = 0;
    void *res = 0;
    int rc = 0;
    char wasprio = ((int)THREAD(c)->flags >> 14) & 1;

    depth++;
    if (verbose > 2)
        MME_LOG(5, "sync_priority_folder", 792, 3, "Requested priority folder ID %llu (current %llu).", folderid, current);
    sync_merge(1);
    do {
        if (folderid == current) {
            if (verbose > 1)
                MME_LOG(5, "sync_priority_folder", 805, 2, "Already synchronizing requested priority folder ID %llu", folderid);
            break;
        }
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &folderid;
        if (sql_exec(c->db, 0x10e, "SELECT basepath  FROM folders WHERE folderid=?1;", args, 1, &res) == -1)
            break;
        if (qdb_rows(res) == 0) {
            if (verbose > 0)
                MME_LOG(3, "sync_priority_folder", 825, 1, "No basepath found for priority folder %llu", folderid);
            break;
        }
        if (verbose > 1)
            MME_LOG(5, "sync_priority_folder", 830, 2, "Syncing priority folder \"%s\".", qdb_cell(res, 0, 0));
        path = alloca(size);
        if (path == 0) {
            MME_LOG(2, "sync_priority_folder", 839, 0, "Error allocating path buffer for priority sync of \"%s\".", qdb_cell(res, 0, 0));
            break;
        }
        snprintf(path, size, fmt_s_s, c->mountpath, qdb_cell(res, 0, 0));
        qdb_freeresult(res);
        res = 0;
        THREAD(c)->pad1f69 = 0;
        SYNC_FLAG_CLR(c, 0x4000);
        rc = mss_bfsrecurse_folder_trim(c, folderid, path + strlen(c->mountpath));
        if (rc & 0x80) {
            MME_LOG(2, "sync_priority_folder", 870, 0, "Trim of priority folder %llu failed.", folderid);
            break;
        }
        rc = mss_bfsrecurse(c, path, size, ent, folderid, first, depth);
        if (rc & 0x80) {
            MME_LOG(2, "sync_priority_folder", 878, 0, "Syncing priority folder %llu failed.", folderid);
            break;
        }
        if (THREAD(c)->type & 2) {
            sync_merge(1);
            if (verbose > 2)
                MME_LOG(5, "sync_priority_folder", 893, 3, "Syncing priority folder %llu for second pass.", folderid);
            rc = mss_bfs_sync_pass2(c, folderid, depth);
        }
        if (THREAD(c)->type & 4) {
            if (verbose > 2)
                MME_LOG(5, "sync_priority_folder", 901, 3, "Syncing priority folder %llu for third pass.", folderid);
            rc = mss_syncplaylists(c, folderid);
        }
    } while (0);
    if (res) {
        qdb_freeresult(res);
        res = 0;
    }
    sync_merge(1);
    if (wasprio)
        SYNC_FLAG_SET(c, 0x4000);
    else
        SYNC_FLAG_CLR(c, 0x4000);
    return rc;
}
