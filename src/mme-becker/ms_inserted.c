#include "mmeint.h"
#include <fcntl.h>
#include <pthread.h>

struct mmdev_ms_info {
    char *drvid;
    unsigned rating;
    int state;
    unsigned storage_type;
    char *location;
    char *name;
};

struct mmdev_probe_info {
    const char *mountpath;
    const char *location;
    int slottype;
};

struct mmdev_handler {
    const char *name;
    char pad4[12];
    int (*probe)(struct mmdev_probe_info *info, struct mmdev_ms_info *res);
    int pad20;
    int (*getstate)(void *hdl, const char *path, uint64_t msid, int *state, char *location, int len);
};

struct mss_plugin;

#pragma pack(4)
struct mss_info {
    uint64_t msid;
    uint64_t storage_type;
    const char *mountpath;
    void *db;
    int pad24;
    struct mss_plugin *plugin;
};
#pragma pack()

struct mss_plugin {
    const char *name;
    char pad4[16];
    int (*getname)(struct mss_info *info, char *name);
};

struct ms_cache {
    struct ms_cache *next;
    int pad4;
    uint64_t msid;
    char *id;
    char *name;
    char *path;
    char *devpath;
    int state;
    struct mmdev_handler *mmdev;
    struct mss_plugin *plugin;
    char *drvid;
    char *mssname;
    char *location;
    unsigned storage_type;
    unsigned slotid;
    int pad64[2];
};

extern struct mmdev_handler *mmdevtable[];
extern pthread_mutex_t ms_cache_mux __asm__("d_0822bc20");
extern struct ms_cache *ms_cache_head __asm__("d_0822bc1c");
#define str_null ((const char *)0x0820e060)
extern const char str_empty[] __asm__("s_0820e678");
extern const char msg_lock_ms_cache[] __asm__("s_0820def0");
extern const char msg_no_id_mem[] __asm__("s_0820e758");
extern const char msg_mss_getname_failed[] __asm__("s_0820e804");
extern const char msg_no_mssname_mem[] __asm__("s_0820e920");
extern const char msg_ms_mss[] __asm__("s_0820ea64");
extern const char msg_ms_cache_entry[] __asm__("s_0820ef7c");
extern const char str_unset[] __asm__("s_0820efc0");
extern const char msg_ms_state_change_ctx[] __asm__("s_0820f1e8");

const char *mme_ms_state_str(int state);
char *qdb_geterrmsg(void *hdl);
int qdb_statement(void *hdl, const char *fmt, ...);
int qdb_rows(void *res);
int qdb_freeresult(void *res);
void *qdb_cell(void *res, int row, int col);
int mmpl_ms_getslottype(void *db, uint64_t slotid);
int mmpl_ms_getident(void *db, const char *path, unsigned *storage_type, char *mssname, int mssname_len, char *id, int id_len);
struct mss_plugin *getMssPlugin(const char *name);
struct mss_plugin *getMssPluginByMsid(void *db, uint64_t msid);
void mmdev_ms_info_free(struct mmdev_ms_info *info);
int mme_mediastore_change(uint64_t msid, int oldstate, int newstate);
int ms_devctl_path(int fd, char *path, int size) __asm__("FUN_081967e0");
int ms_cache_find_by_id(const char *id, struct ms_cache **out) __asm__("FUN_08193d60");
int ms_cache_find_by_drvid(const char *id, struct ms_cache **out) __asm__("FUN_08193dc0");
int ms_cache_add(struct ms_cache *e) __asm__("FUN_08193e20");
void ms_cache_free(struct ms_cache *e) __asm__("FUN_08193ec0");
int ms_state_change_internal(void **db, struct ms_cache *e, int newstate, const char *location, const char *mountpath, char startup, char autosync) __asm__("FUN_08196080");
int ms_available(void **db, struct ms_cache *e) __asm__("FUN_08197dc0");
int ms_find_create(void **db, struct ms_cache *e) __asm__("FUN_08197d40");

