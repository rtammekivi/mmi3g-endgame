#include "mmeint.h"
#include "sync.h"

struct plss_plugin {
    const char *name;
    int pad4[4];
    int (*sync)(struct sync_ctx *c, uint64_t plid);
};

struct playlists_thread {
    char pad[0x1f5c];
    unsigned status;
};

struct playlists_event {
    uint64_t msid;
    uint64_t count;
    uint64_t zero;
    unsigned status;
    int type;
    uint64_t time;
    char pad[48];
};

int playlists_sync(struct sync_ctx *c, uint64_t id, char ms) __asm__("FUN_08170800");
struct plss_plugin *getPlssPlugin(void *db, void *ops, uint64_t msid, int a, uint64_t plid);

extern const char s_media_store[] __asm__("s_08200810");
extern const char s_folder[] __asm__("s_0820081c");
extern const char s_null[] __asm__("s_082005c4");

int playlists_sync(struct sync_ctx *c, uint64_t id, char ms)
{
    struct sql_arg args[3];
    struct sql_arg uargs[3];
    struct playlists_event ev;
    void *res = 0;
    uint64_t plid;
    uint64_t now = 0;
    int i;
    int rc = 6;
    int e;
    int n;
    char *err;
    struct plss_plugin *p;
    struct sql_arg *a;
    struct sql_arg *b;

    if (id == 0) {
        MME_LOG(2, "playlists_sync", 385, 0, "Unable to sync playlists in entity with ID 0.");
        return 6;
    }
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &id;
    a = &args[1];
    a->idx = 2;
    a->type = 1;
    a->value = mmpl_get_time_now();
    a->len = 8;
    a->data = &a->value;
    b = &args[2];
    b->idx = 3;
    b->type = 1;
    b->value = 100;
    b->len = 8;
    b->data = &b->value;
    while (!sync_thread_is_cancelled(c->thread)) {
        if (ms)
            e = sql_exec(c->db, 0x122, "SELECT plid  FROM playlists WHERE msid=?1   AND accurate=0   AND last_sync<?2 LIMIT ?3", args, 3, &res);
        else
            e = sql_exec(c->db, 0x123, "SELECT plid  FROM playlists WHERE folderid=?1   AND accurate=0   AND last_sync<?2 LIMIT ?3", args, 3, &res);
        if (e == -1) {
            do {
                err = qdb_geterrmsg(*(void **)c->db);
                mme_log(171, "playlists_sync", 421, 0, "Unable to get playlists for %s %llu: (qdb error: %s)", ms ? s_media_store : s_folder, id, err ? err : s_null);
            } while (0);
            goto out;
        }
        n = qdb_rows(res);
        for (i = 0; i < n; i++) {
            if (sync_thread_is_cancelled(c->thread)) {
                rc = 0x85;
                break;
            }
            plid = *(uint64_t *)qdb_cell(res, i, 0);
            MME_VLOG(2, 5, "playlists_sync", 436, 3, "Syncing playlist plid=%llu on msid=%llu.", plid, c->msid);
            p = getPlssPlugin(c->db, c->mss, c->msid, (int)c->storagetype, plid);
            if (p == NULL) {
                MME_LOG(2, "playlists_sync", 441, 0, "No suitable PLSS found for playlist %llu.", plid);
                break;
            }
            rc = p->sync(c, plid);
            if (rc != 0) {
                if (rc & 0x80)
                    break;
                continue;
            }
            uargs[0].idx = 1;
            uargs[0].type = 1;
            uargs[0].len = 8;
            uargs[0].data = &plid;
            now = mmpl_get_time_now();
            uargs[1].idx = 2;
            uargs[1].type = 1;
            uargs[1].len = 8;
            uargs[1].data = &now;
            uargs[2].idx = 3;
            uargs[2].type = 1;
            uargs[2].value = 1;
            uargs[2].len = 8;
            uargs[2].data = &uargs[2].value;
            e = sql_exec(c->db, 0x121, "UPDATE playlists   SET accurate=?3,       last_sync=?2 WHERE plid=?1;", uargs, 3, 0);
            if (e == -1) {
                do {
                    err = qdb_geterrmsg(*(void **)c->db);
                    mme_log(171, "playlists_sync", 465, 0, "Could not set accurate,last_sync for plid %llu (qdb error: %s)", plid, err ? err : s_null);
                } while (0);
                rc = 6;
                break;
            }
        }
        if (rc & 0x80)
            goto out;
        if (n != 0) {
            ev.status = ((struct playlists_thread *)c->thread)->status;
            ev.type = 4;
            ev.msid = c->msid;
            ev.zero = 0;
            ev.count = n;
            ev.time = now;
            ntfy_add_event(0, 2, 15, &ev, 88);
        }
        if (e < 0)
            goto out;
        if (n != 100) {
            rc = 0;
            goto out;
        }
        qdb_freeresult(res);
        res = 0;
    }
    rc = 0x85;
out:
    if (res)
        qdb_freeresult(res);
    return rc;
}
