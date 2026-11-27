#include "trk.h"

int trk_savestate(void **db, uint64_t sid, void *data, unsigned size)
{
    struct trk_session *t;
    struct sql_arg args[3];
    uint64_t fid;
    int count = 1;

    if (trk_getfid(db, sid, &fid, 0, &count, 3) == -1)
        return -1;
    pthread_rwlock_wrlock(&trk_rwlock);
    t = trk_find(sid);
    if (t == NULL || data == NULL) {
        pthread_rwlock_unlock(&trk_rwlock);
        MME_LOG(2, "trk_savestate", 1611, 0, "Invalid parameter: trksessionid=%llu, save_data=%p", sid, data);
    } else {
        if (t->save_size < size) {
            free(t->save_data);
            t->save_size = 0;
            t->save_data = malloc(size);
            if (t->save_data == NULL) {
                MME_LOG(2, "trk_savestate", 1627, 0, "Unable to allocate space for saved data for trksession %llu.", sid);
                return -1;
            }
        }
        memcpy(t->save_data, data, size);
        t->save_size = size;
        t->saved_fid = fid;
        pthread_rwlock_unlock(&trk_rwlock);
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &sid;
        {
            struct sql_arg *a = &args[1];

            a->idx = 2;
            a->type = 5;
            a->len = size;
            a->data = data;
        }
        {
            struct sql_arg *a = &args[2];

            a->idx = 3;
            a->type = 1;
            a->len = 8;
            a->data = &fid;
        }
        if (sql_exec(db, 142, "UPDATE trksessions   SET savedposition=?2, saved_offset=?3 WHERE trksessionid=?1;", args, 3, NULL) == -1)
            return -1;
        if (qdb_rowchanges(*db, NULL) == 1)
            return 0;
        MME_LOG(2, "trk_savestate", 1649, 0, "Could not find trksession %llu to update saved position for", sid);
    }
    errno = EINVAL;
    return -1;
}
