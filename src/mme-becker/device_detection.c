#include <pthread.h>
#include "mmeint.h"

struct mmpl_db {
    void *hdl;
    char pad4[0x584];
};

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
    int (*insert)(struct mmpl_db *db);
};

struct ms_event {
    uint64_t msid;
    int type;
    int active;
    unsigned short slottype;
    unsigned short storage_type;
    char pad20[68];
};

extern struct mmdev_handler *mmdevtable[];
extern char *mmedb;

int explore_init(void);
int mmpl_connect(struct mmpl_db *db, const char *name);
int mmpl_disconnect(struct mmpl_db *db);
int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
int ms_delete(struct mmpl_db *db, uint64_t msid);
int ntfy_add_event(uint64_t id, int cls, int type, void *data, int len);
int pathmonitor_start(pthread_mutex_t *mutex);
int pathmonitor_stop(void);
int pathmonitor_mountpath_valid(const char *path);
int mcd_monitor_start(pthread_mutex_t *mutex);
int mcd_monitor_stop(void);
int mcd_monitor_mountpath_valid(const char *path);

int (*mountpath_valid)(const char *path) = NULL;
char device_detection_enabled = 0;
pthread_mutex_t pm_mutex = PTHREAD_MUTEX_INITIALIZER;

int mmdev_validate(struct mmdev_handler *m) __asm__("FUN_08183c60");

int mmdev_validate(struct mmdev_handler *m)
{
    if (m->name == NULL) {
        MME_LOG(1, "mmdev_validate", 45, 0, "mmdev plugin has a non-NULL name.");
        return -1;
    }
    if (m->init == NULL || m->probe == NULL || m->f20 == NULL || m->f28 == NULL || m->getstate == NULL) {
        MME_LOG(1, "mmdev_validate", 53, 0, "mmdev plugin \"%s\" has an incomplete implementation.", m->name);
        return -1;
    }
    return 0;
}

int device_detection_start(void)
{
    struct mmpl_db db;
    struct sql_arg arg;
    struct ms_event ev;
    void *res;
    unsigned rows;
    unsigned i;
    int rc;

    if (device_detection_enabled) {
        MME_VLOG(0, 3, "device_detection_start", 70, 1, "Device detection already enabled.");
        return 0;
    }
    rc = pthread_mutex_trylock(&pm_mutex);
    if (rc != 0) {
        MME_LOG(1, "device_detection_start", 81, 0, "Unable to take path monitor blocking mutex: %s (%d).", strerror(errno), errno);
        return -1;
    }
    for (i = 0; mmdevtable[i] != NULL; i++) {
        if (mmdev_validate(mmdevtable[i]) == -1) {
            MME_LOG(1, "device_detection_start", 88, 0, "mmdev plug-in at entry %d is not valid.", i);
            return -1;
        }
        mmdevtable[i]->init();
    }
    if (explore_init() == -1) {
        MME_LOG(1, "device_detection_start", 99, 0, "Error initializing explore feature.");
        return -1;
    }
    if (mmpl_connect(&db, mmedb) == -1) {
        MME_LOG(1, "device_detection_start", 105, 0, "Could not connect to MME database");
        return -1;
    }
    rc = sql_exec(&db, 239, "SELECT mediastores.msid,       mediastores.storage_type,       slots.slottype,       slots.delete_at_start  FROM mediastores,slots WHERE mediastores.msid = slots.msid   AND mediastores.active=1", NULL, 0, &res);
    if (rc == -1)
        return rc;
    ev.type = 3;
    rows = qdb_rows(res);
    for (i = 0; i < rows; i++) {
        ev.msid = *(uint64_t *)qdb_cell(res, i, 0);
        ev.storage_type = *(unsigned short *)qdb_cell(res, i, 1);
        ev.slottype = *(unsigned short *)qdb_cell(res, i, 2);
        arg.idx = 1;
        arg.type = 1;
        arg.len = 8;
        arg.data = &ev.msid;
        rc = sql_exec(&db, 240, "UPDATE mediastores   SET active=0,available=0 WHERE msid=?1", &arg, 1, 0);
        if (rc == -1) {
            qdb_freeresult(res);
            return rc;
        }
        do { } while (0);
        rc = sql_exec(&db, 241, "UPDATE slots   SET active=0,msid=0 WHERE msid=?1", &arg, 1, 0);
        if (rc == -1) {
            qdb_freeresult(res);
            return rc;
        }
        do { } while (0);
        if (*(uint64_t *)qdb_cell(res, i, 3) != 0) {
            ev.active = 0;
            ms_delete(&db, ev.msid);
        } else
            ev.active = 1;
        ntfy_add_event(0, 2, 40, &ev, sizeof ev);
    }
    qdb_freeresult(res);
    rc = sql_exec(&db, 242, "SELECT msid, storage_type  FROM mediastores WHERE available=1", NULL, 0, &res);
    if (rc == -1)
        return rc;
    ev.type = 2;
    ev.slottype = 0;
    rows = qdb_rows(res);
    for (i = 0; i < rows; i++) {
        ev.msid = *(uint64_t *)qdb_cell(res, i, 0);
        ev.storage_type = *(unsigned short *)qdb_cell(res, i, 1);
        arg.idx = 1;
        arg.type = 1;
        arg.len = 8;
        arg.data = &ev.msid;
        rc = sql_exec(&db, 243, "UPDATE mediastores   SET available=0 WHERE msid=?1", &arg, 1, 0);
        if (rc == -1) {
            qdb_freeresult(res);
            return rc;
        }
        ntfy_add_event(0, 2, 40, &ev, sizeof ev);
    }
    qdb_freeresult(res);
    for (i = 0; mmdevtable[i] != NULL; i++) {
        if (mmdevtable[i]->insert != NULL && (rc = mmdevtable[i]->insert(&db)) == -1) {
            MME_LOG(1, "device_detection_start", 224, 0, "mmdev handler \"%s\" failed on insert.", mmdevtable[i]->name);
            mmpl_disconnect(&db);
            return -1;
        }
    }
    mmpl_disconnect(&db);
    rc = pathmonitor_start(&pm_mutex);
    if (rc == 0) {
        MME_VLOG(1, 5, "device_detection_start", 242, 2, "Using internal path monitor for device detection.");
        mountpath_valid = pathmonitor_mountpath_valid;
        device_detection_enabled = 1;
    }
    if (!device_detection_enabled) {
        rc = mcd_monitor_start(&pm_mutex);
        if (rc == 0) {
            MME_VLOG(1, 5, "device_detection_start", 253, 2, "Using MCD monitor for device detection.");
            mountpath_valid = mcd_monitor_mountpath_valid;
            device_detection_enabled = 1;
        }
    }
    if (device_detection_enabled) {
        ntfy_add_event(0, 2, 51, NULL, 0);
        rc = pthread_mutex_unlock(&pm_mutex);
        if (rc == 0)
            goto out;
        MME_LOG(1, "device_detection_start", 276, 0, "Unable to take path monitor blocking mutex: %s (%d).", strerror(errno), errno);
        return -1;
    }
    MME_LOG(2, "device_detection_start", 261, 0, "Unable to start device detection: %s (%d).", strerror(errno), errno);
out:
    return device_detection_enabled ? 0 : -1;
}
