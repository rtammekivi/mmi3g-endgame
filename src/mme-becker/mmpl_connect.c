#include <stdarg.h>
#include <pthread.h>
#include <sys/syspage.h>
#include "mmeint.h"

struct mme_db {
    void *hdl;
    int pad[6];
    int stmt[347];
};

struct mmpl_plugin {
    const char *name;
    int pad;
    int (*init)(struct mme_db *db);
};

struct mmpl_ms {
    int pad[2];
    char *mountpath;
    int pad2[2];
    char *name;
    char *ident;
};

extern struct mmpl_plugin *msstable[];
extern struct mmpl_plugin **mdstable;
extern struct mmpl_plugin *plsstable[];
extern uint64_t database_timeout_ms;
extern uint64_t mmpl_time_offset;

void *qdb_connect(const char *name, int flags);
int qdb_disconnect(void *hdl);
int qdb_setbusytimeout(void *hdl, int ms);
int qdb_setoption(void *hdl, int option, int value);
char *qdb_geterrmsg(void *hdl);
int qdb_statement(void *hdl, const char *fmt, ...);
int64_t qdb_rowchanges(void *hdl, void *res);
char *qdb_vmprintf(const char *fmt, va_list ap);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
int sql_lock(struct mme_db *db, int mode);
int sql_commit(struct mme_db *db);
int sql_rollback(struct mme_db *db);

int mmpl_connect(struct mme_db *db, const char *name)
{
    int i;
    char *msg;

    for (i = 0; i <= 346; i++)
        db->stmt[i] = -1;
    MME_VLOG(1, 5, "mmpl_connect", 216, 2, "Thread %d connecting to database.", pthread_self());
    if ((db->hdl = qdb_connect(name, 0)) == NULL) {
        MME_LOG(1, "mmpl_connect", 221, 0, "Could not connect to db %s : %s", name, strerror(errno));
        return -1;
    }
    MME_VLOG(1, 5, "mmpl_connect", 225, 2, "Thread %d connected to database.", pthread_self());
    if (qdb_setbusytimeout(db->hdl, database_timeout_ms) == -1) {
        MME_LOG(1, "mmpl_connect", 229, 0, "Could not set database timeout value to %lld", database_timeout_ms);
    } else if (qdb_setoption(db->hdl, 2, 1) == -1) {
        msg = qdb_geterrmsg(db->hdl);
        MME_LOG(0xab, "mmpl_connect", 237, 0, "Unable to request QDB_OPTION_COLUMN_NAMES option: (qdb error: %s)", msg ? msg : "null");
    } else if (qdb_setoption(db->hdl, 0, 1) == -1) {
        msg = qdb_geterrmsg(db->hdl);
        MME_LOG(0xab, "mmpl_connect", 244, 0, "Unable to request QDB_OPTION_LAST_INSERT_ROWID option: (qdb error: %s)", msg ? msg : "null");
    } else {
        goto done;
    }
    qdb_disconnect(db->hdl);
    return -1;
done:
    return 0;
}

int mmpl_startup(struct mme_db *db)
{
    int i;
    int rc;
    void *res;
    uint64_t now;
    uint64_t v;

    for (i = 0; msstable[i] != NULL; i++) {
        if (msstable[i]->name == NULL) {
            MME_LOG(1, "mmpl_startup", 267, 0, "MSS Plugin names cannot be null.  Exiting");
            exit(1);
        }
        if (msstable[i]->init != NULL)
            msstable[i]->init(db);
    }
    for (i = 0; mdstable[i] != NULL; i++) {
        if (mdstable[i]->init != NULL)
            mdstable[i]->init(db);
    }
    for (i = 0; plsstable[i] != NULL; i++) {
        if (plsstable[i]->init != NULL)
            plsstable[i]->init(db);
    }
    rc = sql_lock(db, 3);
    if (rc != -1)
        rc = sql_exec(db, 0, "DELETE FROM browse;", NULL, 0, NULL);
    if (rc != -1)
        rc = sql_exec(db, 0, "DELETE FROM nowplaying;", NULL, 0, NULL);
    if (rc != -1)
        rc = sql_exec(db, 0, "UPDATE trksessions   SET tvcomplete=0 WHERE trksessionid NOT IN       (SELECT trksessionid          FROM controlcontexts);", NULL, 0, NULL);
    if (rc != -1)
        rc = sql_exec(db, 0, "DELETE  FROM trksessionview WHERE trksessionid IN       (SELECT trksessionid          FROM trksessions         WHERE tvcomplete=0);", NULL, 0, NULL);
    if (rc != -1)
        sql_commit(db);
    else
        sql_rollback(db);
    now = SYSPAGE_ENTRY(qtime)->nsec;
    if (sql_exec(db, 0, "SELECT max(lastseen), max(last_sync)  FROM mediastores;", NULL, 0, &res) != -1) {
        if (qdb_cell(res, 0, 0) != NULL) {
            v = *(uint64_t *)qdb_cell(res, 0, 0);
            if (v > mmpl_time_offset + now)
                mmpl_time_offset = v - now;
        }
        if (qdb_cell(res, 0, 1) != NULL) {
            v = *(uint64_t *)qdb_cell(res, 0, 1);
            if (v > mmpl_time_offset + now)
                mmpl_time_offset = v - now;
        }
        qdb_freeresult(res);
    }
    if (sql_exec(db, 0, "SELECT max(last_sync), max(date_added)  FROM library;", NULL, 0, &res) != -1) {
        if (qdb_cell(res, 0, 0) != NULL) {
            v = *(uint64_t *)qdb_cell(res, 0, 0);
            if (v > mmpl_time_offset + now)
                mmpl_time_offset = v - now;
        }
        if (qdb_cell(res, 0, 1) != NULL) {
            v = *(uint64_t *)qdb_cell(res, 0, 1);
            if (v > mmpl_time_offset + now)
                mmpl_time_offset = v - now;
        }
        qdb_freeresult(res);
    }
    if (sql_exec(db, 0, "SELECT max(last_sync)  FROM folders;", NULL, 0, &res) != -1) {
        if (qdb_cell(res, 0, 0) != NULL) {
            v = *(uint64_t *)qdb_cell(res, 0, 0);
            if (v > mmpl_time_offset + now)
                mmpl_time_offset = v - now;
        }
        qdb_freeresult(res);
    }
    return 0;
}

