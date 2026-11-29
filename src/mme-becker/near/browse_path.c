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

static regex_t *skip_re = NULL;
static pthread_mutex_t browse_mutex = PTHREAD_MUTEX_INITIALIZER;
static struct browse_session *browse_sessions = NULL;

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
static int browse_getbid(struct mmpl_db *db, uint64_t msid, const char *name, uint64_t parent, uint64_t *bid);

static int browse_cancel(struct browse_session *s, int lock)
{
    int rc;

    if (lock)
        rc = pthread_mutex_lock(&s->mutex);
    else
        rc = 0;
    if (rc != 0)
        return -1;
    s->cancel = 1;
    while (s->busy && pthread_cond_wait(&s->cond, &s->mutex) == 0)
        ;
    s->cancel = 0;
    if (lock)
        pthread_mutex_unlock(&s->mutex);
    return 1;
}

int browse_start(struct browse_handle *b, uint64_t msid)
{
    uint64_t minbid;
    int stype;
    void *res;
    int rc;

    if (b->s.msid != 0) {
        MME_LOG(2, "browse_start", 104, 0, "Client starting to browse msid %lld before ending a previous one on %lld", msid, b->s.msid);
        return -1;
    }
    if (!b->s.connected) {
        if (mmpl_connect(&b->s.db, mmedb) == -1) {
            MME_LOG(1, "browse_start", 111, 0, "Could not connect to MME database");
            return -1;
        }
        if (mmpl_connect(&b->s.db2, mmedb) == -1) {
            MME_LOG(1, "browse_start", 116, 0, "Could not connect to MME database");
            mmpl_disconnect(&b->s.db);
            return -1;
        }
        b->s.connected = 1;
    }
    if (qdb_statement(b->s.db.hdl, "SELECT storage_type,mountpath FROM mediastores WHERE msid=%lld AND active=1;", msid) == -1) {
        MME_LOG(2, "browse_start", 130, 0, "Could not determine storage type for msid %lld when browsing;", msid);
        return -1;
    }
    res = qdb_getresult(b->s.db.hdl);
    if (res == NULL) {
        MME_LOG(2, "browse_start", 137, 0, "Could not determine storage type for msid %lld when browsing;", msid);
        return -1;
    }
    if (qdb_rows(res) != 1) {
        if (verbose > 0)
            MME_LOG(3, "browse_start", 143, 1, "msid %lld could not be found for browsing or it is unavailable;", msid);
        qdb_freeresult(res);
        errno = EINVAL;
        return -1;
    }
    stype = *(int *)qdb_cell(res, 0, 0);
    strncpy(b->s.mountpath, qdb_cell(res, 0, 1), sizeof b->s.mountpath);
    qdb_freeresult(res);
    b->s.plugin = getBrowserPluginIndex(&b->s.db, stype, msid);
    if (b->s.plugin == -1) {
        MME_LOG(2, "browse_start", 158, 0, "Could not find a browse plugin for msid %lld of type %d;", msid, stype);
        return -1;
    }
    b->s.msid = msid;
    b->s.stype = stype;
    rc = pthread_mutex_lock(&browse_mutex);
    if (rc != 0) {
        errno = rc;
        return -1;
    }
    if (b->s.next == NULL) {
        b->s.next = browse_sessions;
        browse_sessions = &b->s;
    }
    pthread_mutex_unlock(&browse_mutex);
    if (browse_getminbid(&b->s.db, msid, &minbid) == -1) {
        MME_LOG(2, "browse_start", 186, 0, "Could not get min bid.  Failed to start browsing msid %lld", msid);
        return -1;
    }
    return 1;
}

int browse_getminbid(struct mmpl_db *db, uint64_t msid, uint64_t *bid)
{
    void *res;
    char *err;

    if (qdb_statement(db->hdl, "SELECT min(bid) FROM browse WHERE msid=%lld;", msid) == -1) {
        do {
            err = qdb_geterrmsg(db->hdl);
            mme_log(171, "browse_getminbid", 201, 0, "Could not get the min bid for msid %lld (qdb error: %s)", msid, err ? err : "null");
        } while (0);
        return -1;
    }
    res = qdb_getresult(db->hdl);
    if (res == NULL) {
        do {
            err = qdb_geterrmsg(db->hdl);
            mme_log(171, "browse_getminbid", 206, 0, "Could not get the min bid for msid %lld (qdb error: %s)", msid, err ? err : "null");
        } while (0);
        return -1;
    }
    if (qdb_rows(res) == 0 || qdb_cell(res, 0, 0) == NULL)
        *bid = 0;
    else
        *bid = *(uint64_t *)qdb_cell(res, 0, 0);
    qdb_freeresult(res);
    if (*bid == 0) {
        if (qdb_statement(db->hdl, "INSERT INTO browse(msid, parent, btype, filesysname) VALUES(%lld, 0, %d, '/');", msid, 1) == -1) {
            do {
                err = qdb_geterrmsg(db->hdl);
                mme_log(171, "browse_getminbid", 222, 0, "Could not insert '/' bid  for msid %lld (qdb error: %s)", msid, err ? err : "null");
            } while (0);
            return -1;
        }
        *bid = qdb_last_insert_rowid(db->hdl, NULL);
    }
    return 0;
}

