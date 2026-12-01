#include "sync.h"

#define THREAD(c) ((struct sync_thread *)(c)->thread)

extern unsigned option_sync_buffer;

int folder_sync_event_started(uint64_t msid, int type, uint64_t folderid);
uint64_t sync_get_prioritized_folderid(uint64_t msid, int depth);
int sync_set_synced_folder_pass2(int status, uint64_t folderid, int count, uint64_t msid);
int sync_set_complete_pass2(int status, uint64_t folderid, int count, uint64_t msid);
int mss_bfsrecurse_sync_file_2(struct sync_ctx *c, const char *path, uint64_t fid) __asm__("FUN_0816fa40");

int mss_bfs_sync_pass2(struct sync_ctx *c, uint64_t folderid, int depth)
{
    struct sql_arg args[5];
    uint64_t now;
    void *res = 0;
    uint64_t offset;
    int nsynced = 0;
    int done = 0;
    uint64_t limit = option_sync_buffer;
    int rc = 0;
    int nfolders;
    uint64_t prio;
    uint64_t fid;
    unsigned n, i;

    {
        register int k __asm__("r13");
        __asm__("" : "=r"(k));
        __asm__("" : : "r"(k));
    }
    MME_VLOG(2, 5, "mss_bfs_sync_pass2", 1757, 3, "Attemping second pass sync on media store %llu, folder %llu.", c->msid, folderid);
    if (sync_thread_is_cancelled(c->thread))
        return 0x85;
    folder_sync_event_started(c->msid, 2, folderid);
    now = mmpl_get_time_now();
    args[0].idx = 1;
    args[0].type = 3;
    args[0].len = strlen(c->mountpath);
    args[0].data = (void *)c->mountpath;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &folderid;
    args[2].idx = 3;
    args[2].type = 1;
    args[2].len = 8;
    args[2].data = c;
    args[3].idx = 4;
    args[3].type = 1;
    args[3].len = 8;
    args[3].data = &now;
    args[4].idx = 5;
    args[4].type = 1;
    args[4].len = 8;
    args[4].data = &limit;
    while (!done) {
        prio = sync_get_prioritized_folderid(c->msid, depth);
        if (prio != 0) {
            MME_VLOG(2, 5, "mss_bfs_sync_pass2", 1780, 3, "Requested priority folder ID %llu (current %llu).", prio, folderid);
            rc = mss_bfs_sync_pass2(c, prio, depth + 1);
            if (rc & 0x80)
                return rc;
        }
        if (sync_thread_is_cancelled(c->thread))
            return 0x85;
        if (device_mountpath_valid(c->mountpath) == -1)
            return 0x82;
        if (sql_exec(c->db, 0x108, "SELECT fid,       ?1 || (SELECT basepath                  FROM folders                 WHERE folderid=?2) || filename    AS filename  FROM library WHERE msid=?3   AND accurate=0   AND folderid=?2   AND last_sync<?4 LIMIT ?5;", args, 5, &res) == -1) {
            rc = 6;
            goto out;
        }
        n = qdb_rows(res);
        if (n < limit)
            done = 1;
        for (i = 0; i < n; i++) {
            fid = *(uint64_t *)qdb_cell(res, i, 0);
            rc = mss_bfsrecurse_sync_file_2(c, qdb_cell(res, i, 1), fid);
            if (rc & 0x80) {
                MME_LOG(2, "mss_bfs_sync_pass2", 1824, 0, "msid=%lld, sync file failed STOPPING", c->msid);
                goto out;
            }
            if (rc)
                MME_LOG(2, "mss_bfs_sync_pass2", 1827, 0, "msid=%lld, sync file failed CONTINUE", c->msid);
            else
                nsynced++;
        }
        qdb_freeresult(res);
        res = 0;
        if (!done)
            sync_merge(1);
    }
    if (sync_set_synced_folder_pass2(THREAD(c)->status, folderid, nsynced, c->msid) == -1) {
        rc = 6;
        goto out;
    }
    if (THREAD(c)->flags & 0x4000) {
        offset = 0;
        nfolders = 0;
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = c;
        args[1].idx = 2;
        args[1].type = 1;
        args[1].len = 8;
        args[1].data = &folderid;
        args[2].idx = 3;
        args[2].type = 1;
        args[2].value = 0x400;
        args[2].len = 8;
        args[2].data = &args[2].value;
        args[3].idx = 4;
        args[3].type = 1;
        args[3].len = 8;
        args[3].data = &offset;
        do {
            if (sync_thread_is_cancelled(c->thread))
                return 0x85;
            if (sql_exec(c->db, 0x109, "SELECT folderid  FROM folders  WHERE msid=?1   AND parentid=?2 LIMIT ?3 OFFSET ?4;", args, 4, &res) == -1) {
                rc = 6;
                goto out;
            }
            n = qdb_rows(res);
            for (i = 0; i < n; i++) {
                rc = mss_bfs_sync_pass2(c, *(uint64_t *)qdb_cell(res, i, 0), depth + 1);
                if (rc & 0x80)
                    break;
                nfolders++;
            }
            qdb_freeresult(res);
            res = 0;
            if (rc & 0x80)
                goto out;
            offset += n;
        } while (n == 0x400);
        sync_set_complete_pass2(THREAD(c)->status, folderid, nfolders, c->msid);
    } else
        MME_VLOG(2, 5, "mss_bfs_sync_pass2", 1921, 3, "Not recursive; not checking folders under folder %llu.", folderid);
out:
    if (res)
        qdb_freeresult(res);
    return rc;
}
