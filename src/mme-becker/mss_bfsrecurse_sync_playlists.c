#define _LARGEFILE64_SOURCE 1
#include <sys/stat.h>
#include <dirent.h>
#include "sync.h"

#define THREAD(c) ((struct sync_thread *)(c)->thread)

struct pl_mss {
    char pad[32];
    int (*getcaps)(void *db, uint64_t msid, uint64_t *caps);
};

int sync_get_dir_signature(const char *dirpath, DIR *dir, char *sig, uint64_t *nfiles_out, uint64_t *ndirs_out, uint64_t *size_out, unsigned char flags);
int _mss_bfsrecurse_sync_playlists(struct sync_ctx *c, const char *path, const char *file, struct stat64 *st, uint64_t folderid) __asm__("_mss_bfsrecurse_sync_playlists");

int _mss_bfsrecurse_sync_playlists(struct sync_ctx *c, const char *path, const char *file, struct stat64 *st, uint64_t folderid)
{
    char sig[36];
    struct sql_arg args[8];
    int rc = 0;
    void *res = 0;
    uint64_t plid = 0;
    int changed = 0;
    uint64_t caps = 0;
    char *name;
    char *ext;
    DIR *dir;
    int n;

    if (sync_thread_is_cancelled(c->thread))
        return 0x85;
    MME_VLOG(2, 5, "_mss_bfsrecurse_sync_playlists", 81, 3, "path=%s", path);
    if (THREAD(c)->pad1f69 == 0) {
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = c;
        args[1].idx = 2;
        args[1].type = 1;
        args[1].len = 8;
        args[1].data = &folderid;
        n = 3;
        args[2].idx = n;
        args[2].type = n;
        args[2].len = strlen(file);
        args[2].data = (void *)file;
        if (sql_exec(c->db, 0x11a, "SELECT plid, size, date_modified, accurate  FROM playlists WHERE msid=?1   AND folderid=?2   AND filename=?3 LIMIT 1;", args, n, &res) == -1)
            goto fail;
        if ((n = qdb_rows(res)) == 1) {
            plid = *(uint64_t *)qdb_cell(res, 0, 0);
            if (*(uint64_t *)qdb_cell(res, 0, 3) == 0)
                changed = 1;
            else if (st->st_size != *(uint64_t *)qdb_cell(res, 0, 1))
                changed = 1;
            else if ((uint64_t)st->st_mtime != *(uint64_t *)qdb_cell(res, 0, 2))
                changed = 1;
            qdb_freeresult(res);
            res = 0;
            if (changed) {
                args[0].idx = 1;
                args[0].type = 1;
                args[0].len = 8;
                args[0].data = &plid;
                args[1].idx = 2;
                args[1].type = 1;
                args[1].value = st->st_size;
                args[1].len = 8;
                args[1].data = &args[1].value;
                args[2].idx = 3;
                args[2].type = 1;
                args[2].value = (uint64_t)st->st_mtime;
                args[2].len = 8;
                args[2].data = &args[2].value;
                args[3].idx = 4;
                args[3].type = 1;
                args[3].value = mmpl_get_time_now();
                args[3].len = 8;
                args[3].data = &args[3].value;
                if (sql_exec(c->db, 0x11b, "UPDATE playlists   SET size=?2, date_modified=?3, last_sync=?4, accurate=0 WHERE plid=?1;", args, 4, 0) == -1) {
                    rc = 6;
                    goto out;
                }
            }
            rc = 0;
            goto out;
        }
        qdb_freeresult(res);
        res = 0;
    }
    name = strdup(file);
    if (name != NULL && (ext = mme_util_getextension(name)) != NULL)
        ext[-1] = 0;
    strcpy(sig, "0");
    ((struct pl_mss *)c->mss)->getcaps(c->db, c->msid, &caps);
    if (caps & 0x40 || caps & 0x20) {
        if ((dir = opendir(path)) != NULL) {
            sync_get_dir_signature(path, dir, sig, 0, 0, 0, 1);
            closedir(dir);
        } else
            MME_VLOG(5, 5, "_mss_bfsrecurse_sync_playlists", 171, 6, "opendir() failed");
    }
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = c;
    args[1].idx = 2;
    args[1].type = 3;
    args[1].len = strlen(name ? name : file);
    args[1].data = name ? name : (char *)file;
    args[2].idx = 3;
    args[2].type = 3;
    args[2].len = strlen(file);
    args[2].data = (void *)file;
    args[3].idx = 4;
    args[3].type = 1;
    args[3].len = 8;
    args[3].data = &folderid;
    args[4].idx = 5;
    args[4].type = 1;
    args[4].value = st->st_size;
    args[4].len = 8;
    args[4].data = &args[4].value;
    args[5].idx = 6;
    args[5].type = 1;
    args[5].value = (uint64_t)st->st_mtime;
    args[5].len = 8;
    args[5].data = &args[5].value;
    args[6].idx = 7;
    args[6].type = 3;
    args[6].len = strlen(sig);
    args[6].data = sig;
    args[7].idx = 8;
    args[7].type = 1;
    args[7].value = mmpl_get_time_now();
    args[7].len = 8;
    args[7].data = &args[7].value;
    rc = sql_exec(c->db, 0x11c, "INSERT INTO playlists(ownership, msid, name, filename,  folderid, size, date_modified, signature, last_sync) VALUES(1, ?1, ?2, ?3, ?4, ?5, ?6, ?7, ?8);", args, 8, 0);
    if (name != NULL)
        free(name);
    if (rc != -1) {
        rc = 0;
        goto out;
    }
fail:
    rc = 6;
out:
    if (res != NULL)
        qdb_freeresult(res);
    return rc;
}
