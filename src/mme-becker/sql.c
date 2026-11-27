#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <inttypes.h>

void mme_log(int level, const char *fn, int line, int verbosity, const char *fmt, ...);
#define MME_LOG(args...) do { mme_log(args); } while (0)

struct sql_arg;

struct mme_db {
    void *hdl;
    int pad[6];
    int stmt[347];
};

struct sql_stmt {
    const char *sql;
    int idx;
    int nargs;
};

struct db_version {
    const char *file;
    const char *db;
    uint64_t expected;
    uint64_t got;
};

int qdb_statement(void *hdl, const char *fmt, ...);
void *qdb_getresult(void *hdl);
int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
char *qdb_geterrmsg(void *hdl);
int qdb_stmt_init(void *hdl, const char *sql, int len);
int qdb_stmt_free(void *hdl, int stmt);
int qdb_stmt_exec(void *hdl, int stmt, struct sql_arg *args, unsigned char nargs);
int qdb_gettransstate(void *hdl);
int sql_lock(struct mme_db *db, int type);
int sql_commit(struct mme_db *db);
int sql_rollback(struct mme_db *db);

static struct db_version versions[] = {
    { "mme.sql", "main", 27, 0 },
    { "mme_library.sql", "mme_library", 8, 0 },
    { "_mme.sql", "_mme", 5, 0 },
    { NULL, NULL, 0, 0 },
};

int sql_verify_database_versions(struct mme_db *db)
{
    int mismatch;
    int err;
    int i;
    void *res;
    char *msg;

    mismatch = 0;
    err = 0;
    if (db != NULL) {
        for (i = 0; versions[i].file != NULL; i++) {
            if (qdb_statement(db->hdl, "SELECT version FROM %s._qdb_info_ LIMIT 1;", versions[i].db) == -1) {
                msg = qdb_geterrmsg(db->hdl);
                MME_LOG(171, "sql_verify_database_versions", 71, 0, "Could not get version from database %s. (qdb error: %s)", versions[i].db, msg ? msg : "null");
                mismatch = err = 1;
                versions[i].got = 0;
                continue;
            }
            res = qdb_getresult(db->hdl);
            if (res == NULL) {
                msg = qdb_geterrmsg(db->hdl);
                MME_LOG(171, "sql_verify_database_versions", 80, 0, "Could not get version from database %s. (qdb error: %s)", versions[i].db, msg ? msg : "null");
                mismatch = err = 1;
                versions[i].got = 0;
                continue;
            }
            if (qdb_rows(res) != 1) {
                msg = qdb_geterrmsg(db->hdl);
                MME_LOG(171, "sql_verify_database_versions", 88, 0, "Could not get version from database %s. (qdb error: %s)", versions[i].db, msg ? msg : "null");
                mismatch = err = 1;
                qdb_freeresult(res);
                versions[i].got = 0;
                continue;
            }
            versions[i].got = *(uint64_t *)qdb_cell(res, 0, 0);
            qdb_freeresult(res);
            if (versions[i].got != versions[i].expected)
                mismatch = err = 1;
        }
    }
    if (mismatch || db == NULL) {
        fprintf(stderr, "Database Schema versions %s\n", db ? "mismatched" : "expected");
        for (i = 0; versions[i].file != NULL; i++) {
            fprintf(stderr, "File:%s Database:%s expected:%lld", versions[i].file, versions[i].db, versions[i].expected);
            if (db != NULL) {
                if (versions[i].got == 0)
                    fprintf(stderr, " got:<not found>");
                else
                    fprintf(stderr, " got:%lld", versions[i].got);
            }
            fprintf(stderr, "\n");
        }
    }
    if (err) {
        errno = 275;
        return -1;
    }
    return 0;
}

