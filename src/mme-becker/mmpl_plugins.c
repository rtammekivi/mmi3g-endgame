#include "mmeint.h"

int qdb_statement(void *hdl, const char *fmt, ...);
void *qdb_getresult(void *hdl);
char *qdb_geterrmsg(void *hdl);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);

#define QDB_LOG(fn, line, hdl, fmt, args...) do { char *_e = qdb_geterrmsg(hdl); mme_log(171, fn, line, 0, fmt, args, _e ? _e : (const char *)0x08209fc8); } while (0)

struct plss_plugin {
    const char *name;
    int pad4[2];
    int (*getRating)(void *db, void *ops, uint64_t msid, int a, uint64_t plid);
};

struct browser_plugin {
    const char *name;
    int pad4[2];
    int (*getRating)(void *db, int stype, uint64_t msid);
};

extern struct plss_plugin *plsstable[];
extern struct browser_plugin *browserstable[];

struct plss_plugin *getPlssPlugin(void *db, void *ops, uint64_t msid, int a, uint64_t plid)
{
    int best;
    struct plss_plugin *plugin;
    int i;
    int r;

    best = 0;
    plugin = NULL;
    for (i = 0; plsstable[i] != NULL; i++) {
        r = plsstable[i]->getRating(db, ops, msid, a, plid);
        if (r >= best) {
            plugin = plsstable[i];
            best = r;
        }
    }
    return plugin;
}

int getBrowserPluginIndex(void *db, int stype, uint64_t msid)
{
    int best;
    int index;
    int i;
    int r;

    best = 0;
    index = -1;
    for (i = 0; browserstable[i] != NULL; i++) {
        r = browserstable[i]->getRating(db, stype, msid);
        if (r >= best) {
            index = i;
            best = r;
        }
    }
    return index;
}

int mmpl_language_string_make(void **db, const char *col, int num, char *buf, int size)
{
    void *res;
    int rc;

    rc = qdb_statement(*db, "SELECT %s  FROM languages WHERE active=1;", col);
    if (rc == -1) {
        QDB_LOG("mmpl_language_string_make", 2641, *db, "Could not get %s from languages (qdb error: %s)", col);
        return -1;
    }
    if ((res = qdb_getresult(*db)) == NULL)
        return -1;
    if (qdb_cell(res, 0, 0) == NULL) {
        qdb_freeresult(res);
        MME_VLOG(4, 5, "mmpl_language_string_make", 2651, 5, "No string found for '%s'.", col);
        return -1;
    }
    rc = snprintf(buf, size, "%s%d", (char *)qdb_cell(res, 0, 0), num);
    qdb_freeresult(res);
    return rc;
}
