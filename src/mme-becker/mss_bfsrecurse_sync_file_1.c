#define _LARGEFILE64_SOURCE 1
#include <sys/stat.h>
#include "sync.h"

#define SQL_ARG(p, i, t, l, d) { struct sql_arg *_a = (p); _a->idx = (i); _a->type = (t); _a->len = (l); _a->data = (d); }
#define THREAD(c) ((struct sync_thread *)(c)->thread)

struct lib_full_event {
    int type;
    int pad;
    uint64_t msid;
    int status;
    unsigned max;
};

int sync_addFirstPassFile(struct sync_pass1 *f);
int mss_bfsrecurse_sync_file_1(struct sync_ctx *c, const char *path, const char *file, struct stat64 *st, int type, uint64_t folderid, int *added) __asm__("FUN_0816efe0");

int mss_bfsrecurse_sync_file_1(struct sync_ctx *c, const char *path, const char *file, struct stat64 *st, int type, uint64_t folderid, int *added)
{
    struct sync_pass1 f;
    struct sql_arg a0, a1, a2;
    struct lib_full_event ev;
    void *res = 0;
    int changed = 0;
    int rc = 0;
    uint64_t fid;
    int rows;

    if (sync_thread_is_cancelled(c->thread))
        return 0x85;
    memset(&f, 0, sizeof f);
    if (verbose > 3)
        MME_LOG(5, "_mss_bfsrecurse_sync_file_1", 1588, 4, "First pass on file \"%s\".", path);
    f.ctx = (void *)THREAD(c)->status;
    f.op = 1;
    f.msid = c->msid;
    f.folderid = folderid;
    f.f32 = type;
    f.f40 = st->st_size;
    f.f56 = st->st_mtime;
    f.ino = st->st_ino;
    f.filename = strdup(file);
    if (THREAD(c)->pad1f69 == 0) {
        a0.idx = 1;
        a0.type = 1;
        a0.len = 8;
        a0.data = &folderid;
        SQL_ARG(&a1, 2, 1, 8, c);
        SQL_ARG(&a2, 3, 3, strlen(file), (void *)file);
        if (sql_exec(c->db, 9, "SELECT fid, size, date_modified, accurate  FROM library WHERE folderid=?1   AND msid=?2   AND filename=?3 LIMIT 1;", &a0, 3, &res) == -1) {
            rc = 6;
            goto out;
        }
        rows = qdb_rows(res);
        if (rows == 1) {
            fid = *(uint64_t *)qdb_cell(res, 0, 0);
            if (st->st_size != *(uint64_t *)qdb_cell(res, 0, 1) || (uint64_t)st->st_mtime != *(uint64_t *)qdb_cell(res, 0, 2))
                changed = 1;
            qdb_cell(res, 0, 3);
            qdb_freeresult(res);
            res = 0;
            f.fid = fid;
            if (changed == 0)
                goto out;
            f.f64 = 0;
            if (*added)
                f.type |= 1;
            if (sync_addFirstPassFile(&f) == -1) {
                rc = 6;
                goto out;
            }
            if (*added)
                *added = 0;
            goto out;
        } else if (rows > 1) {
            qdb_freeresult(res);
            res = 0;
            rc = 6;
            goto out;
        }
        qdb_freeresult(res);
        res = 0;
    }
    if ((unsigned)THREAD(c)->lib_entries >= (unsigned)THREAD(c)->max_lib_entries) {
        if (verbose > 5)
            MME_LOG(5, "_mss_bfsrecurse_sync_file_1", 1680, 6, "Not adding \"%s\"; maximum library table entries (%u) reached.", f.filename, THREAD(c)->max_lib_entries);
        if (THREAD(c)->lib_entries == THREAD(c)->max_lib_entries) {
            ev.type = 7;
            ev.msid = c->msid;
            ev.status = THREAD(c)->status;
            ev.max = THREAD(c)->max_lib_entries;
            ntfy_add_event(0, 2, 23, &ev, 24);
            THREAD(c)->lib_entries++;
        }
        rc = 7;
        goto out;
    }
    if (*added)
        f.type |= 1;
    if (sync_addFirstPassFile(&f) == -1) {
        rc = 6;
        goto out;
    }
    if (*added)
        *added = 0;
    THREAD(c)->lib_entries++;
out:
    if (rc)
        free(f.filename);
    return rc;
}
