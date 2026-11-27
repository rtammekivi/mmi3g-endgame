#include "mmeint.h"

struct mmpl_sync_status {
    uint64_t msid;
    unsigned short done;
    short state;
    short type;
    int status;
};

int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
void sync_status_get_by_msid(uint64_t msid, short *state, short *type, int *status);
uint64_t *sync_active_msids_get(void);
int mmpl_sync_get_status(void *db, uint64_t msid, struct mmpl_sync_status *st);

unsigned short mmpl_completed_sync_flags_get(void *db, uint64_t msid)
{
    struct sql_arg arg;
    void *res;
    unsigned short flags;

    arg.idx = 1;
    arg.type = 1;
    arg.len = 8;
    arg.data = &msid;
    if (sql_exec(db, 118, "SELECT syncflags FROM mediastores WHERE msid=?1 LIMIT 1;", &arg, 1, &res) == -1) {
        MME_LOG(2, "mmpl_completed_sync_flags_get", 64, 0, "Unable to get sync flags:");
    } else if (qdb_rows(res) == 1) {
        flags = *(unsigned short *)qdb_cell(res, 0, 0);
        qdb_freeresult(res);
        return flags;
    }
    return 0;
}

unsigned mmpl_sync_get_status_allms(void *db, struct mmpl_sync_status *st, unsigned max)
{
    unsigned n = 0;
    uint64_t *ids;

    ids = sync_active_msids_get();
    if (ids == NULL)
        return 0;
    for (; ids[n] != 0; n++) {
        if (n < max)
            mmpl_sync_get_status(db, ids[n], &st[n]);
    }
    free(ids);
    return n;
}

int mmpl_sync_get_status(void *db, uint64_t msid, struct mmpl_sync_status *st)
{
    st->msid = msid;
    sync_status_get_by_msid(msid, &st->state, &st->type, &st->status);
    st->done = mmpl_completed_sync_flags_get(db, msid);
    st->state &= ~st->done;
    return 0;
}

uint64_t mmpl_time_offset = 0;
const char *mmpl_sync_flag_files = "files";
const char *mmpl_sync_flag_metadata = "metadata";
const char *mmpl_sync_flag_playlists = "playlists";
const char *mmpl_sync_flag_unknown = "<unknown>";

const char *mmpl_ms_sync_mask_flag_str(unsigned short flag)
{
    switch (flag) {
    case 1:
        return mmpl_sync_flag_files;
    case 2:
        return mmpl_sync_flag_metadata;
    case 4:
        return mmpl_sync_flag_playlists;
    default:
        return mmpl_sync_flag_unknown;
    }
}

unsigned short sync_flag_from_pass(unsigned pass)
{
    unsigned short flag = 1;

    switch (pass) {
    case 0:
        flag = 1;
        break;
    case 1:
        flag = 2;
        break;
    case 2:
        flag = 4;
        break;
    }
    return flag;
}
