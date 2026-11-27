#include <alloca.h>
#include <pthread.h>
#include <regex.h>
#include <sched.h>
#include <sys/stat.h>
#include "mmeint.h"

struct mmpl_db {
    void *hdl;
    char pad4[0x584];
};

struct browse_session {
    uint64_t msid;
    struct browse_session *next;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    char connected;
    struct mmpl_db db;
    struct mmpl_db db2;
    pthread_t tid;
    int plugin;
    int stype;
    char busy;
    char cancel;
    char mountpath[4000];
};

struct browse_client {
    char pad0[0x78];
    uint64_t ntfy;
};

struct browse_handle {
    char pad0[24];
    struct browse_client *client;
    int pad28;
    struct browse_session s;
};

struct browse_args {
    int pad0;
    int pad4;
    struct browse_session *s;
    char path[4000];
    int padfac;
    uint64_t bid;
    uint64_t ntfy;
    uint64_t stype;
};

struct browser_ops {
    const char *name;
    int version;
    int (*init)(void);
    int (*getRating)(void *db, int type);
    int (*getCapabilities)(void *db, uint64_t msid, uint64_t *caps);
    void *(*list)(void *arg);
    int (*button)(struct browse_session *s, uint64_t bid, int button);
};

extern pthread_mutex_t browse_mutex;
extern struct browse_session *browse_sessions;
extern regex_t *skip_re;
extern const char s_error_executing[] __asm__("s_082059c4");
extern const char s_error_getting_result[] __asm__("s_082059d4");
extern const char s_root[] __asm__("s_08205934");

extern const char *mmedb;
extern int sync_prio;
extern struct browser_ops *browserstable[];

int mmpl_connect(void *db, const char *name);
int mmpl_disconnect(void *db);
int qdb_statement(void *hdl, const char *fmt, ...);
void *qdb_getresult(void *hdl);
int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
char *qdb_geterrmsg(void *hdl);
uint64_t qdb_last_insert_rowid(void *hdl, void *res);
int getBrowserPluginIndex(struct mmpl_db *db, int stype, uint64_t msid);
int browse_getminbid(struct mmpl_db *db, uint64_t msid, uint64_t *bid);
int browse_list(struct browse_handle *b, uint64_t bid);
int browse_getpath(struct mmpl_db *db, uint64_t bid, char *path, int size);
int browse_cancel(struct browse_session *s, int lock);
int browse_getbid(struct mmpl_db *db, uint64_t msid, const char *name, uint64_t parent, uint64_t *bid)
{
    void *res;
    uint64_t *v;
    char *err;
    int rc;

    *bid = 0;
    if (parent == 0)
        rc = qdb_statement(db->hdl, "SELECT min(bid) FROM browse WHERE msid=%lld LIMIT 1;", msid);
    else
        rc = qdb_statement(db->hdl, "SELECT bid FROM browse WHERE msid=%lld AND parent=%lld AND filesysname='%q' LIMIT 1;", msid, parent, name);
    if (rc == -1) {
        err = qdb_geterrmsg(db->hdl);
        MME_LOG(2, "browse_getbid", 576, 0, "Error.  %s", err);
        return -1;
    }
    res = qdb_getresult(db->hdl);
    if (res == NULL) {
        err = qdb_geterrmsg(db->hdl);
        MME_LOG(2, "browse_getbid", 581, 0, "Error.  %s", err);
        return -1;
    }
    if (qdb_rows(res) != 1) {
        qdb_freeresult(res);
        return 0;
    }
    v = qdb_cell(res, 0, 0);
    if (v == NULL) {
        qdb_freeresult(res);
        MME_LOG(2, "browse_getbid", 599, 0, "Error. Browse table probably empty (no / entry)");
        return -1;
    }
    *bid = *v;
    qdb_freeresult(res);
    return 1;
}

