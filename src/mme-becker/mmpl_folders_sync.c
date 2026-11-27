#include "sync.h"
#include <time.h>

const char *mmpl_ms_sync_mask_flag_str(unsigned short flag);
int sql_exec_uint64(void *db, int flags, const char *sql, struct sql_arg *args, int nargs, uint64_t *out);

struct mss_ops {
    const char *name;
    char pad4[28];
    int (*caps)(void *db, uint64_t msid, uint64_t *caps);
};

struct sync_pass_ctx {
    uint64_t msid;
    uint64_t storagetype;
    const char *mountpath;
    void *db;
    struct sync_thread *thread;
    struct mss_ops *mss;
};

struct sync_ev {
    uint64_t msid;
    int status;
};

struct sync_result_ev {
    int status;
    uint64_t msid;
    int id;
    int pad;
};

union sync_ievent {
    struct {
        uint64_t f0;
        uint64_t f8;
        uint64_t f16;
    } u;
    struct {
        int type;
        uint64_t msid;
        int status;
    } s;
};

extern short option_sync_stats;

int mmpl_ms_getstoragetype(void *db, uint64_t msid);
struct mss_ops *getMssPluginByMsid(void *db, uint64_t msid);
int sync_thread_starting(struct sync_thread *t, int storagetype);
int sync_thread_ending(struct sync_thread *t);
void sync_context_release(struct sync_thread *t);
int mme_ms_lock(uint64_t msid, int type);
int mme_ms_unlock(uint64_t msid, int type);
uint64_t mmpl_get_time_now(void);
int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int mmpl_is_folder_or_ms_new(void *db, uint64_t id, char bymsid);
int mmpl_ms_set_unsynced(void *db, uint64_t msid, unsigned flags, uint64_t folderid, char recurse);
int mmpl_ms_sync_pass(struct sync_pass_ctx *c, unsigned pass, unsigned short *syncflags, unsigned short *fullsyncflags, int full, uint64_t folderid);
int mmpl_lib_rmExtraFields(void *db);
int ievent_raise(void *hdl, void *event, int *action);

int mmpl_folders_set_synced(void *db, uint64_t id, char all, unsigned short flags, uint64_t last_sync)
{
    struct sql_arg args[3];
    int rc;

    args[0].idx = 1;
    args[0].type = 1;
    args[0].value = flags;
    args[0].len = 8;
    args[0].data = &args[0].value;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &last_sync;
    args[2].idx = 3;
    args[2].type = 1;
    args[2].len = 8;
    args[2].data = &id;
    if (all)
        rc = sql_exec(db, 54, "UPDATE folders   SET synced=(synced|?1),       last_sync=?2 WHERE folderid IN       (SELECT folderid WHERE msid=?3);", args, 3, NULL);
    else
        rc = sql_exec(db, 55, "UPDATE folders   SET synced=(synced|?1),       last_sync=?2 WHERE folderid=?3;", args, 3, NULL);
    if (rc < 0) {
        MME_LOG(2, "mmpl_folders_set_synced", 1290, 0, "Unable to mark folder%s %llu as %s pass sync'd:", all ? "s on media store" : "", id, mmpl_ms_sync_mask_flag_str(flags));
        return -1;
    }
    MME_VLOG(5, 5, "mmpl_folders_set_synced", 1295, 6, "Marked folder%s %llu as sync'd to %s pass.", all ? "s on media store" : "", id, mmpl_ms_sync_mask_flag_str(flags));
    return 0;
}

int mmpl_folders_set_unsynced(void *db, uint64_t id, char all, unsigned short flags)
{
    struct sql_arg args[2];
    int rc;

    args[0].idx = 1;
    args[0].type = 1;
    args[0].value = flags;
    args[0].len = 8;
    args[0].data = &args[0].value;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &id;
    if (all)
        rc = sql_exec(db, 56, "UPDATE folders SET synced=(synced&(~?1)) WHERE folderid IN (SELECT folderid WHERE msid=?2);", args, 2, NULL);
    else
        rc = sql_exec(db, 57, "UPDATE folders SET synced=(synced&(~?1)) WHERE folderid=?2;", args, 2, NULL);
    if (rc < 0) {
        MME_LOG(2, "mmpl_folders_set_unsynced", 1325, 0, "Unable to mark folder%s %llu as %s pass not sync'd:", all ? "s on media store" : "", id, mmpl_ms_sync_mask_flag_str(flags));
        return -1;
    }
    MME_VLOG(5, 5, "mmpl_folders_set_unsynced", 1330, 6, "Marked folder%s %llu as not sync'd to %s pass.", all ? "s on media store" : "", id, mmpl_ms_sync_mask_flag_str(flags));
    return 0;
}

