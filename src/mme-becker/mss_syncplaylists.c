#include "mmeint.h"

struct sync_thread {
    char pad[16];
    uint64_t start;
    char pad18[0x1f60 - 24];
    unsigned flags;
};

struct mss_ops {
    char pad[32];
    int (*get_flags)(void *db, uint64_t msid, uint64_t *flags);
};

int playlists_check_accurate(struct sync_ctx *c, uint64_t id, char ms) __asm__("FUN_08170200");
int playlists_sync(struct sync_ctx *c, uint64_t id, char ms) __asm__("FUN_08170800");
int plss_inaccuratize_playlists(void *db, uint64_t msid, char ms, uint64_t id);
int mmpl_folders_set_synced(void *db, uint64_t folderid, int synced, int recursive, uint64_t stamp);
uint64_t qdb_rowchanges(void *hdl, void *res);

extern const char s_media_store[] __asm__("s_08200810");
extern const char s_folder[] __asm__("s_0820081c");

int mss_syncplaylists(struct sync_ctx *c, uint64_t folderid)
{
    struct sql_arg args[4];
    uint64_t flags;
    uint64_t offset;
    void *res;
    int done;
    void **pres;
    uint64_t id = 0;
    char ms = 1;
    int rc;
    int n;
    int i;
    unsigned count;
    int fsel = 0x125;
    const char *fn = "mss_syncplaylists";
    int line = 640;
    int one = 1;
    void *z = 0;
    int (*exec)(void *, int, const char *, struct sql_arg *, int, void *) = sql_exec;
    const char *sel;
    int fupd = 0x124;
    const char *upd;

    flags = 0;
    if (sync_thread_is_cancelled(c->thread))
        goto cancel;
    if (folderid == 0)
        id = c->msid;
    else {
        id = folderid;
        ms = 0;
    }
    MME_VLOG(2, 5, "mss_syncplaylists", 530, 3, "Attemping third pass sync on %s %llu.", ms ? s_media_store : s_folder, id);
    sel = "SELECT folderid  FROM folders WHERE parentid=?1 LIMIT ?2 OFFSET ?3;";
    upd = "UPDATE folders   SET synced=(synced|?4) WHERE folderid IN   (SELECT folderid      FROM folders     WHERE parentid=?1     LIMIT ?2    OFFSET ?3);";
    ((struct mss_ops *)c->mss)->get_flags(c->db, c->msid, &flags);
    if ((flags & 0x60) && (rc = playlists_check_accurate(c, id, ms)) != 0)
        return rc;
    plss_inaccuratize_playlists(c->db, c->msid, ms, id);
    if ((rc = playlists_sync(c, id, ms)) != 0)
        return rc;
    if (ms && mmpl_folders_set_synced(c->db, id, 1, 4, ((struct sync_thread *)c->thread)->start) < 0) {
    fail:
        return 6;
    }
    if (0) {
    out:
        qdb_freeresult(res);
        return rc;
    }
    if (!ms && (((struct sync_thread *)c->thread)->flags & 0x4000)) {
        res = 0;
        done = 0;
        offset = 0;
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &folderid;
        args[2].idx = 3;
        args[2].type = 1;
        args[2].len = 8;
        args[2].data = &offset;
        args[3].idx = 4;
        args[3].type = 1;
        args[3].value = 4;
        args[3].len = 8;
        args[3].data = &args[3].value;
        pres = &res;
        do {
            if (sync_thread_is_cancelled(c->thread)) {
            cancel:
                return 0x85;
            }
            args[1].idx = 2;
            args[1].type = 1;
            args[1].value = 0x400;
            args[1].len = 8;
            args[1].data = &args[1].value;
            if (sql_exec(c->db, fsel, sel, args, 3, pres) == -1)
                goto fail;
            n = qdb_rows(*pres);
            if (n == 0)
                done = one;
            count = 0;
            for (i = 0; i < n; i++) {
                rc = mss_syncplaylists(c, *(uint64_t *)qdb_cell(res, i, 0));
                if (rc & 0x80)
                    goto out;
                count++;
            }
            if (count) {
                args[1].idx = 2;
                args[1].type = 1;
                args[1].value = count;
                args[1].len = 8;
                args[1].data = &args[1].value;
                if (exec(c->db, fupd, upd, args, 4, 0) == -1) {
                    rc = 0x86;
                    done = 1;
                } else if ((n = qdb_rowchanges(*(void **)c->db, 0)) != count) {
                    MME_LOG(2, fn, line, 0, "Did not mark enough folders under %llu as synced.", folderid);
                    rc = 0x86;
                    done = 1;
                }
            }
            qdb_freeresult(*pres);
            *pres = z;
            offset += n;
        } while (!done);
    }
    return rc;
}
