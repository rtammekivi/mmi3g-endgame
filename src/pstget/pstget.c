#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct sqlite3 sqlite3;
typedef struct sqlite3_stmt sqlite3_stmt;

extern int sqlite3_open(const char *, sqlite3 **);
extern int sqlite3_close(sqlite3 *);
extern int sqlite3_busy_timeout(sqlite3 *, int);
extern int sqlite3_prepare(sqlite3 *, const char *, int, sqlite3_stmt **, const char **);
extern int sqlite3_bind_int(sqlite3_stmt *, int, int);
extern int sqlite3_bind_int64(sqlite3_stmt *, int, long long);
extern int sqlite3_step(sqlite3_stmt *);
extern int sqlite3_column_int(sqlite3_stmt *, int);
extern int sqlite3_finalize(sqlite3_stmt *);

#define SQLITE_OK 0
#define SQLITE_ROW 100

static const char db_path[] = "/HBpersistence/DataPST.db";
static const char query[] = "select pst_value from tb_intvalues where pst_namespace = ? and pst_key = ?";

int main(int argc, char *argv[])
{
    sqlite3 *db;
    sqlite3_stmt *stmt;
    int ret;

    if (argc != 3) {
        fprintf(stderr, "usage: pstget <namespace> <key>\n");
        return 2;
    }
    if (access(db_path, R_OK) != 0)
        return 1;
    db = NULL;
    if (sqlite3_open(db_path, &db) != SQLITE_OK) {
        sqlite3_close(db);
        return 1;
    }
    sqlite3_busy_timeout(db, 2000);
    ret = 1;
    if (sqlite3_prepare(db, query, -1, &stmt, NULL) == SQLITE_OK) {
        sqlite3_bind_int(stmt, 1, (int)strtol(argv[1], NULL, 0));
        sqlite3_bind_int64(stmt, 2, (long long)strtoull(argv[2], NULL, 0));
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            printf("%d\n", sqlite3_column_int(stmt, 0));
            ret = 0;
        }
        sqlite3_finalize(stmt);
    }
    sqlite3_close(db);
    return ret;
}
