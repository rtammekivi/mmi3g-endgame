#include "trk.h"

int qdb_stmt_init(void *hdl, const char *sql, int len);
int qdb_stmt_free(void *hdl, int stmt);
uint64_t qdb_last_insert_rowid(void *hdl, void *res);

int trk_new(void **db, const char *statement, short mode, unsigned repeat, unsigned random, uint64_t *sid)
{
    struct sql_arg args[4];
    int stmt;
    char *err;

    *sid = 0;
    if (statement == NULL) {
        MME_LOG(2, "trk_new", 850, 0, "Error.  Statement cannot be null.");
        return -1;
    }
    if (*statement == 0) {
        MME_LOG(2, "trk_new", 854, 0, "Invalid statement passed in.  It has no length");
        return -1;
    }
    stmt = qdb_stmt_init(*db, statement, strlen(statement) + 1);
    if (stmt == -1) {
        err = qdb_geterrmsg(*db);
        MME_LOG(171, "trk_new", 860, 0, "Could not compile SQL:\"%s\" (qdb error: %s)", statement, err ? err : (char *)0x08216340);
        return -1;
    }
    qdb_stmt_free(*db, stmt);
    if (mode != 0) {
        if (mode != 1) {
            MME_LOG(2, "trk_new", 873, 0, "Invalid mode %hd passed", mode);
            return -1;
        }
    }
    args[0].idx = 1;
    args[0].type = 1;
    args[0].value = mode;
    args[0].len = 8;
    args[0].data = &args[0].value;
    args[1].idx = 2;
    args[1].type = 3;
    args[1].len = strlen(statement);
    args[1].data = (void *)statement;
    args[2].idx = 3;
    args[2].type = 1;
    args[2].value = random;
    args[2].len = 8;
    args[2].data = &args[2].value;
    args[3].idx = 4;
    args[3].type = 1;
    args[3].value = repeat;
    args[3].len = 8;
    args[3].data = &args[3].value;
    if (sql_exec(db, 151, "INSERT INTO trksessions(track_offset, mode, statement, random, repeat)  SELECT 0, ?1, ?2, ?3, ?4;", args, 4, NULL) == -1) {
        *sid = 0;
        MME_LOG(2, "trk_new", 889, 0, "Error creating tracksession");
        return -1;
    }
    *sid = qdb_last_insert_rowid(*db, NULL);
    return 1;
}
