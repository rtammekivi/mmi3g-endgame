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

extern struct mss_plugin *msstable[];
extern struct mds_plugin **mdstable;

struct mss_plugin *getMssPlugin(const char *name);

uint64_t mmpl_lib_lookupField(void **db, int field, const char *value)
{
    const char *idcol;
    const char *col;
    const char *table;
    unsigned max;
    char *name;
    void *res;
    int rc;
    int locked;
    uint64_t id;

    max = 0;
    if (value == NULL || *value == '\0')
        return 1;
    switch (field) {
    case 0:
        idcol = "artist_id";
        col = "artist";
        table = "library_artists";
        max = metadata_string_max_artist;
        break;
    case 1:
        idcol = "album_id";
        col = "album";
        table = "library_albums";
        max = metadata_string_max_album;
        break;
    case 2:
        idcol = "genre_id";
        col = "genre";
        table = "library_genres";
        max = metadata_string_max_genre;
        break;
    case 3:
        idcol = "composer_id";
        col = "composer";
        table = "library_composers";
        max = metadata_string_max_composer;
        break;
    case 4:
        idcol = "category_id";
        col = "category";
        table = "library_categories";
        max = metadata_string_max_category;
        break;
    case 5:
        idcol = "language_id";
        col = "language";
        table = "library_languages";
        break;
    case 6:
        idcol = "conductor_id";
        col = "conductor";
        table = "library_conductors";
        max = metadata_string_max_conductor;
        break;
    case 7:
        idcol = "soloist_id";
        col = "soloist";
        table = "library_soloists";
        max = metadata_string_max_soloist;
        break;
    case 8:
        idcol = "ensemble_id";
        col = "ensemble";
        table = "library_ensembles";
        max = metadata_string_max_ensemble;
        break;
    case 9:
        idcol = "opus_id";
        col = "opus";
        table = "library_opus";
        max = metadata_string_max_opus;
        break;
    default:
        errno = EINVAL;
        return 1;
    }
    name = strdup(value);
    if (name == NULL) {
        MME_LOG(1, "mmpl_lib_lookupField", 2453, 0, "Could not allocate memeory for limiting name");
        return 1;
    }
    if (max != 0 && max < strlen(name))
        name[max] = '\0';
    if (qdb_statement(*db, "SELECT %s FROM %s WHERE %s='%q';", idcol, table, col, name) == -1) {
        QDB_LOG("mmpl_lib_lookupField", 2464, *db, "Could not query %s from table %s (qdb error: %s)", col, table);
        free(name);
        return 1;
    }
    if ((res = qdb_getresult(*db)) == NULL) {
        free(name);
        return 1;
    }
    if (qdb_rows(res) <= 0) {
        qdb_freeresult(res);
        rc = 0;
        locked = 0;
        if (qdb_gettransstate(*db) == 0) {
            rc = sql_lock(db, 3);
            locked = 1;
        }
        if (rc != -1)
            rc = qdb_statement(*db, "INSERT INTO %s (%s) values('%q');", table, col, name);
        if (rc == -1) {
            free(name);
            if (locked)
                sql_rollback(db);
            return 1;
        }
        if (locked)
            sql_commit(db);
        id = qdb_last_insert_rowid(*db, 0);
    } else {
        id = *(uint64_t *)qdb_cell(res, 0, 0);
        qdb_freeresult(res);
    }
    free(name);
    return id;
}

struct mss_plugin *getMssPluginByMsid(void *db, uint64_t msid)
{
    char name[20];
    struct sql_arg args[1];
    void *res;

    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &msid;
    if (sql_exec(db, 85, "SELECT mssname  FROM mediastores WHERE msid=?1;", args, 1, &res) != -1) {
        if (qdb_rows(res) == 1) {
            strncpy(name, qdb_cell(res, 0, 0), 20);
            qdb_freeresult(res);
            return getMssPlugin(name);
        }
        MME_LOG(2, "getMssPluginByMsid", 2535, 0, "Could not get mssname for msid %llu.  Incorrect number of rows", msid);
        qdb_freeresult(res);
    }
    return NULL;
}

struct mss_plugin *getMssPlugin(const char *name)
{
    int i;

    for (i = 0; msstable[i] != NULL; i++)
        if (strncmp(msstable[i]->name, name, 20) == 0)
            return msstable[i];
    return NULL;
}

struct mds_plugin *getMdsPlugin(void *db, void *mss, int type, const char *ext, uint64_t msid, char metadata)
{
    int best;
    struct mds_plugin *plugin;
    struct mds_plugin *p;
    int i;
    int r;

    best = 0;
    plugin = NULL;
    for (i = 0; mdstable[i] != NULL; i++) {
        if ((metadata && (p = mdstable[i])->metadata) || (!metadata && (p = mdstable[i])->sync)) {
            do {
                r = p->getRating(db, mss, type, ext, msid);
            } while (0);
            if (r != 0 && r >= best) {
                do {
                    plugin = mdstable[i];
                    best = r;
                } while (0);
            }
        }
    }
    return plugin;
}