int mmpl_disconnect(struct mme_db *db)
{
    MME_VLOG(1, 5, "mmpl_disconnect", 408, 2, "Thread %d disconnecting from database.", pthread_self());
    if (qdb_disconnect(db->hdl) == -1)
        return -1;
    return 1;
}

int mmpl_free_mediastore(struct mmpl_ms *ms)
{
    if (ms->mountpath != NULL) {
        free(ms->mountpath);
        ms->mountpath = NULL;
    }
    if (ms->name != NULL) {
        free(ms->name);
        ms->name = NULL;
    }
    if (ms->ident != NULL) {
        free(ms->ident);
        ms->ident = NULL;
    }
    return 1;
}

const char *mmpl_limit_str = " LIMIT ";

int mmpl_qdb_statement(void *hdl, const char *sql, ...)
{
    va_list ap;
    int total = 0;
    char *buf;
    char *end;
    char *p;
    char *stmt;
    int rc;
    int n;

    va_start(ap, sql);
    buf = malloc(strlen(sql) + strlen(mmpl_limit_str) + 16);
    if (buf == NULL) {
        MME_LOG(2, "mmpl_qdb_statement", 472, 0, "Unable to determine statement length: %s (%d).", strerror(errno), errno);
        return -1;
    }
    strcpy(buf, sql);
    end = buf + strlen(buf) - 1;
    if (*end != ';') {
        MME_LOG(2, "mmpl_qdb_statement", 484, 0, "Badly formatted input string; final character not ';'.");
        free(buf);
        errno = EINVAL;
        return -1;
    }
    p = end - 1;
    if (*p != ')')
        p = end;
    *p = '\0';
    strcat(buf, mmpl_limit_str);
    sprintf(buf + strlen(buf), "%d", 600);
    if (p != end)
        strcat(buf, ")");
    strcat(buf, ";");
    stmt = qdb_vmprintf(buf, ap);
    if (stmt == NULL) {
        MME_LOG(2, "mmpl_qdb_statement", 524, 0, "Error formatting statement.");
        free(buf);
        return -1;
    }
    MME_VLOG(7, 5, "mmpl_qdb_statement", 533, 8, "Executing QDB statement \"%s\".", stmt);
    do {
        rc = qdb_statement(hdl, "%s", stmt);
        if (rc == -1)
            break;
        n = qdb_rowchanges(hdl, NULL);
        total += n;
    } while (n == 600);
    free(stmt);
    free(buf);
    return rc == -1 ? rc : total;
}

int mmpl_set_files_permanent(struct mme_db *db, char permanent, const char *fids)
{
    unsigned perm = permanent != 0;
    int rc;
    char *msg;

    rc = sql_lock(db, 4);
    if (rc != -1)
        rc = qdb_statement(db->hdl, "UPDATE library_extra SET permanent=%u WHERE fid IN (%s);", perm, fids);
    if (rc != -1) {
        do { sql_commit(db); } while (0);
    } else {
        msg = qdb_geterrmsg(db->hdl);
        MME_LOG(0xab, "mmpl_set_files_permanent", 593, 0, "Could not update fid with permanent(%u).  Statement='%s' (qdb error: %s)", perm, fids, msg ? msg : "null");
        sql_rollback(db);
        return -1;
    }
    return 0;
}
