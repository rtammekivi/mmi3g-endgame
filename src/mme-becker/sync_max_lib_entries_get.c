#include "sync.h"
#include <regex.h>

extern regex_t *sync_skip_regex __asm__("d_0822bcec");

int sync_max_lib_entries_get(void *db, uint64_t msid, struct sync_thread *t)
{
    struct sql_arg args[2];
    void *res;

    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &msid;
    if (sql_exec(db, 20, "SELECT max_lib_entries  FROM slots WHERE msid=?1 LIMIT 1;", args, 1, &res) == -1)
        return -1;
    if (qdb_rows(res) != 1) {
        MME_LOG(2, "sync_max_lib_entries_get", 3385, 0, "Could not select max_lib_entries for msid %llu, no rows", msid);
        qdb_freeresult(res);
        return -1;
    }
    t->max_lib_entries = *(int *)qdb_cell(res, 0, 0);
    qdb_freeresult(res);
    if (t->max_lib_entries != 0) {
        args[1].idx = 2;
        args[1].type = 1;
        args[1].value = 5;
        args[1].len = 8;
        args[1].data = &args[1].value;
        if (sql_exec(db, 21, "SELECT count()  FROM library WHERE msid=?1   AND ftype!=?2;", args, 2, &res) == -1)
            return -1;
        t->lib_entries = *(int *)qdb_cell(res, 0, 0);
        qdb_freeresult(res);
    } else {
        t->lib_entries = 0;
        t->max_lib_entries = -1;
    }
    return 0;
}

int sync_skip_file(const char *name)
{
    if (name[0] == '.' && (name[1] == '\0' || (name[1] == '.' && name[2] == '\0')))
        goto skip;
    if (sync_skip_regex != NULL) {
        do { } while (0);
        if (regexec(sync_skip_regex, name, 0, NULL, 0) == 0)
            goto skip;
    }
    return 0;
skip:
    return 1;
}
