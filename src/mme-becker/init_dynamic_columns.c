#include "mmeint.h"

int qdb_statement(void *db, const char *fmt, ...);
char *qdb_geterrmsg(void *db);
void *qdb_getresult(void *db);
int qdb_column_index(void *res, const char *name);
int qdb_freeresult(void *res);

#define option_dynamic_columns ((char *)0x0823a620)

int init_dynamic_columns(void **hdl)
{
    void *res;
    char *err;

    memset(option_dynamic_columns, 0, 2);
    if (qdb_statement(*hdl, "SELECT * FROM library LIMIT 1") < 0) {
        err = qdb_geterrmsg(*hdl);
        MME_LOG(171, "init_dynamic_columns", 34, 0, "Could not get columns from library table (qdb error: %s)", err ? err : "null");
        return -1;
    }
    res = qdb_getresult(*hdl);
    if (res == 0) {
        err = qdb_geterrmsg(*hdl);
        MME_LOG(171, "init_dynamic_columns", 39, 0, "Could not get columns from library table (qdb error: %s)", err ? err : "null");
        return -1;
    }
    if (qdb_column_index(res, "inode") != -1)
        option_dynamic_columns[0] = 1;
    qdb_freeresult(res);
    if (qdb_statement(*hdl, "SELECT * FROM folders LIMIT 1") < 0) {
        err = qdb_geterrmsg(*hdl);
        MME_LOG(171, "init_dynamic_columns", 52, 0, "Could not get columns from folder table (qdb error: %s)", err ? err : "null");
        return -1;
    }
    res = qdb_getresult(*hdl);
    if (res == 0) {
        err = qdb_geterrmsg(*hdl);
        MME_LOG(171, "init_dynamic_columns", 57, 0, "Could not get columns from folder table (qdb error: %s)", err ? err : "null");
        return -1;
    }
    if (qdb_column_index(res, "inode") != -1)
        option_dynamic_columns[1] = 1;
    qdb_freeresult(res);
    return 0;
}
