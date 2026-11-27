#include "mmeint.h"
#include <pthread.h>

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
    char pad4[20];
    int (*mount)(struct mss_info *info);
    int (*unmount)(struct mss_info *info);
};

struct mmdev_handler {
    const char *name;
    char pad4[16];
    int (*insert)(void *hdl, const char *path, void *dev, int arg, uint64_t msid);
    int pad24;
    int (*eject)(void *hdl, const char *path, uint64_t msid);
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
    struct mmdev_handler *mmdev;
    struct mss_plugin *plugin;
    char *drvid;
    char *mssname;
    void *dev;
    unsigned storage_type;
};

int ms_mmdev_insert(void *hdl, struct ms_cache *e, int arg) __asm__("FUN_08194fc0");
int ms_mmdev_eject(void *hdl, struct ms_cache *e) __asm__("FUN_08195040");
int ms_mss_mount(void *db, struct ms_cache *e) __asm__("FUN_081950c0");
int ms_mss_unmount(void *db, struct ms_cache *e) __asm__("FUN_081951e0");

int ms_mmdev_insert(void *hdl, struct ms_cache *e, int arg)
{
    if (e->mmdev != NULL && e->mmdev->insert != NULL && e->mmdev->insert(hdl, e->path, e->dev, arg, e->msid) == -1) {
        MME_LOG(2, "ms_mmdev_insert", 1011, 0, "mmdev handler \"%s\" returned error while inserting media store with ID %llu at \"%s\".", e->mmdev->name, e->msid, e->path);
        return -1;
    }
    return 0;
}

int ms_mmdev_eject(void *hdl, struct ms_cache *e)
{
    if (e->mmdev != NULL && e->mmdev->eject != NULL && e->mmdev->eject(hdl, e->path, e->msid) == -1) {
        MME_LOG(2, "ms_mmdev_eject", 1036, 0, "mmdev handler \"%s\" returned error while ejecting media store with ID %llu at \"%s\".", e->mmdev->name, e->msid, e->path);
        return -1;
    }
    return 0;
}

int ms_mss_mount(void *db, struct ms_cache *e)
{
    struct mss_info info;

    if (verbose >= 0)
        MME_LOG(5, "ms_mss_mount", 1053, 0, "ms->mss=%p tid=%d", e->plugin, pthread_self());
    if (e->plugin != NULL) {
        if (e->plugin->mount != NULL) {
            info.db = db;
            info.mountpath = e->path;
            info.msid = e->msid;
            info.storage_type = e->storage_type;
            info.pad24 = 0;
            info.plugin = e->plugin;
            if (e->plugin->mount(&info) == -1) {
                MME_LOG(2, "ms_mss_mount", 1070, 0, "MSS \"%s\" returned error while mounting media store with ID %llu at \"%s\".", e->plugin->name, e->msid, e->path);
                return -1;
            }
        }
        return 0;
    } else {
        MME_LOG(2, "ms_mss_mount", 1076, 0, "MSS is NULL, error while mounting media store");
        return -1;
    }
}

int ms_mss_unmount(void *db, struct ms_cache *e)
{
    struct mss_info info;

    if (e->plugin == NULL) {
        MME_LOG(2, "ms_mss_unmount", 1093, 0, "No MSS pointer for media stire with ID %llu at \"%s\".", e->msid, e->path);
        return -1;
    }
    if (e->plugin->unmount != NULL) {
        info.db = db;
        info.mountpath = e->path;
        info.msid = e->msid;
        info.storage_type = e->storage_type;
        info.pad24 = 0;
        info.plugin = e->plugin;
        if (e->plugin->unmount(&info) == -1) {
            MME_LOG(2, "ms_mss_unmount", 1111, 0, "MSS \"%s\" returned error while mounting media store with ID %llu at \"%s\".", e->plugin->name, e->msid, e->path);
            return -1;
        }
    }
    return 0;
}

__asm__(".global s_0820ea64\n\t.set s_0820ea64, .LC5");
