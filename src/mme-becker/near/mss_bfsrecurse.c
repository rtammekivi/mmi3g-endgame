#define _LARGEFILE64_SOURCE 1
#include <alloca.h>
#include <dirent.h>
#include <sys/stat.h>
#include "sync.h"

#define THREAD(c) ((struct sync_thread *)(c)->thread)

static int how_process_file(const char *name, int *type) __asm__("FUN_0816cfa0");
int mss_bfsrecurse_sync_file_1(struct sync_ctx *c, const char *path, const char *file, struct stat64 *st, int type, uint64_t folderid, int *added) __asm__("FUN_0816efe0");
int sync_priority_folder(struct sync_ctx *c, uint64_t folderid, int size, uint64_t current, void *ent, int *first, int depth);

struct sync_limit_event {
    int type;
    int pad;
    uint64_t msid;
    int status;
    unsigned max;
};

struct pass1_mss {
    char pad[32];
    int (*getcaps)(void *db, uint64_t msid, uint64_t *caps);
};

#define sync_max_dir_entries (*(unsigned *)0x0822ba34)
#define sync_max_depth (*(unsigned *)0x0822ba18)

uint64_t sync_get_prioritized_folderid(uint64_t msid, unsigned depth);
int folder_sync_event_started(uint64_t msid, int type, uint64_t folderid);
int sync_has_folder_changed(void *db, uint64_t folderid, const char *signature);
int sync_get_dir_signature(const char *dirpath, DIR *dir, char *sig, uint64_t *nfiles_out, uint64_t *ndirs_out, uint64_t *size_out, unsigned char flags);
int sync_update_folder_pass1(void *ctx, uint64_t folderid, const char *signature, uint64_t msid, uint64_t f32, uint64_t f56, uint64_t f40);
int sync_set_synced_folder_pass1(void *ctx, uint64_t folderid, uint64_t msid);
int sync_set_complete_pass1(void *ctx, uint64_t folderid, uint64_t msid, unsigned count);
int sync_skip_file(const char *name);
int sync_stat(const char *path, struct dirent64 *d, struct stat64 *st);
uint64_t mmpl_mk_folder(void *db, uint64_t msid, const char *name, uint64_t parentid, const char *path, struct stat64 *st);
int mmpl_ms_folder_path_get(void *db, uint64_t msid, char *path, uint64_t folderid);
int _mss_bfsrecurse_sync_playlists(struct sync_ctx *c, const char *path, const char *file, struct stat64 *st, uint64_t folderid);