int browse_back(struct browse_handle *b, uint64_t bid, uint64_t *parent)
{
    void *res;

    if (browse_cancel(&b->s, 1) == -1)
        return -1;
    if (bid == 0) {
        *parent = 0;
        return -1;
    }
    if (qdb_statement(b->s.db.hdl, "SELECT parent FROM browse WHERE bid=%lld AND msid=%lld;", bid, b->s.msid) == -1) {
        MME_LOG(2, "browse_back", 639, 0, s_error_executing);
        return -1;
    }
    res = qdb_getresult(b->s.db.hdl);
    if (res == NULL) {
        MME_LOG(2, "browse_back", 644, 0, s_error_getting_result);
        return -1;
    }
    if (qdb_rows(res) <= 0) {
        MME_LOG(2, "browse_back", 648, 0, s_error_getting_result);
        qdb_freeresult(res);
        return -1;
    }
    *parent = *(uint64_t *)qdb_cell(res, 0, 0);
    qdb_freeresult(res);
    return browse_list(b, *parent);
}

int browse_getpath(struct mmpl_db *db, uint64_t bid, char *path, int size)
{
    char *tmp;
    int depth;
    uint64_t cur;
    void *res;
    char *name;
    char *p;

    if (size <= 1) {
        errno = EINVAL;
        return -1;
    }
    tmp = alloca(size);
    if (tmp == NULL) {
        errno = ENOMEM;
        return -1;
    }
    *path = '\0';
    cur = bid;
    depth = 0;
    for (;;) {
        if (qdb_statement(db->hdl, "SELECT filesysname, parent FROM browse WHERE bid=%lld;", cur) == -1) {
            MME_LOG(2, "browse_getpath", 689, 0, "Could not exec. bid = %lld;", bid);
            return -1;
        }
        res = qdb_getresult(db->hdl);
        if (res == NULL) {
            MME_LOG(2, "browse_getpath", 694, 0, "Could not get result for path. bid = %lld;", bid);
            return -1;
        }
        if (qdb_rows(res) != 1) {
            MME_LOG(2, "browse_getpath", 698, 0, "Error reading result for path. bid = %lld;", bid);
            qdb_freeresult(res);
            return -1;
        }
        name = qdb_cell(res, 0, 0);
        if (strcmp(s_root, name) == 0) {
            qdb_freeresult(res);
            if (verbose > 2)
                MME_LOG(5, "browse_getpath", 710, 3, "Finished getting results for path. bid = %lld; dir='%s'", bid, path);
            return 1;
        }
        cur = *(uint64_t *)qdb_cell(res, 0, 1);
        if (depth == 0) {
            p = memccpy(path, name, 0, size);
        } else {
            memccpy(tmp, path, 0, size);
            p = snprintf(path, size, "%s/%s", name, tmp) >= size ? NULL : path;
        }
        qdb_freeresult(res);
        if (p == NULL) {
            MME_LOG(2, "browse_getpath", 728, 0, "Not enough space to store path");
            return -1;
        }
        depth++;
    }
}

int browse_button(struct browse_handle *b, uint64_t bid, int button)
{
    if (browserstable[b->s.plugin]->button(&b->s, bid, button) == -1) {
        MME_LOG(2, "browse_button", 760, 0, "Browser plugin %d failed to accept button press %d on bid %lld", b->s.plugin, button, bid);
        return -1;
    }
    return 1;
}

int browse_cancel_msid(uint64_t msid)
{
    struct browse_session *s;
    int rc;

    rc = pthread_mutex_lock(&browse_mutex);
    if (rc != 0) {
        errno = rc;
        return -1;
    }
    for (s = browse_sessions; s != NULL; s = s->next)
        if (s->msid == msid)
            browse_cancel(s, 1);
    pthread_mutex_unlock(&browse_mutex);
    return 1;
}

int browse_setup_skip_file(const char *pattern)
{
    char err[512];
    int rc;

    skip_re = malloc(sizeof *skip_re);
    if (skip_re == NULL) {
        MME_LOG(2, "browse_setup_skip_file", 804, 0, "Malloc failure, %s", strerror(errno));
    } else {
        rc = regcomp(skip_re, pattern, REG_EXTENDED | REG_NOSUB);
        if (rc == 0)
            return 0;
        regerror(rc, skip_re, err, sizeof err);
        mme_log(2, "browse_setup_skip_file", 811, 0, "Regex error %s", err);
        do { free(skip_re); skip_re = NULL; } while (0);
    }
    return -1;
}

int browse_skip_file(const char *name)
{
    if (name[0] == '.' && (name[1] == '\0' || (name[1] == '.' && name[2] == '\0')))
        return 1;
    if (skip_re == NULL)
        return 0;
    if (regexec(skip_re, name, 0, NULL, 0) == 0)
        return 1;
    return 0;
}