int browse_end(struct browse_handle *b)
{
    struct browse_session **pp;
    int rc;

    rc = browse_cancel(&b->s, 1);
    if (rc == -1)
        return rc;
    rc = pthread_mutex_lock(&browse_mutex);
    if (rc != 0) {
        b->s.msid = 0;
        errno = rc;
        return -1;
    }
    for (pp = &browse_sessions; *pp != NULL; pp = &(*pp)->next) {
        if (*pp == &b->s) {
            *pp = (*pp)->next;
            break;
        }
    }
    pthread_mutex_unlock(&browse_mutex);
    b->s.msid = 0;
    return 1;
}

int browse_list(struct browse_handle *b, uint64_t bid)
{
    pthread_attr_t attr;
    struct sched_param param;
    struct sql_arg arg;
    void *res;
    int policy;
    struct browse_args *args;
    uint64_t stype;
    char *err;
    int rc;

    if (bid == 0 || b->s.msid == 0) {
        errno = EINVAL;
        return -1;
    }
    arg.idx = 1;
    arg.type = 1;
    arg.len = 8;
    arg.data = &bid;
    if (sql_exec(&b->s.db, 0x9e, "SELECT storage_type FROM mediastores WHERE msid=(SELECT msid FROM browse WHERE bid=?1)   AND active=1 LIMIT 1;", &arg, 1, &res) == -1) {
        err = qdb_geterrmsg(b->s.db.hdl);
        MME_LOG(171, "browse_list", 305, 0, "Could not get msid from bid %lld (qdb error: %s)", bid, err ? err : "null");
        return -1;
    }
    if (qdb_rows(res) != 1) {
        if (verbose > 0)
            MME_LOG(3, "browse_list", 311, 1, "bid %lld references an invalid mediastore.  Not listing.", bid);
        qdb_freeresult(res);
        return -1;
    }
    stype = *(uint64_t *)qdb_cell(res, 0, 0);
    qdb_freeresult(res);
    args = calloc(1, sizeof *args);
    if (args == NULL) {
        MME_LOG(1, "browse_list", 321, 0, "Could not allocate args\n");
        return -1;
    }
    args->s = &b->s;
    args->bid = bid;
    args->ntfy = b->client->ntfy;
    args->stype = stype;
    rc = browse_getpath(&b->s.db, bid, args->path, sizeof args->path);
    if (rc == -1) {
        free(args);
        return -1;
    }
    rc = pthread_mutex_lock(&browse_mutex);
    if (rc != 0) {
        free(args);
        errno = rc;
        return -1;
    }
    rc = pthread_mutex_lock(&b->s.mutex);
    if (rc != 0) {
        pthread_mutex_unlock(&browse_mutex);
        free(args);
        return -1;
    }
    rc = browse_cancel(&b->s, 0);
    if (rc == -1) {
        pthread_mutex_unlock(&browse_mutex);
        pthread_mutex_unlock(&b->s.mutex);
        free(args);
        return -1;
    }
    b->s.busy = 1;
    pthread_mutex_unlock(&browse_mutex);
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    if (sync_prio != 0) {
        rc = pthread_getschedparam(pthread_self(), &policy, &param);
        if (rc != 0) {
            if (verbose > 0)
                MME_LOG(3, "browse_list", 386, 1, "Error getting scheduling; cannot adjust browse/sync priority: %s (%d).", strerror(rc), rc);
        } else {
            param.sched_priority = sync_prio;
            rc = pthread_attr_setschedparam(&attr, &param);
            if (rc != 0) {
                if (verbose > 0)
                    MME_LOG(3, "browse_list", 392, 1, "Error setting browse/sync priority to %d: %s (%d).", sync_prio, strerror(rc), rc);
            } else {
                rc = pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
                if (rc != 0 && verbose > 0)
                    MME_LOG(3, "browse_list", 400, 1, "Error setting browse/sync thread attributes to explicit: %s (%d).", strerror(rc), rc);
            }
        }
    }
    rc = pthread_create(&b->s.tid, &attr, browserstable[b->s.plugin]->list, args);
    if (rc != 0)
        b->s.busy = 0;
    pthread_mutex_unlock(&b->s.mutex);
    return rc != 0 ? -1 : 1;
}

