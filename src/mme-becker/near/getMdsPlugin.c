#include "mmeint.h"

int qdb_statement(void *hdl, const char *fmt, ...);
void *qdb_getresult(void *hdl);
char *qdb_geterrmsg(void *hdl);
int qdb_gettransstate(void *hdl);
int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
uint64_t qdb_last_insert_rowid(void *hdl, void *res);
int sql_lock(void *db, int mode);
int sql_commit(void *db);
int sql_rollback(void *db);

#define QDB_LOG(fn, line, hdl, fmt, args...) do { char *_e = qdb_geterrmsg(hdl); mme_log(171, fn, line, 0, fmt, args, _e ? _e : (const char *)0x08209fc8); } while (0)

extern unsigned short metadata_string_max_artist;
extern unsigned short metadata_string_max_album;
extern unsigned short metadata_string_max_genre;
extern unsigned short metadata_string_max_composer;
extern unsigned short metadata_string_max_category;
extern unsigned short metadata_string_max_conductor;
extern unsigned short metadata_string_max_soloist;
extern unsigned short metadata_string_max_ensemble;
extern unsigned short metadata_string_max_opus;

struct mss_plugin {
    const char *name;
};

struct mds_plugin {
    const char *name;
    int pad4[2];
    int (*getRating)(void *db, void *mss, int type, const char *ext, uint64_t msid);
    int metadata;
    int sync;
};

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

extern struct mss_plugin *msstable[];
extern struct mds_plugin **mdstable;
extern struct plss_plugin *plsstable[];
extern struct browser_plugin *browserstable[];

struct mss_plugin *getMssPlugin(const char *name);

struct mds_plugin *getMdsPlugin(void *db, void *mss, int type, const char *ext, uint64_t msid, char metadata)
{
    int best;
    struct mds_plugin *plugin;
    int i;
    int r;

    best = 0;
    plugin = NULL;
    for (i = 0; mdstable[i] != NULL; i++) {
        if ((metadata && mdstable[i]->metadata) || (!metadata && mdstable[i]->sync)) {
            r = mdstable[i]->getRating(db, mss, type, ext, msid);
            if (r != 0 && r >= best) {
                plugin = mdstable[i];
                best = r;
            }
        }
    }
    return plugin;
}

