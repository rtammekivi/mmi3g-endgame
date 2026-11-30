#include <dirent.h>
#include "sync.h"

struct mmpl_db {
    void *hdl;
};

int sync_get_dir_signature(const char *dirpath, DIR *dir, char *sig, uint64_t *nfiles_out, uint64_t *ndirs_out, uint64_t *size_out, unsigned char flags);
int playlists_check_accurate(struct sync_ctx *c, uint64_t id, char ms) __asm__("FUN_08170200");

int playlists_check_accurate(struct sync_ctx *c, uint64_t id, char ms)
{
    struct sql_arg args[3];
    char sig[36];
    void *res2 = 0;
    void *res = 0;
    unsigned offset = 0;
    char *mountpath;
    int done = 0;
    void *hdl = ((struct mmpl_db *)c->db)->hdl;
    int rc = 6;
    int limit = 100;
    int n;
    uint64_t plid;
    char *signature;
    char *err;
    int i;
    int e;
    char *filename;
    char *basepath;
    char *path;
    DIR *dir;
    int len;
    struct sql_arg *a;
    struct sql_arg *b;
    uint64_t *z;

    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = c;
    if (sql_exec(c->db, 0x11d, "SELECT mountpath  FROM mediastores WHERE msid=?1 LIMIT 1;", args, 1, &res) == -1) {
        do {
            err = qdb_geterrmsg(hdl);
            mme_log(171, "playlists_check_accurate", 239, 0, "Unable to get mountpath for media store ID %llu: (qdb error: %s)", c->msid, err ? err : "null");
        } while (0);
        return 6;
    }
    if (qdb_rows(res) == 0) {
        qdb_freeresult(res);
        MME_VLOG(-1, 3, "playlists_check_accurate", 244, 0, "No media store entry found for ID %llu.", c->msid);
        return 6;
    }
    mountpath = qdb_cell(res, 0, 0);
    a = &args[1];
    do {
        if (sync_thread_is_cancelled(c->thread)) {
            rc = 0x85;
            goto out;
        }
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &id;
args[1].idx = 2; a->type = 1; a->value = limit; a->len = 8; a->data = &args[1].value; b = &args[2]; args[2].idx = 3; b->type = 1; b->value = offset; b->len = 8; b->data = &args[2].value;
        if (ms)
            e = sql_exec(c->db, 0x11e, "SELECT playlists.plid,       playlists.filename,       playlists.signature,       folders.basepath  FROM playlists,folders WHERE playlists.folderid=folders.folderid   AND folders.msid=?1 ORDER BY playlists.plid LIMIT ?2 OFFSET ?3", args, 3, &res2);
        else
            e = sql_exec(c->db, 0x11f, "SELECT playlists.plid,       playlists.filename,       playlists.signature,       folders.basepath  FROM playlists,folders WHERE playlists.folderid=folders.folderid   AND folders.folderid=?1 ORDER BY playlists.plid LIMIT ?2 OFFSET ?3", args, 3, &res2);
        if (e == -1) {
            do {
                err = qdb_geterrmsg(hdl);
                mme_log(171, "playlists_check_accurate", 288, 0, "Unable to get playlists for accuracy check for %s %llu: (qdb error: %s)", ms ? "media store" : "folder", id, err ? err : "null");
            } while (0);
            goto out;
        }
        n = qdb_rows(res2);
        for (i = 0; i < n; i++) {
            plid = *(uint64_t *)qdb_cell(res2, i, 0);
            filename = qdb_cell(res2, i, 1);
            signature = qdb_cell(res2, i, 2);
            basepath = qdb_cell(res2, i, 3);
            len = strlen(mountpath) + strlen(basepath) + strlen(filename) + 1;
            path = malloc(len);
            sprintf(path, "%s%s%s", mountpath, basepath, filename);
            MME_VLOG(3, 5, "playlists_check_accurate", 305, 4, "Checking accuracy of playlist \"%s\".", path);
            if ((dir = opendir(path)) == NULL) {
                MME_VLOG(2, 3, "playlists_check_accurate", 313, 3, "Unable to open directory \"%s\": %s (%d).", path, strerror(errno), errno);
                free(path);
                continue;
            }
            e = sync_get_dir_signature(path, dir, sig, 0, z = 0, z, 1);
            closedir(dir);
            z = (uint64_t *)dir;
            if (path)
                free(path);
            if (strcmp(sig, signature) != 0) {
                args[0].idx = 1;
                args[0].type = 1;
                args[0].len = 8;
                args[0].data = &id;
                e = sql_exec(c->db, 0x120, "UPDATE playlists   SET accurate=0 WHERE plid=?1;", args, 1, 0);
                if (e == -1) {
                    do {
                        err = qdb_geterrmsg(hdl);
                        mme_log(171, "playlists_check_accurate", 339, 0, "Could not set accurate to 0 for plid %llu: (qdb error: %s)", plid, err ? err : "null");
                    } while (0);
                    break;
                }
            }
        }
        qdb_freeresult(res2);
        res2 = 0;
        if (e < 0 || n < limit) {
            done = 1;
            rc = 0;
        } else
            offset += limit;
    } while (!done);
out:
    if (res2)
        qdb_freeresult(res2);
    if (res)
        qdb_freeresult(res);
    return rc;
}

__asm__(".global s_08200810\n\t.set s_08200810, .LC8");
__asm__(".global s_0820081c\n\t.set s_0820081c, .LC9");
__asm__(".global s_082005c4\n\t.set s_082005c4, .LC3");
