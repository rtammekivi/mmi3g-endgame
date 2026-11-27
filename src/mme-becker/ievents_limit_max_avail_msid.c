#include "mmeint.h"

struct ievent_ms {
    int type;
    int pad4;
    uint64_t msid;
    int old_state;
    int new_state;
};

struct ievent {
    const char *name;
    unsigned short version;
    unsigned short type;
    unsigned char priority;
    int (*raise)(void *hdl, struct ievent_ms *ev, int *result);
    void *reserved;
};

extern unsigned prune_max_avail_msid;

int sql_exec_uint64(void *db, int flags, const char *sql, struct sql_arg *args, int nargs, uint64_t *out);

static int limit_max_avail_msid(void *hdl, struct ievent_ms *ev, int *result)
{
    uint64_t count;
    int rc;

    *result = 0;
    if (prune_max_avail_msid == 0)
        return 1;
    if (ev->new_state != 2 && ev->new_state != 3)
        return 1;
    rc = sql_exec_uint64(hdl, 0x155, "SELECT count(msid)  FROM mediastores WHERE available=1;", NULL, 0, &count);
    if (rc == -1)
        return -1;
    if (rc == 0)
        return 1;
    MME_VLOG(2, 5, "limit_max_avail_msid", 61, 3, "Current number of available media stores is %llu.", count);
    if ((unsigned)count > prune_max_avail_msid) {
        MME_VLOG(-1, 3, "limit_max_avail_msid", 65, 0, "Maximum mediastores (%u) reached.", prune_max_avail_msid);
        *result = 1;
    }
    return 1;
}

const struct ievent mme_ievents_ms_statechange_limit_max_avail_msid = {"ms_statechange", 0x100, 3, 0x33, limit_max_avail_msid, NULL};