uint64_t ms_inserted(void **db, uint64_t slotid, const char *path, const char *location, const char *name, char startup, char autosync)
{
    char buf[4000];
    char locbuf[128];
    struct mmdev_ms_info best;
    struct mmdev_ms_info res;
    struct mmdev_probe_info info;
    struct sql_arg args[1];
    char namebuf[128];
    struct mss_info mi;
    char idbuf[100];
    char mssbuf[20];
    void *qres;
    struct ms_cache *found;
    int newstate;
    const char *mountpath;
    int rc;
    struct ms_cache *e;
    char activate;
    int existing;
    int fd;
    int *err;
    int i;
    struct ms_cache *p;
    int has_ids;
    const char *s;
    uint64_t msid;
    int oldstate;

    mountpath = path;
    memset(&info, 0, sizeof(info));
    rc = -1;
    e = NULL;
    newstate = 3;
    activate = 0;
    existing = 0;
    locbuf[0] = '\0';
    buf[0] = '\0';
    memset(&best, 0, sizeof(best));
    namebuf[0] = '\0';
    best.state = startup ? 3 : 2;
    if (verbose >= 0)
        MME_LOG(5, "ms_inserted", 3278, 0, "Media store at \"%s:%s\" is being inserted (state is %s).", path, location ? location : str_empty, mme_ms_state_str(best.state));
    fd = open64(path, O_RDONLY);
    if (fd == -1) {
        if (startup) {
            err = &errno;
            MME_LOG(2, "ms_inserted", 3311, 0, "Error opening \"%s\": %s (%d).", path, strerror(*err), *err);
            return 0;
        }
        if (verbose > 1)
            MME_LOG(5, "ms_inserted", 3319, 2, "Assuming insertion of available media store at startup at mountpath \"%s\".", path);
    } else {
        if (ms_devctl_path(fd, buf, 4000) == 0) {
            if (verbose > 1)
                MME_LOG(5, "ms_inserted", 3324, 2, "Using mountpath of \"%s\" for media store at \"%s\".", buf, path);
            mountpath = buf;
        }
        close(fd);
    }
    e = malloc(72);
    if (e == NULL) {
        err = &errno;
        MME_LOG(1, "ms_inserted", 3339, 0, "Unable to allocate memory for mediastore cache entry: %s (%d).", strerror(*err), *err);
        return 0;
    }
    memset(e, 0, 72);
    do {
        e->location = strdup(str_empty);
        if (e->location == NULL)
            MME_LOG(1, "ms_inserted", 3347, 0, "Unable to allocate memory for old media location: no memory.");
    } while (0);
    info.mountpath = mountpath;
    info.location = location;
    info.slottype = mmpl_ms_getslottype(db, slotid);
    for (i = 0; mmdevtable[i] != NULL; i++) {
        memset(&res, 0, sizeof(res));
        rc = mmdevtable[i]->probe(&info, &res);
        if (rc == -1) {
            if (verbose > 2)
                MME_LOG(3, "ms_inserted", 3365, 3, "mmdev plugin \"%s\" returned error on probe.", mmdevtable[i]->name);
        } else {
            if (verbose > 2)
                MME_LOG(5, "ms_inserted", 3372, 3, "mmdev plugin \"%s\" rated \"%s\" %u.", mmdevtable[i]->name, mountpath, res.rating);
            if (res.rating != 0 && res.rating >= best.rating) {
                if (verbose > 2)
                    MME_LOG(5, "ms_inserted", 3376, 3, "Caching info from mmdev plugin \"%s\" (rating %u).", mmdevtable[i]->name, res.rating);
                mmdev_ms_info_free(&best);
                e->mmdev = mmdevtable[i];
                best = res;
            } else
                mmdev_ms_info_free(&res);
        }
    }
    do {
        e->path = strdup(mountpath);
        if (e->path == NULL)
            MME_LOG(1, "ms_inserted", 3390, 0, "Unable to allocate media store path; no memory.");
    } while (0);
    if (mountpath == buf) {
        do {
            e->devpath = strdup(path);
            if (e->devpath == NULL)
                MME_LOG(1, "ms_inserted", 3399, 0, "Unable to allocate media store device path; no memory.");
        } while (0);
    }
    do {
        e->name = NULL;
        if (name != NULL && *name != '\0')
            e->name = strdup(name);
        else if (best.name != NULL)
            e->name = strdup(best.name);
        if (e->name == NULL && ((name != NULL && *name != '\0') || best.name != NULL))
            MME_LOG(1, "ms_inserted", 3414, 0, "Unable to allocate media store name; no memory.");
    } while (0);
    newstate = best.state;
    e->drvid = best.drvid != NULL ? strdup(best.drvid) : NULL;
    if (best.drvid != NULL && e->drvid == NULL)
        MME_LOG(1, "ms_inserted", 3422, 0, "Unable to allocate media store driver identifier; no memory.");
    if (best.location != NULL) {
        strncpy(locbuf, best.location, 128);
        do {
            e->location = strdup(best.location);
            if (e->location == NULL)
                MME_LOG(1, "ms_inserted", 3428, 0, "Unable to allocate media store location; no memory.");
        } while (0);
    } else if (location != NULL) {
        strncpy(locbuf, location, 128);
        do {
            e->location = strdup(location);
            if (e->location == NULL)
                MME_LOG(1, "ms_inserted", 3434, 0, "Unable to allocate media store location; no memory.");
        } while (0);
    }
    e->storage_type = best.storage_type;
    mmdev_ms_info_free(&best);
    if (newstate == 3) {
        rc = mmpl_ms_getident(db, e->path, &e->storage_type, mssbuf, 20, idbuf, 100);
        if (rc == -1)
            return 0;
        do {
            e->id = strdup(idbuf);
            if (e->id == NULL) {
                MME_LOG(1, "ms_inserted", 3459, 0, msg_no_id_mem);
                return 0;
            }
        } while (0);
        e->mssname = strdup(mssbuf);
        if (verbose >= 0)
            MME_LOG(5, "ms_inserted", 3463, 0, msg_ms_mss, e->plugin, pthread_self());
        if (e->mssname == NULL) {
            MME_LOG(1, "ms_inserted", 3465, 0, msg_no_mssname_mem);
            return 0;
        }
        e->plugin = getMssPlugin(e->mssname);
        if (verbose >= 0)
            MME_LOG(5, "ms_inserted", 3471, 0, msg_ms_mss, e->plugin, pthread_self());
        if (e->plugin != NULL) {
            mi.db = db;
            mi.mountpath = e->path;
            mi.msid = e->msid;
            mi.storage_type = e->storage_type;
            mi.pad24 = 0;
            mi.plugin = e->plugin;
            if (e->plugin->getname != NULL && e->plugin->getname(&mi, namebuf) == -1 && verbose > 0)
                MME_LOG(3, "ms_inserted", 3483, 1, msg_mss_getname_failed, e->plugin->name, e->msid);
            if (verbose >= 0)
                MME_LOG(5, "ms_inserted", 3487, 0, "Inserted as active media store has identifier \"%s\", MSS \"%s\" and storage type %u and name \"%s\"", e->id, e->mssname, e->storage_type, namebuf);
        } else {
            MME_LOG(2, "ms_inserted", 3489, 0, "Unable to insert mediastore %llu no MSS found", e->msid);
            ms_cache_free(e);
            return 0;
        }
    }
    if (pthread_mutex_lock(&ms_cache_mux) != 0) {
        MME_LOG(1, "ms_inserted", 3496, 0, msg_lock_ms_cache);
        return -1;
    }
    for (p = ms_cache_head; p != NULL; p = p->next)
        if (verbose > 5)
            MME_LOG(5, "ms_inserted", 3497, 6, msg_ms_cache_entry, p->msid, mme_ms_state_str(p->state), p->name ? p->name : str_unset, p->path ? p->path : str_unset, p->id ? p->id : str_unset, p->drvid ? p->drvid : str_unset);
    has_ids = 1;
    switch (newstate) {
    case 0:
        MME_LOG(2, "ms_inserted", 3508, 0, "Media store at \"%s\" is non-existent at activation.", mountpath);
        rc = -1;
        break;
    case 1:
        MME_LOG(2, "ms_inserted", 3513, 0, "Media store at \"%s\" is unavailable at activation.", mountpath);
        rc = -1;
        break;
    case 2:
        e->slotid = 0;
        if (e->id == NULL && e->drvid == NULL)
            has_ids = 0;
        rc = ms_available(db, e);
        break;
    case 3:
        e->slotid = slotid;
        rc = ms_find_create(db, e);
        break;
    }
    if (rc == -1)
        goto fail;
    if (rc == 1)
        e->state = 0;
    else {
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &e->msid;
        if ((rc = sql_exec(db, 0xeb, "SELECT active,available  FROM mediastores WHERE msid = ?1 LIMIT 1;", args, 1, &qres)) == -1) {
            MME_LOG(2, "ms_inserted", 3566, 0, "Error getting initial state of media store with ID %llu.", e->msid);
            goto fail;
        }
        if ((rc = qdb_rows(qres)) == 0) {
            qdb_freeresult(qres);
            MME_LOG(2, "ms_inserted", 3575, 0, "No mediastores entry for media store with ID %llu.", e->msid);
            __asm__("");
            goto fail;
        }
        if (*(uint64_t *)qdb_cell(qres, 0, 0) == 1)
            e->state = 3;
        else if (*(uint64_t *)qdb_cell(qres, 0, 1) == 1)
            e->state = 2;
        else
            e->state = 1;
        qdb_freeresult(qres);
    }
    if (verbose > 2)
        MME_LOG(5, "ms_inserted", 3592, 3, "Initial state of media store with ID %llu is %s.", e->msid, mme_ms_state_str(e->state));
    if (e->state == 2) {
        found = NULL;
        rc = -1;
        if (e->id != NULL) {
            if (verbose > 4)
                MME_LOG(5, "ms_inserted", 3608, 5, "Looking for existing media store cache entry by identifier \"%s\".", e->id);
            rc = ms_cache_find_by_id(e->id, &found);
        }
        if (rc == -1 && e->drvid != NULL) {
            if (verbose > 4)
                MME_LOG(5, "ms_inserted", 3620, 5, "Looking for existing media store cache entry by driver ID \"%s\".", e->drvid);
            rc = ms_cache_find_by_drvid(e->drvid, &found);
        }
        if (rc == 0) {
            ms_cache_free(e);
            e = found;
            existing = 1;
            if (e->slotid == 0)
                e->slotid = slotid;
            if (verbose >= 0)
                MME_LOG(5, "ms_inserted", 3642, 0, "Using existing media store cache.");
            if (e->mmdev != NULL && e->mmdev->getstate != NULL && (rc = e->mmdev->getstate(db, mountpath, e->msid, &newstate, locbuf, 128)) == -1) {
                pthread_mutex_unlock(&ms_cache_mux);
                MME_LOG(2, "ms_inserted", 3656, 0, "Unable to get new state from mmdev handler \"%s\" for media store with ID %llu at \"%s\" on insertion.", e->mmdev->name, e->msid, mountpath);
                return 0;
            }
        } else
            activate = 1;
    } else if (e->state == 3)
        activate = 1;
    if (!existing) {
        e->plugin = getMssPluginByMsid(db, e->msid);
        if (verbose >= 0)
            MME_LOG(5, "ms_inserted", 3676, 0, msg_ms_mss, e->plugin, pthread_self());
        if (e->plugin == NULL && e->state == 3) {
            pthread_mutex_unlock(&ms_cache_mux);
            MME_LOG(2, "ms_inserted", 3685, 0, "Unable to determine MSS for active media store at \"%s\".", e->path);
            ms_cache_free(e);
            return 0;
        }
        if (has_ids) {
            if (e->plugin != NULL) {
                if (e->plugin->getname != NULL) {
                    if ((rc = qdb_statement(*db, "UPDATE mediastores   SET name='%q' WHERE msid=%llu;", namebuf, e->msid)) == -1) {
                        s = qdb_geterrmsg(*db);
                        MME_LOG(171, "ms_inserted", 3711, 0, "Error updating name of media store with ID %llu to \"%s\": (qdb error: %s)", e->msid, namebuf, s ? s : str_null);
                    } else {
                        free(e->name);
                        do {
                            e->name = strdup(namebuf);
                            if (e->name == NULL)
                                MME_LOG(1, "ms_inserted", 3720, 0, "Unable to assign correct media store name; no memory.");
                        } while (0);
                    }
                } else if (verbose > 0)
                    MME_LOG(5, "ms_inserted", 3729, 1, "MSS %s does not provide getname for media store with ID %llu.", e->plugin->name, e->msid);
            }
        } else if (verbose >= 0)
            MME_LOG(5, "ms_inserted", 3734, 0, "No identifiers of any kind; not updating name of media store with ID %llu.", e->msid);
        if ((rc = ms_cache_add(e)) == -1) {
fail:
            ms_cache_free(e);
            e = NULL;
        }
    }
    if (e != NULL) {
        msid = e->msid;
        oldstate = e->state;
        rc = ms_state_change_internal(db, e, newstate, locbuf, mountpath, activate, autosync);
        pthread_mutex_unlock(&ms_cache_mux);
        if (rc == -1)
            return 0;
        if (mme_mediastore_change(msid, oldstate, newstate) == -1)
            MME_LOG(2, "ms_inserted", 3773, 0, msg_ms_state_change_ctx);
        return msid;
    }
    pthread_mutex_unlock(&ms_cache_mux);
    return 0;
}
