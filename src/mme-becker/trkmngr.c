#include "trk.h"

extern int trksessionview_writesize;
extern int option_delay_after_trksessionview_write_ms;

int trkmngr_do_job(void **db, struct trk_req *r) __asm__("FUN_081a7960");
void *trkmngr(void **db) __asm__("FUN_081a7c00");

#define QDB_ERROR(line, fmt) do { \
        char *err = qdb_geterrmsg(*db); \
        mme_log(171, "trkmngr", line, 0, fmt, err ? err : (char *)0x08216340); \
    } while (0)

void *trkmngr(void **db)
{
    struct sql_arg args[10];
    int more;
    struct trk_req *r;
    struct trk_session *t;
    int n;
    int i;
    int rc;

    more = 1;
    for (;;) {
        if (!more) {
            pthread_mutex_lock(&trk_mutex);
            pthread_cond_wait(&trk_cond, &trk_mutex);
        }
        more = 0;
        pthread_mutex_lock(&trk_mutex);
        do {
            r = TAILQ_FIRST(&trk_reqs);
            if (r) {
                TAILQ_REMOVE(&trk_reqs, r, link);
                pthread_mutex_unlock(&trk_mutex);
                trkmngr_do_job(db, r);
                free(r);
                pthread_mutex_lock(&trk_mutex);
            }
        } while (TAILQ_FIRST(&trk_reqs));
        pthread_mutex_unlock(&trk_mutex);
        pthread_rwlock_wrlock(&trk_rwlock);
        for (t = LIST_FIRST(&trk_sessions); t; t = LIST_NEXT(t, link)) {
            if (!t->flush || !t->table)
                continue;
            more = 1;
            n = trksessionview_writesize;
            n = n < t->total - t->done ? n : t->total - t->done;
            memset(args, 0, sizeof args);
            args[0].idx = 1;
            args[0].type = 1;
            args[0].value = t->sid;
            args[0].len = 8;
            args[0].data = &args[0].value;
            rc = sql_lock(db, 3);
            if (rc == -1) {
                QDB_ERROR(673, "Could not begin exclusive transaction (qdb error: %s)");
                break;
            }
            for (i = 0; i < n; i++) {
                {
                    struct sql_arg *a = &args[1];

                    a->idx = 2;
                    a->type = 1;
                    a->value = t->table[t->done + i].fid;
                    a->len = 8;
                    a->data = &a->value;
                }
                {
                    struct sql_arg *a = &args[2];

                    a->idx = 3;
                    a->type = 1;
                    a->value = t->table[t->done + i].rpos;
                    a->len = 8;
                    a->data = &a->value;
                }
                rc = sql_exec(db, 133, "INSERT INTO trksessionview(fid, trksessionid, randomid)  VALUES(?2, ?1, ?3);", args, 3, NULL);
                if (rc == -1)
                    break;
            }
            if (rc != -1)
                rc = sql_commit(db);
            if (rc == -1) {
                QDB_ERROR(696, "Could not commit transaction (qdb error: %s)");
                sql_rollback(db);
                break;
            }
            ntfy_add_event(t->ccid, 1, 0x2a, &t->sid, 8);
            t->done += i;
            if (t->done == t->total) {
                t->flush = 0;
                t->tvcomplete = 1;
                ntfy_add_event(t->ccid, 1, 0x2b, &t->sid, 8);
                memset(args, 0, sizeof args);
                args[0].idx = 1;
                args[0].type = 1;
                args[0].value = 1;
                args[0].len = 8;
                args[0].data = &args[0].value;
                {
                    struct sql_arg *a = &args[1];

                    a->idx = 2;
                    a->type = 1;
                    a->value = t->sid;
                    a->len = 8;
                    a->data = &a->value;
                }
                if (sql_exec(db, 131, (char *)0x082163ec, args, 2, NULL) == -1)
                    MME_LOG(2, "trkmngr", 724, 0, "Could not set tvcomplete for trksessionid %llu", t->sid);
                free(t->table);
                t->table = NULL;
            }
        }
        pthread_rwlock_unlock(&trk_rwlock);
        if (more && option_delay_after_trksessionview_write_ms > 0)
            delay(option_delay_after_trksessionview_write_ms);
    }
}
