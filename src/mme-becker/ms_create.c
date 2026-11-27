#include "mmeint.h"

#pragma pack(4)
struct mss_info {
    uint64_t msid;
    uint64_t storage_type;
    const char *mountpath;
    void *db;
    int pad24;
    void *plugin;
};
#pragma pack()

struct mss_plugin {
    char pad[40];
    int (*supported)(struct mss_info *info);
};

struct ms_cache {
    struct ms_cache *next;
    int pad4;
    uint64_t msid;
    char *id;
    char *name;
    char *path;
    char *mountpath;
    int state;
    void *mmdev;
    void *plugin;
    char *drvid;
    char *mssname;
    char *location;
    unsigned storage_type;
    unsigned slotid;
};

#define str_null ((const char *)0x0820e060)
extern const char str_empty[] __asm__("s_0820e678");
extern const char msg_caps_update_failed[] __asm__("s_0820ed50");
extern char option_undocumented_disable_play_file_and_device_fid;

char *qdb_geterrmsg(void *hdl);
uint64_t qdb_last_insert_rowid(void *hdl, void *res);
uint64_t mmpl_get_time_now(void);
struct mss_plugin *getMssPlugin(const char *name);
int mmpl_ms_updateCapabilities(void **db, uint64_t msid, uint64_t *caps);
int mmpl_createdevfid(void **db, uint64_t msid, const char *name, int type, int a, int b);

uint64_t ms_create(void **db, struct ms_cache *e)
{
    struct sql_arg args[10];
    struct mss_info info;
    uint64_t lastseen;
    uint64_t msid;
    uint64_t caps;
    struct mss_plugin *plugin;
    int supported;
    char *err;

    supported = 0;
    if (e->storage_type == 0) {
        MME_LOG(2, "ms_create", 2568, 0, "Media store with ID %llu has no storage type set.", e->msid);
        errno = EINVAL;
        return 0;
    }
    if (*e->path == '\0') {
        MME_LOG(2, "ms_create", 2574, 0, "Media store with ID %llu has no mountpath set.", e->msid);
        errno = EINVAL;
        return 0;
    }
    if (e->mssname != NULL) {
        plugin = getMssPlugin(e->mssname);
        if (plugin != NULL && plugin->supported != NULL) {
            info.mountpath = e->path;
            supported = plugin->supported(&info);
        } else
            supported = 1;
    }
    lastseen = mmpl_get_time_now();
    do {
        if (e->name != NULL) {
            args[0].idx = 1;
            args[0].type = 3;
            args[0].len = strlen(e->name);
            args[0].data = e->name;
        } else {
            args[0].idx = 1;
            args[0].type = 6;
            args[0].len = 0;
            args[0].data = NULL;
        }
    } while (0);
    args[1].idx = 2;
    args[1].type = 1;
    args[1].value = e->slotid;
    args[1].len = 8;
    args[1].data = &args[1].value;
    args[2].idx = 3;
    args[2].type = 1;
    args[2].value = supported == 1;
    args[2].len = 8;
    args[2].data = &args[2].value;
    args[3].idx = 4;
    args[3].type = 1;
    args[3].len = 8;
    args[3].data = &lastseen;
    args[4].idx = 5;
    args[4].type = 1;
    args[4].value = e->storage_type;
    args[4].len = 8;
    args[4].data = &args[4].value;
    do {
        if (e->id != NULL) {
            args[5].idx = 6;
            args[5].type = 3;
            args[5].len = strlen(e->id);
            args[5].data = e->id;
        } else {
            args[5].idx = 6;
            args[5].type = 6;
            args[5].len = 0;
            args[5].data = NULL;
        }
    } while (0);
    do {
        if (e->drvid != NULL) {
            args[6].idx = 7;
            args[6].type = 3;
            args[6].len = strlen(e->drvid);
            args[6].data = e->drvid;
        } else {
            args[6].idx = 7;
            args[6].type = 6;
            args[6].len = 0;
            args[6].data = NULL;
        }
    } while (0);
    args[7].idx = 8;
    args[7].type = 3;
    args[7].len = strlen(e->path);
    args[7].data = e->path;
    args[8].idx = 9;
    args[8].type = 3;
    args[8].len = strlen(e->location);
    args[8].data = e->location;
    if (e->mssname != NULL) {
        args[9].idx = 10;
        args[9].type = 3;
        args[9].len = strlen(e->mssname);
        args[9].data = e->mssname;
    } else {
        args[9].idx = 10;
        args[9].type = 3;
        args[9].len = 0;
        args[9].data = (void *)str_empty;
    }
    if (sql_exec(db, 0xec, "INSERT  INTO mediastores(name,slotid,supported,lastseen,storage_type,       identifier,driver_identifier,mountpath,location,mssname) VALUES(?1, ?2, ?3, ?4, ?5, ?6, ?7, ?8, ?9, ?10);", args, 10, NULL) == -1) {
        err = qdb_geterrmsg(*db);
        MME_LOG(171, "ms_create", 2616, 0, "Error inserting new mediastore entry: (qdb error: %s)", err ? err : str_null);
        return 0;
    }
    msid = qdb_last_insert_rowid(*db, 0);
    if (msid == 0) {
        MME_LOG(1, "ms_create", 2622, 0, "Inserting mediastore %s failed", e->name);
        return 0;
    }
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &msid;
    if (sql_exec(db, 0xed, "INSERT INTO folders(msid, foldername, basepath) VALUES(?1, '', '/');", args, 1, NULL) == -1)
        return 0;
    caps = 0;
    if (mmpl_ms_updateCapabilities(db, msid, &caps) == -1 && verbose > 0)
        MME_LOG(3, "ms_create", 2643, 1, msg_caps_update_failed, msid, strerror(errno), errno);
    if ((caps & 0x400) || (!option_undocumented_disable_play_file_and_device_fid && (caps & 0x2000)))
        mmpl_createdevfid(db, msid, e->name, 5, 0, 0);
    if (verbose > 1)
        MME_LOG(5, "ms_create", 2653, 2, "Created new media store entry at \"%s\" with ID %llu.", e->path, msid);
    return msid;
}