int browse_path(struct browse_handle *b, uint64_t msid, char *path, volatile uint64_t parent, uint64_t *bidout)
{
    struct stat64 st;
    uint64_t bid;
    char *save;
    uint64_t newbid;
    void *res = NULL;
    char *tok;
    int rc;

    if (*path != '/') {
        errno = ENOTSUP;
        return -1;
    }
    if (parent == 0) {
        rc = browse_getbid(&b->s.db, msid, "/", 0, &bid);
        if (rc == -1) {
            MME_LOG(2, "browse_path", 462, 0, "Could not find the bid for msid=%lld, parent=0, name=/", msid);
            goto out;
        }
    }
    if (parent == 0 && strncmp(path, "/", 1) != 0) {
        *bidout = bid;
        goto list;
    }
    if (qdb_statement(b->s.db.hdl, "SELECT mountpath || '%q' AS fullpath FROM mediastores  WHERE msid=%lld;", path, msid) == -1) {
        MME_LOG(2, "browse_path", 480, 0, "error executing");
        return -1;
    }
    res = qdb_getresult(b->s.db.hdl);
    if (res == NULL) {
        MME_LOG(2, "browse_path", 485, 0, "error getting result");
        return -1;
    }
    if (qdb_rows(res) <= 0) {
        MME_LOG(2, "browse_path", 489, 0, "error getting result");
        qdb_freeresult(res);
        return -1;
    }
    rc = stat64(qdb_cell(res, 0, 0), &st);
    qdb_freeresult(res);
    res = NULL;
    if (rc == -1) {
        errno = ENOENT;
        goto out;
    }
    if (!S_ISDIR(st.st_mode)) {
        errno = EINVAL;
        goto out;
    }
    rc = browse_getbid(&b->s.db, msid, "/", 0, &bid);
    if (rc == -1) {
        MME_LOG(2, "browse_path", 513, 0, "Could not find the bid for msid=%lld, parent=%d, name=%s", msid, 0, "/");
        goto out;
    }
    for (tok = strtok_r(path, "/", &save); tok != NULL; tok = strtok_r(NULL, "/", &save)) {
        rc = browse_getbid(&b->s.db, msid, tok, bid, &newbid);
        if (rc == 1) {
            bid = newbid;
        } else if (rc == 0) {
            rc = qdb_statement(b->s.db.hdl, "INSERT INTO browse(msid, parent, btype, filesysname)  VALUES(%lld, %lld, %d, '%q');", msid, bid, 1, tok);
            bid = qdb_last_insert_rowid(b->s.db.hdl, NULL);
            if (rc == -1 || bid == 0) {
                MME_LOG(2, "browse_path", 532, 0, "Could not insert new browse entry %s", tok);
                goto out;
            }
        } else {
            MME_LOG(2, "browse_path", 538, 0, "Could not find the bid for msid=%lld, parentid=%lld, name=%s", msid, bid, tok);
            goto out;
        }
    }
    *bidout = bid;
list:
    rc = browse_list(b, bid);
out:
    if (res)
        qdb_freeresult(res);
    return rc;
}

static int browse_getbid(struct mmpl_db *db, uint64_t msid, const char *name, uint64_t parent, uint64_t *bid)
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
        MME_LOG(2, "browse_back", 639, 0, "error executing");
        return -1;
    }
    res = qdb_getresult(b->s.db.hdl);
    if (res == NULL) {
        MME_LOG(2, "browse_back", 644, 0, "error getting result");
        return -1;
    }
    if (qdb_rows(res) <= 0) {
        MME_LOG(2, "browse_back", 648, 0, "error getting result");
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
        if (strcmp("/", name) == 0) {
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
        MME_LOG(2, "browse_setup_skip_file", 811, 0, "Regex error %s", err);
        free(skip_re);
        skip_re = NULL;
    }
    return -1;
}

int browse_skip_file(const char *name)
{
    if (name[0] == '.' && (name[1] == '\0' || (name[1] == '.' && name[2] == '\0')))
        return 1;
    if (skip_re != NULL) {
        if (regexec(skip_re, name, 0, NULL, 0) == 0)
            return 1;
    }
    return 0;
}