int sql_exec(struct mme_db *db, unsigned idx, const char *sql, struct sql_arg *args, int nargs, void **result)
{
    int locked;
    int stmt;
    char *msg;

    locked = 0;
    if (idx > 346 || db == NULL || sql == NULL) {
        errno = EINVAL;
        return -1;
    }
    stmt = db->stmt[idx];
    if (idx == 0 && stmt != -1) {
        if (qdb_stmt_free(db->hdl, stmt) == -1)
            MME_LOG(1, "sql_exec", 152, 0, "Could not free stmtid %d, leaking memory", stmt);
        stmt = db->stmt[idx] = -1;
    }
    if (stmt == -1) {
        stmt = qdb_stmt_init(db->hdl, sql, strlen(sql) + 1);
        if (stmt == -1) {
            msg = qdb_geterrmsg(db->hdl);
            MME_LOG(171, "sql_exec", 161, 0, "Could not compile SQL:\"%s\" (qdb error: %s)", sql, msg ? msg : "null");
            return -1;
        }
        db->stmt[idx] = stmt;
    }
    if (strncmp(sql, "SELECT ", 8) != 0
        && (strncmp(sql, "DELETE ", 7) == 0 || strncmp(sql, "UPDATE ", 7) == 0 || strncmp(sql, "INSERT ", 7) == 0)
        && qdb_gettransstate(db->hdl) == 0) {
        locked = 1;
        if (sql_lock(db, 4) == -1)
            return -1;
    }
    if (qdb_stmt_exec(db->hdl, stmt, args, nargs) == -1) {
        if (sql != NULL) {
            msg = qdb_geterrmsg(db->hdl);
            MME_LOG(171, "sql_exec", 192, 0, "Could not execute pre-compiled stmtid %d/%d  sql=%s (qdb error: %s)", idx, stmt, sql, msg ? msg : "null");
        } else {
            msg = qdb_geterrmsg(db->hdl);
            MME_LOG(171, "sql_exec", 195, 0, "Could not execute pre-compiled stmtid %d/%d (qdb error: %s)", idx, stmt, msg ? msg : "null");
        }
        if (locked)
            sql_rollback(db);
        return -1;
    }
    if (result != NULL && (*result = qdb_getresult(db->hdl)) == NULL) {
        msg = qdb_geterrmsg(db->hdl);
        MME_LOG(171, "sql_exec", 210, 0, "Could not fetch result for pre-compiled stmtid %d. (qdb error: %s)", idx, msg ? msg : "null");
        if (locked)
            sql_rollback(db);
        return -1;
    }
    if (locked && sql_commit(db) == -1)
        sql_rollback(db);
    return 0;
}

int sql_exec_uint64(struct mme_db *db, unsigned idx, const char *sql, struct sql_arg *args, int nargs, uint64_t *out)
{
    void *res;
    int rows;

    if (sql_exec(db, idx, sql, args, nargs, &res) == -1)
        return -1;
    rows = qdb_rows(res);
    if (rows != 1) {
        qdb_freeresult(res);
        return 0;
    }
    *out = *(uint64_t *)qdb_cell(res, 0, 0);
    qdb_freeresult(res);
    return rows;
}

int sql_exec_atomic(struct mme_db *db, int lock, struct sql_stmt *stmts, unsigned n, struct sql_arg *args)
{
    unsigned i;
    int rc;

    if (lock == 0) {
        MME_LOG(1, "sql_exec_atomic", 263, 0, "Must use valid lock type for this function.");
        errno = 48;
        return -1;
    }
    rc = sql_lock(db, lock);
    if (rc < 0)
        return -1;
    for (i = 0; i < n; i++) {
        rc = sql_exec(db, stmts[i].idx, stmts[i].sql, args, stmts[i].nargs, NULL);
        if (rc == -1) {
            sql_rollback(db);
            return -1;
        }
    }
    return sql_commit(db);
}

int sql_lock(struct mme_db *db, int type)
{
    switch (type) {
    case 0:
        return 0;
    case 1:
        return sql_exec(db, 33, "BEGIN;", NULL, 0, NULL);
    case 2:
        return sql_exec(db, 32, "BEGIN IMMEDIATE;", NULL, 0, NULL);
    case 3:
    case 4:
        return sql_exec(db, 31, "BEGIN EXCLUSIVE;", NULL, 0, NULL);
    }
    return -1;
}

int sql_commit(struct mme_db *db)
{
    return sql_exec(db, 34, "COMMIT;", NULL, 0, NULL);
}

int sql_rollback(struct mme_db *db)
{
    return sql_exec(db, 35, "ROLLBACK;", NULL, 0, NULL);
}
