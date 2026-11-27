#include "mmeint.h"

#pragma pack(4)
struct mss_info {
    uint64_t msid;
    uint64_t storage_type;
    const char *mountpath;
    void **db;
    int pad24;
    struct mss_plugin *plugin;
    char mssname[20];
};
#pragma pack()

struct mss_plugin {
    const char *name;
    char pad4[16];
    int (*get_name)(struct mss_info *info, char *name);
    char pad24[16];
    int (*supported)(struct mss_info *info);
};

struct ms_cache {
    struct ms_cache *next;
    int pad4;
    uint64_t msid;
    char *id;
    char *name;
    char *path;
    int pad28;
    int state;
    int pad36;
    struct mss_plugin *plugin;
    char *drvid;
    char *mssname;
    int pad52;
    unsigned storage_type;
};

int qdb_statement(void *hdl, const char *fmt, ...);
char *qdb_geterrmsg(void *hdl);
int mmpl_ms_getident(void **db, const char *path, unsigned *type, char *mssname, int mssname_len, char *ident, int ident_len);
struct mss_plugin *getMssPlugin(const char *name);
int ms_id_instance_get(const char *id) __asm__("FUN_08194a60");
int ms_id_instance_set(char **id, int instance) __asm__("FUN_08194ac0");

#define str_null ((const char *)0x0820e060)

int update_identifier(void **db, struct ms_cache *e) __asm__("FUN_08194ca0");

int update_identifier(void **db, struct ms_cache *e)
{
    struct mss_info info;
    char namebuf[128];
    char *id;
    char *name;
    int supported;
    int rc;
    int n;
    char *err;

    id = NULL;
    name = namebuf;
    supported = 1;
    info.db = db;
    info.mountpath = e->path;
    info.msid = e->msid;
    info.storage_type = e->storage_type;
    info.pad24 = 0;
    id = malloc(100);
    if (id == NULL) {
        MME_LOG(1, "update_identifier", 898, 0, "Unable to create media store identifier; out of memory.");
        return -1;
    }
    rc = mmpl_ms_getident(db, e->path, &e->storage_type, info.mssname, 20, id, 100);
    if (rc == -1) {
        free(id);
        return rc;
    }
    if (e->drvid != NULL) {
        n = ms_id_instance_get(e->drvid);
        if (n == -1) {
            MME_LOG(2, "update_identifier", 918, 0, "Unable to get media store instance value from driver identifier.");
            free(id);
            return -1;
        }
        if (n != 0) {
            rc = ms_id_instance_set(&id, n);
            if (rc == -1) {
                free(id);
                return rc;
            }
        }
    }
    info.plugin = getMssPlugin(info.mssname);
    if (info.plugin == NULL) {
        MME_LOG(1, "update_identifier", 936, 0, "Could not get an MSS for an active msid (%llu)", e->msid);
        free(id);
        return -1;
    }
    if (info.plugin->get_name(&info, namebuf) == -1) {
        if (verbose > 0)
            MME_LOG(3, "update_identifier", 944, 1, "MSS %s failed getting name for media store with ID %llu.", info.plugin->name, e->msid);
        name = NULL;
    }
    if (info.plugin->supported != NULL)
        supported = info.plugin->supported(&info);
    if (qdb_statement(*db, "UPDATE mediastores   SET identifier = '%q',       mssname = '%q',       storage_type = %u,       supported = %d,       name = %Q WHERE msid = %llu;", id, info.mssname, e->storage_type, supported == 1, name, e->msid) == -1) {
        do { err = qdb_geterrmsg(*db); mme_log(171, "update_identifier", 964, 0, "Unable to update identifier for media store with ID %llu: (qdb error: %s)", e->msid, err ? err : str_null); } while (0);
        free(id);
        return -1;
    }
    e->plugin = info.plugin;
    if (name != NULL) {
        free(e->name);
        e->name = strdup(name);
    }
    e->id = id;
    e->mssname = strdup(info.mssname);
    if (e->mssname == NULL) {
        MME_LOG(1, "update_identifier", 981, 0, "Unable to create media store mssname; out of memory.");
        return -1;
    }
    if (verbose > 3)
        MME_LOG(5, "update_identifier", 986, 4, "Set identifier of media store with ID %llu to \"%s\".", e->msid, e->id);
    return 0;
}

__asm__(".global s_0820e758\n\t.set s_0820e758, .LC1");
__asm__(".global s_0820e804\n\t.set s_0820e804, .LC4");
__asm__(".global s_0820e920\n\t.set s_0820e920, .LC7");
