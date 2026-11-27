#include "mmeint.h"

struct mmdev_handler {
    const char *name;
    void *pad4;
    int (*init)(void);
    int (*term)(void);
    void *probe;
    void *f20;
    void *getstate;
    void *f28;
    void *f32;
    int (*insert)(void *db);
};

extern struct mmdev_handler *mmdevtable[];
extern char device_detection_enabled;
extern int (*mountpath_valid)(const char *path);

int ntfy_add_event(uint64_t id, int cls, int type, void *data, int len);
int pathmonitor_stop(void);
int pathmonitor_mountpath_valid(const char *path);
int mcd_monitor_stop(void);
int mcd_monitor_mountpath_valid(const char *path);

int device_detection_stop(void)
{
    int rc = -1;
    int i;

    for (i = 0; mmdevtable[i] != NULL; i++) {
        if (mmdevtable[i]->term != NULL && (rc = mmdevtable[i]->term()) == -1)
            MME_VLOG(2, 3, "device_detection_stop", 296, 3, "mmdev plugin \"%s\" returned error on termination.", mmdevtable[i]->name);
    }
    if (!device_detection_enabled)
        return 0;
    if (mountpath_valid == pathmonitor_mountpath_valid)
        rc = pathmonitor_stop();
    else if (mountpath_valid == mcd_monitor_mountpath_valid)
        rc = mcd_monitor_stop();
    else if (verbose >= 0)
        MME_LOG(3, "device_detection_stop", 316, 0, "Unable to determine which path monitor was running.");
    if (rc == 0) {
        device_detection_enabled = rc;
        ntfy_add_event(0, 2, 52, NULL, rc);
    }
    return rc;
}

int device_mountpath_valid(const char *path)
{
    return mountpath_valid == NULL ? -1 : mountpath_valid(path);
}
