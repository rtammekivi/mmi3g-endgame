#include "sync.h"

int sync_has_folder_changed(void *db, uint64_t folderid, const char *signature)
{
    struct sql_arg args[2];
    void *res;
    int rows;

    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &folderid;
    args[1].idx = 2;
    args[1].type = 3;
    args[1].len = strlen(signature);
    args[1].data = (void *)signature;
    if (sql_exec(db, 19, "SELECT 1  FROM folders WHERE folderid=?1   AND signature=?2;", args, 2, &res) == -1)
        return -1;
    rows = qdb_rows(res);
    qdb_freeresult(res);
    if (rows == 1)
        return 0;
    return 1;
}