int mss_bfsrecurse(struct sync_ctx *c, char *path, int size, void *ent, uint64_t folderid, int *first, int depth)
{
    struct stat64 st;
    char sig[36];
    struct sync_limit_event ev;
    struct dirent64 *d;
    uint64_t id;
    void *res;
    void *nores;
    uint64_t flags;
    int changed;
    DIR *dir;
    char *pathend;
    char *relpath;
    int room;
    int sigdone;
    unsigned count;
    uint64_t files;
    uint64_t items;
    uint64_t dirsize;
    int rc;
    int subfolders;
    int type;
    int len;
    int r;
    char *p;

    do {
        nores = 0;
    } while (0);
    res = nores;
    flags = 0;
    changed = 1;
    sigdone = 0;
    count = 0;
    files = 0;
    items = 0;
    dirsize = 0;
    rc = 0;
    len = strlen(path);
    pathend = path + len;
    relpath = path + strlen(c->mountpath);
    room = size - len;
    if (sync_thread_is_cancelled(c->thread))
        return 0x85;
    if (verbose > 2)
        MME_LOG(5, "_mss_bfsrecurse_sync_dir_1", 990, 3, "Attemping first pass sync add on media store %llu \"%s\"", c->msid, path);
    folder_sync_event_started(c->msid, 1, folderid);
    dir = opendir(path);
    if (dir == 0) {
        MME_LOG(2, "_mss_bfsrecurse_sync_dir_1", 1007, 0, "Failed to open directory '%s': %s (%d).", path, strerror(errno), errno);
        rc = 2;
        if (device_mountpath_valid(c->mountpath) == -1) {
            MME_LOG(2, "_mss_bfsrecurse_sync_dir_1", 1014, 0, "Mountpath \"%s\" no longer valid.", c->mountpath);
            rc |= 0x80;
        }
        goto out;
    }
    r = dircntl(dir, D_GETFLAG);
    if (r == -1) {
        if (verbose > 0)
            MME_LOG(3, "_mss_bfsrecurse_sync_dir_1", 1022, 1, "Could not request stat information in dirent %s.  %s", path, strerror(errno));
    } else if (dircntl(dir, D_SETFLAG, r | D_FLAG_STAT) == -1 && verbose > 0)
        MME_LOG(3, "_mss_bfsrecurse_sync_dir_1", 1025, 1, "Could not request stat information for dir %s. (%s)", path, strerror(errno));
    if (!THREAD(c)->pad1f69) {
        if (sync_get_dir_signature(path, dir, sig, 0, 0, &dirsize, 0) == -1) {
            MME_LOG(2, "_mss_bfsrecurse_sync_dir_1", 1038, 0, "Could not get folder signature for %s", path);
            goto out;
        }
        sigdone = 1;
        closedir(dir);
        dir = opendir(path);
        if (dir == 0) {
            MME_LOG(1, "_mss_bfsrecurse_sync_dir_1", 1045, 0, "failed to opendir %s.  %s", path, strerror(errno));
            rc = 2;
            if (device_mountpath_valid(c->mountpath) == -1) {
                MME_LOG(2, "_mss_bfsrecurse_sync_dir_1", 1048, 0, "Mountpath \"%s\" no longer valid.", c->mountpath);
                rc |= 0x80;
            }
            goto out;
        }
        r = dircntl(dir, D_GETFLAG);
        if (r == -1) {
            if (verbose > 0)
                MME_LOG(3, "_mss_bfsrecurse_sync_dir_1", 1055, 1, "Could not request stat information in dirent %s.  %s", path, strerror(errno));
        } else if (dircntl(dir, D_SETFLAG, r | D_FLAG_STAT) == -1 && verbose > 0)
            MME_LOG(3, "_mss_bfsrecurse_sync_dir_1", 1058, 1, "Could not request stat information for dir %s. (%s)", path, strerror(errno));
        r = sync_has_folder_changed(c->db, folderid, sig);
        if (r == 0)
            changed = 0;
        else if (r != 1) {
            MME_LOG(2, "_mss_bfsrecurse_sync_dir_1", 1068, 0, "Could not determine if the folder changed: %s", path);
            goto out;
        } else
            changed = 1;
    }
    if (changed) {
        ((struct pass1_mss *)c->mss)->getcaps(c->db, c->msid, &flags);
        while ((d = readdir64(dir)) != 0) {
            id = sync_get_prioritized_folderid(c->msid, depth);
            if (id) {
                rc = sync_priority_folder(c, id, size, folderid, ent, first, depth);
                if (rc & 0x80)
                    goto out;
            }
            if (++count > sync_max_dir_entries) {
                ev.type = 8;
                ev.msid = c->msid;
                ev.status = THREAD(c)->status;
                ev.max = folderid;
                ntfy_add_event(0, 2, 23, &ev, 24);
                *pathend = 0;
                MME_VLOG(1, 5, "_mss_bfsrecurse_sync_dir_1", 1114, 2, "Folder \"%s\" has too many items; limit of %u reached.", path, sync_max_dir_entries - 2);
                break;
            }
            if (sync_skip_file(d->d_name)) {
                if (verbose > 3)
                    MME_LOG(5, "_mss_bfsrecurse_sync_dir_1", 1122, 4, "SKIPPING (file mask) \"%s\".", d->d_name);
                continue;
            }
            strncpy(pathend, d->d_name, room);
            if (sync_stat(path, d, &st) == 0) {
                if (S_ISDIR(st.st_mode)) {
                    strcat(pathend, "/");
                    if (verbose > 3)
                        MME_LOG(5, "_mss_bfsrecurse_sync_dir_1", 1165, 4, "found directory \"%s\".", path);
                    if ((flags & 0x60) && !(st.st_mode & 1)) {
                        if (verbose > 2)
                            MME_LOG(5, "_mss_bfsrecurse_sync_dir_1", 1182, 3, "Folder is a MEDIAFS playlist %s", d->d_name);
                        rc = _mss_bfsrecurse_sync_playlists(c, path, d->d_name, &st, folderid);
                        if (rc)
                            MME_LOG(2, "_mss_bfsrecurse_sync_dir_1", 1188, 0, "mediafs playlist sync failure");
                    } else if (depth + 1 >= sync_max_depth) {
                        if (verbose > 2)
                            MME_LOG(5, "_mss_bfsrecurse_sync_dir_1", 1194, 3, "Skipping folder %s because it would recurse too deep", d->d_name);
                    } else {
                        struct sql_arg a0, a1;

                        if (!THREAD(c)->pad1f69) {
                            a0.idx = 1;
                            a0.type = 3;
                            a0.len = strlen(relpath);
                            a0.data = relpath;
                            a1.idx = 2;
                            a1.type = 1;
                            a1.len = 8;
                            a1.data = c;
                            if (sql_exec(c->db, 7, "SELECT folderid  FROM folders WHERE basepath=?1   AND msid=?2 LIMIT 1;", &a0, 2, &res) == -1) {
                                rc = 6;
                                goto out;
                            }
                            if (qdb_rows(res) == 1) {
                                items++;
                                if ((items & 3) == 0 && sync_thread_is_cancelled(c->thread)) {
                                    rc = 0x85;
                                    goto out;
                                }
                                continue;
                            }
                            qdb_freeresult(res);
                            res = 0;
                        }
                        if ((unsigned)THREAD(c)->lib_entries < (unsigned)THREAD(c)->max_lib_entries) {
                            if (mmpl_mk_folder(c->db, c->msid, d->d_name, folderid, relpath, &st) == 0) {
                                MME_LOG(2, "_mss_bfsrecurse_sync_dir_1", 1248, 0, "Unable to add folder \"%s\" on media store %llu", relpath, c->msid);
                                rc = 6;
                                goto out;
                            }
                            items++;
                        } else {
                            if (THREAD(c)->lib_entries == THREAD(c)->max_lib_entries) {
                                struct sync_limit_event lev;

                                lev.type = 7;
                                lev.msid = c->msid;
                                lev.status = THREAD(c)->status;
                                lev.max = THREAD(c)->max_lib_entries;
                                ntfy_add_event(0, 2, 23, &lev, 24);
                                THREAD(c)->lib_entries++;
                            }
                            if (verbose > 5)
                                MME_LOG(5, "_mss_bfsrecurse_sync_dir_1", 1278, 6, "Folder \"%s\" not added to database beause library table limit reached.", d->d_name);
                        }
                        if ((items & 3) == 0 && sync_thread_is_cancelled(c->thread)) {
                            rc = 0x85;
                            goto out;
                        }
                    }
                } else if (S_ISREG(st.st_mode)) {
                    switch (how_process_file(d->d_name, &type)) {
                    case 0:
                    case 1:
                        break;
                    case 2:
                        rc = mss_bfsrecurse_sync_file_1(c, path, d->d_name, &st, type, folderid, first);
                        if (rc & 0x80) {
                            MME_LOG(2, "_mss_bfsrecurse_sync_dir_1", 1317, 0, "msid=%lld, sync file failed: %s STOPPING", c->msid, d->d_name);
                            goto out;
                        }
                        if (rc) {
                            MME_LOG(2, "_mss_bfsrecurse_sync_dir_1", 1323, 0, "msid=%lld, sync file failed: %s CONTINUE", c->msid, d->d_name);
                            rc = 0;
                        } else
                            files++;
                        break;
                    case 3:
                        rc = _mss_bfsrecurse_sync_playlists(c, path, d->d_name, &st, folderid);
                        if (rc & 0x80) {
                            MME_LOG(2, "_mss_bfsrecurse_sync_dir_1", 1340, 0, "msid=%lld, sync file failed: %s STOPPING", c->msid, d->d_name);
                            goto out;
                        }
                        if (rc) {
                            MME_LOG(2, "_mss_bfsrecurse_sync_dir_1", 1346, 0, "msid=%lld, sync playlist failed: %s CONTINUE", c->msid, d->d_name);
                            rc = 0;
                        }
                        break;
                    }
                }
            } else if (errno == ENOENT) {
                MME_LOG(2, "_mss_bfsrecurse_sync_dir_1", 1358, 0, "Failed to access file \"%s\".", path);
                p = alloca(4000);
                if (p == 0) {
                    MME_LOG(1, "_mss_bfsrecurse_sync_dir_1", 1370, 0, "Out of stack space; cannot check folder validity.");
                    rc = 6;
                    goto out;
                }
                if (mmpl_ms_folder_path_get(c->db, c->msid, p, folderid) == -1) {
                    MME_LOG(2, "_mss_bfsrecurse_sync_dir_1", 1378, 0, "No path found for folder with ID %llu.", folderid);
                    rc = 6;
                    goto out;
                }
                {
                    struct stat64 fst;

                    if (stat64(p, &fst) != 0 && errno == ENOENT) {
                        MME_LOG(2, "_mss_bfsrecurse_sync_dir_1", 1394, 0, "Failed to access folder \"%s\".", p);
                        rc = 2;
                        if (device_mountpath_valid(c->mountpath) == -1) {
                            MME_LOG(2, "_mss_bfsrecurse_sync_dir_1", 1402, 0, "Mountpath \"%s\" no longer valid.", c->mountpath);
                            rc |= 0x80;
                        }
                        goto out;
                    }
                }
            } else
                MME_LOG(2, "_mss_bfsrecurse_sync_dir_1", 1408, 0, "msid=%lld, stat failed on '%s'", c->msid, path);
        }
        if (!sigdone) {
            *pathend = 0;
            closedir(dir);
            dir = opendir(path);
            if (dir == 0) {
                MME_LOG(1, "_mss_bfsrecurse_sync_dir_1", 1422, 0, "failed to opendir %s.  %s", path, strerror(errno));
                rc = 2;
                if (device_mountpath_valid(c->mountpath) == -1) {
                    MME_LOG(2, "_mss_bfsrecurse_sync_dir_1", 1425, 0, "Mountpath \"%s\" no longer valid.", c->mountpath);
                    rc |= 0x80;
                }
                goto out;
            }
            r = dircntl(dir, D_GETFLAG);
            if (r == -1) {
                if (verbose > 0)
                    MME_LOG(3, "_mss_bfsrecurse_sync_dir_1", 1432, 1, "Could not request stat information in dirent %s.  %s", path, strerror(errno));
            } else if (dircntl(dir, D_SETFLAG, r | D_FLAG_STAT) == -1 && verbose > 0)
                MME_LOG(3, "_mss_bfsrecurse_sync_dir_1", 1435, 1, "Could not request stat information for dir %s. (%s)", path, strerror(errno));
            if (sync_get_dir_signature(path, dir, sig, 0, 0, &dirsize, 0) == -1) {
                MME_LOG(2, "_mss_bfsrecurse_sync_dir_1", 1441, 0, "Could not get folder signature for %s", path);
                goto out;
            }
        }
        if (sync_update_folder_pass1((void *)THREAD(c)->status, folderid, sig, c->msid, files, items, dirsize) == -1) {
            rc = 0x86;
            goto out;
        }
    } else {
        if (sync_set_synced_folder_pass1((void *)THREAD(c)->status, folderid, c->msid) == -1) {
            rc = 0x86;
            goto out;
        }
        id = sync_get_prioritized_folderid(c->msid, depth);
        if (id) {
            rc = sync_priority_folder(c, id, size, folderid, ent, first, depth);
            if (rc & 0x80)
                goto out;
        }
    }
    if (THREAD(c)->flags & 0x4000) {
        struct sql_arg args[3];
        uint64_t limit = 0x100;
        uint64_t offset = 0;
        uint64_t sub;
        int n;
        int i;

        subfolders = 0;
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &folderid;
        args[1].idx = 2;
        args[1].type = 1;
        args[1].len = 8;
        args[1].data = &limit;
        args[2].idx = 3;
        args[2].type = 1;
        args[2].len = 8;
        args[2].data = &offset;
        do {
            if (sql_exec(c->db, 8, "SELECT folderid,foldername  FROM folders WHERE parentid=?1 LIMIT ?2 OFFSET ?3;", args, 3, &res) == -1) {
                rc = 6;
                goto out;
            }
            n = qdb_rows(res);
            for (i = 0; i < n; i++) {
                sub = *(uint64_t *)qdb_cell(res, i, 0);
                snprintf(pathend, room, "%s/", (char *)qdb_cell(res, i, 1));
                rc = mss_bfsrecurse(c, path, size, ent, sub, first, depth + 1);
                if (rc & 0x80)
                    break;
                if (rc == 0)
                    subfolders++;
            }
            qdb_freeresult(res);
            res = nores;
            if (rc & 0x80)
                goto out;
            offset += n;
        } while (n == 0x100);
        sync_set_complete_pass1((void *)THREAD(c)->status, folderid, c->msid, subfolders);
    } else if (verbose > 2)
        MME_LOG(5, "_mss_bfsrecurse_sync_dir_1", 1540, 3, "Synchronization request is not recursive.");
    rc = 0;
out:
    if (res)
        qdb_freeresult(res);
    if (dir)
        closedir(dir);
    if (pathend)
        *pathend = 0;
    return rc;
}
