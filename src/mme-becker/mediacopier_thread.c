#include "mediacopier.h"

static int _get_dest_fid(void *db, uint64_t msid, const char *filename, uint64_t folderid, uint64_t *fid) __asm__("FUN_081c2580");

static int _get_dest_fid(void *db, uint64_t msid, const char *filename, uint64_t folderid, uint64_t *fid)
{
    struct sql_arg args[3];
    void *res;

    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &msid;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &folderid;
    args[2].idx = 3;
    args[2].type = 3;
    args[2].len = strlen(filename);
    args[2].data = (void *)filename;
    if (sql_exec(db, 191, "SELECT fid  FROM library WHERE msid=?1   AND folderid=?2   AND filename=?3 LIMIT 1;", args, 3, &res) == -1)
        return -1;
    if (qdb_rows(res) == 1) {
        *fid = *(uint64_t *)qdb_cell(res, 0, 0);
        if (verbose > 4)
            MME_LOG(5, "_get_dest_fid", 1078, 5, "Fid %llu for file '%s' already exists", *fid, filename);
    } else {
        if (verbose > 4)
            MME_LOG(5, "_get_dest_fid", 1080, 5, "Fid not found for file '%s'", filename);
        *fid = 0;
    }
    qdb_freeresult(res);
    return 0;
}