int mmpl_ms_getsyncflags(void *db, uint64_t msid, unsigned short *flags)
{
    struct sql_arg args[1];
    uint64_t v;

    if (db == NULL || flags == NULL) {
        errno = EINVAL;
    } else {
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &msid;
        if (sql_exec_uint64(db, 58, (const char *)0x08209e38, args, 1, &v) == 1) {
            *flags = v;
            return 0;
        }
    }
    return -1;
}

int mmpl_ms_sync_thread(struct sync_thread *t, void *db)
{
    struct sync_ev ev;
    struct sync_pass_ctx c;
    struct sql_arg args[4];
    unsigned short syncflags;
    unsigned short fullsyncflags;
    struct timespec start;
    uint64_t msid;
    void *res;
    uint64_t caps;
    int action;
    uint64_t folderid;
    const char *mountpath;
    int rc;
    int prune;
    int stats;
    int started;
    int locked;
    int notified;
    int storagetype;
    int n;
    uint64_t elapsed;

    msid = t->msid;
    folderid = 0;
    mountpath = t->mountpath;
    rc = 6;
    storagetype = 0;
    syncflags = 0;
    fullsyncflags = 0;
    prune = 0;
    stats = 0;
    started = 0;
    locked = 0;
    notified = 0;
    if (option_sync_stats) {
        if (clock_gettime(CLOCK_REALTIME, &start) == -1)
            MME_LOG(2, "mmpl_ms_sync_thread", 1403, 0, (const char *)0x0820aa8c, strerror(errno), errno);
        else
            stats = 1;
    }
    c.msid = msid;
    c.db = db;
    c.mountpath = mountpath;
    c.thread = t;
    storagetype = mmpl_ms_getstoragetype(db, msid);
    c.storagetype = storagetype;
    c.mss = getMssPluginByMsid(db, msid);
    ev.msid = msid;
    ev.status = t->status;
    do {
        if (sync_thread_starting(t, storagetype) == -1)
            break;
        started = 1;
        if (sync_thread_is_cancelled(t)) {
            rc = 5;
            break;
        }
        if (c.mss == NULL)
            rc = 4;
        if (mme_ms_lock(msid, 3) != 0) {
            rc = 1;
            break;
        }
        locked = 1;
        MME_VLOG(4, 5, "mmpl_ms_sync_thread", 1444, 5, "Found MSS \"%s\".", c.mss->name);
        *(uint64_t *)t->pad10 = mmpl_get_time_now();
        if (*(uint64_t *)t->pad10 == 0)
            break;
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &msid;
        if (sql_exec(db, 60, "SELECT syncflags,fullsyncflags  FROM mediastores WHERE msid=?1 LIMIT 1;", args, 1, &res) == -1) {
            MME_LOG(2, "mmpl_ms_sync_thread", 1466, 0, "Unable to get syncflags for media store %llu.", msid);
            break;
        }
        if (qdb_rows(res) != 1) {
            MME_LOG(2, "mmpl_ms_sync_thread", 1471, 0, "No rows for media store %llu.", msid);
            qdb_freeresult(res);
            break;
        }
        syncflags = *(unsigned short *)qdb_cell(res, 0, 0);
        fullsyncflags = *(unsigned short *)qdb_cell(res, 0, 1);
        qdb_freeresult(res);
        syncflags &= ~*(volatile short *)&t->type;
        fullsyncflags &= ~*(volatile short *)&t->type;
        args[0].idx = 1;
        args[0].type = 1;
        args[0].value = syncflags;
        args[0].len = 8;
        args[0].data = &args[0].value;
        args[1].idx = 2;
        args[1].type = 1;
        args[1].value = fullsyncflags;
        args[1].len = 8;
        args[1].data = &args[1].value;
        args[2].idx = 3;
        args[2].type = 1;
        args[2].len = 8;
        args[2].data = t->pad10;
        args[3].idx = 4;
        args[3].type = 1;
        args[3].len = 8;
        args[3].data = &msid;
        if (sql_exec(db, 61, "UPDATE mediastores SET syncflags=?1,fullsyncflags=?2,last_sync=?3 WHERE msid=?4;", args, 4, NULL) == -1) {
            MME_LOG(1, "mmpl_ms_sync_thread", 1496, 0, "Unable to adjust current sync flags and start time for msid %llu before sync attempt.", msid);
            break;
        }
        ntfy_add_event(0, 2, 31, &ev, sizeof ev);
        notified = 1;
        if (strcmp(t->folder, "/") == 0 && (t->flags & 0x4000)) {
            MME_VLOG(3, 5, "mmpl_ms_sync_thread", 1514, 4, "Executing directed sync from root as regular sync.");
            t->folder[0] = 0;
        }
        if (strlen(t->folder) != 0) {
            folderid = mmpl_get_folderid(db, msid, t->folder);
            if (folderid != 0) {
                prune = 1;
                n = mmpl_is_folder_or_ms_new(db, folderid, 0);
                if (n == -1)
                    break;
                t->pad1f69 = n == 1;
            } else
                t->pad1f69 = 1;
        } else {
            prune = 1;
            n = mmpl_is_folder_or_ms_new(db, msid, prune);
            if (n == -1)
                break;
            t->pad1f69 = n == 1;
        }
        if (c.mss->caps) {
            caps = 0;
            if (c.mss->caps(db, msid, &caps) == -1) {
                MME_VLOG(1, 3, "mmpl_ms_sync_thread", 1558, 2, "Unable to get capbilities of media store %llu; Assuming pruning not needed.", msid);
                prune = 0;
            } else if ((caps & 2) == 0) {
                MME_VLOG(2, 5, "mmpl_ms_sync_thread", 1562, 3, "Media store %llu is not prunable.", msid);
                prune = 0;
            } else if (t->file[0] != 0 && t->file != NULL) {
                prune = 0;
            } else {
                MME_VLOG(2, 5, "mmpl_ms_sync_thread", 1573, 3, "Media store %llu is prunable.", msid);
            }
        } else {
            MME_VLOG(2, 5, "mmpl_ms_sync_thread", 1581, 3, "Media store %llu does not return capabilities; Assuming is not prunable.", msid);
            prune = 0;
        }
        MME_VLOG(5, 5, "mmpl_ms_sync_thread", 1587, 6, "Device/folder %llu/%llu %sempty.", msid, folderid, t->pad1f69 ? "" : "not ");
        if (prune && !t->pad1f69) {
            if (mmpl_ms_set_unsynced(db, msid, (unsigned short)t->type, folderid, ((int)t->flags >> 14) & 1) < 0)
                break;
        }
        if (t->type & 1) {
            t->state = 1;
            t->type = (unsigned short)t->type & ~1;
            rc = mmpl_ms_sync_pass(&c, 0, &syncflags, &fullsyncflags, prune, folderid);
            t->state = 0;
            if (rc != 0)
                break;
            ntfy_add_event(0, 2, 13, &ev, sizeof ev);
        }
        if (sync_thread_is_cancelled(t)) {
            rc = 5;
            break;
        }
        if (t->type & 2) {
            t->state = 2;
            t->type = (unsigned short)t->type & ~2;
            rc = mmpl_ms_sync_pass(&c, 1, &syncflags, &fullsyncflags, prune, folderid);
            t->state = 0;
            if (rc != 0)
                break;
            ntfy_add_event(0, 2, 32, &ev, sizeof ev);
        }
        if (sync_thread_is_cancelled(t)) {
            rc = 5;
            break;
        }
        if (t->type & 4) {
            t->state = 4;
            t->type = (unsigned short)t->type & ~4;
            rc = mmpl_ms_sync_pass(&c, 2, &syncflags, &fullsyncflags, prune, folderid);
            t->state = 0;
            if (rc != 0)
                break;
            ntfy_add_event(0, 2, 33, &ev, sizeof ev);
        }
        if (prune && !t->pad1f69)
            mmpl_lib_rmExtraFields(c.db);
    } while (0);
    if (started)
        sync_thread_ending(t);
    if (locked) {
        if (mme_ms_unlock(msid, 3) == -1)
            MME_LOG(2, "mmpl_ms_sync_thread", 1693, 0, "Unable to unlock media store %llu after synchronization.", msid);
    }
    sync_context_release(t);
    if (rc != 0) {
        struct sync_result_ev rev;

        if (!notified)
            ntfy_add_event(0, 2, 31, &ev, sizeof ev);
        rev.status = rc &= ~0x80;
        rev.msid = ev.msid;
        rev.id = ev.status;
        rev.pad = 0;
        ntfy_add_event(0, 2, 23, &rev, sizeof rev);
        ntfy_add_event(0, 2, 29, &ev, sizeof ev);
    } else {
        union sync_ievent iev;

        iev.u.f0 = 0;
        iev.u.f8 = 0;
        iev.u.f16 = 0;
        iev.s.type = 1;
        iev.s.msid = ev.msid;
        iev.s.status = ev.status;
        ntfy_add_event(0, 2, 14, &ev, sizeof ev);
        ievent_raise(db, &iev, &action);
    }
    MME_VLOG(4, 5, "mmpl_ms_sync_thread", 1744, 5, "Sync thread for '%s' (%llu) is ending.", mountpath, msid);
    if (stats) {
        struct timespec end;

        if (clock_gettime(CLOCK_REALTIME, &end) == -1) {
            MME_LOG(2, "mmpl_ms_sync_thread", 1749, 0, (const char *)0x0820aa8c, strerror(errno), errno);
        } else {
            elapsed = timespec2nsec(&end) - timespec2nsec(&start);
            MME_VLOG(-1, 5, "mmpl_ms_sync_thread", 1757, 0, "Completed synchronization of msid %llu in %llu.%03llu seconds.", msid, elapsed / 1000000000, elapsed % 1000000000 / 1000000);
        }
    }
    return 0;
}
