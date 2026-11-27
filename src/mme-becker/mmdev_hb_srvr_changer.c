#include <fcntl.h>
#include <pthread.h>
#include <unistd.h>
#include "mmeint.h"

struct srvr_slot {
    uint64_t msid;
    unsigned status;
    int state;
    char path[0xfa0];
};

char *srvr_slot_prefix = "slot";
pthread_t srvr_tid = -1;
pthread_mutex_t srvr_mutex = PTHREAD_MUTEX_INITIALIZER;
struct srvr_slot *srvr_slots = NULL;
unsigned srvr_maxslots = 6;
pthread_mutex_t srvr_slots_mutex = PTHREAD_MUTEX_INITIALIZER;
unsigned srvr_nslots = 0;
int srvr_fd = -1;
int srvr_prio = -3;

const char *srvr_loader_status_str(unsigned status) __asm__("FUN_0817a7a0");
const char *srvr_slot_status_str(unsigned status) __asm__("FUN_0817a8c0");
const char *srvr_mask_str(unsigned mask) __asm__("FUN_0817a960");
const char *srvr_mech_status_str(unsigned status) __asm__("FUN_0817ab20");
const char *srvr_disc_type_str(unsigned type) __asm__("FUN_0817ac20");
const char *srvr_range_str(unsigned v) __asm__("FUN_0817acc0");
const char *srvr_error_str(unsigned err) __asm__("FUN_0817ad40");
const char *srvr_door_str(unsigned door) __asm__("FUN_0817ae40");

const char *srvr_loader_status_str(unsigned status)
{
    const char *s = "<invalid status>";

    switch (status) {
    case 0: s = "unknown"; break;
    case 1: s = "initialising"; break;
    case 2: s = "no disc"; break;
    case 3: s = "ejected"; break;
    case 4: s = "loaded"; break;
    case 5: s = "in a slot"; break;
    case 6: s = "eject failure"; break;
    }
    return s;
}

const char *srvr_slot_status_str(unsigned status)
{
    const char *s = "<invalid status>";

    switch (status) {
    case 0: s = "unknown"; break;
    case 1: s = "disc in"; break;
    case 2: s = "empty"; break;
    case 3: s = "unavailable"; break;
    }
    return s;
}

const char *srvr_mask_str(unsigned mask)
{
    const char *s = "<multiple masks>";

    switch (mask) {
    case 0: s = "none"; break;
    case 1: s = "mechanical"; break;
    case 2: s = "door status"; break;
    case 4: s = "disc status"; break;
    case 8: s = "slot info"; break;
    case 16: s = "disc info"; break;
    case 32: s = "temp info"; break;
    case 64: s = "error code"; break;
    case 128: s = "current"; break;
    }
    return s;
}

const char *srvr_mech_status_str(unsigned status)
{
    const char *s = "<invalid status>";

    switch (status) {
    case 0: s = "unknown"; break;
    case 1: s = "initialising"; break;
    case 2: s = "ejecting"; break;
    case 3: s = "loading"; break;
    case 4: s = "changing slot"; break;
    case 5: s = "steady (all stopped)"; break;
    }
    return s;
}

const char *srvr_disc_type_str(unsigned type)
{
    const char *s = "<invalid status>";

    switch (type) {
    case 0: s = "unknown"; break;
    case 1: s = "DVD"; break;
    case 2: s = "CD"; break;
    case 3: s = "invalid"; break;
    }
    return s;
}

const char *srvr_range_str(unsigned v)
{
    const char *s = "<invalid status>";

    switch (v) {
    case 0: s = "unknown"; break;
    case 1: s = "out of range"; break;
    case 2: s = "OK"; break;
    }
    return s;
}

const char *srvr_error_str(unsigned err)
{
    const char *s = "<invalid status>";

    switch (err) {
    case 0: s = "unknown"; break;
    case 1: s = "none"; break;
    case 2: s = "mechanical failure"; break;
    case 3: s = "non-clamped"; break;
    case 4: s = "software reset"; break;
    case 5: s = "tempurature"; break;
    }
    return s;
}

const char *srvr_door_str(unsigned door)
{
    const char *s = "<invalid status>";

    switch (door) {
    case 0: s = "unknown"; break;
    case 1: s = "open"; break;
    case 2: s = "closed"; break;
    }
    return s;
}

int devctl(int fd, int dcmd, void *data, int size, int *info);
int ms_state_change(void *db, uint64_t msid, int state, const char *a, const char *b, char c);

int srvr_active_slot_get(void) __asm__("FUN_0817aec0");
int srvr_slot_state(unsigned slot) __asm__("FUN_0817af80");
int srvr_eject_handle(void *db, uint64_t msid) __asm__("FUN_0817b000");

int srvr_active_slot_get(void)
{
    unsigned char info[0x10c];
    int rc;

    memset(info, 0, sizeof(info));
    rc = devctl(srvr_fd, 0xc10c0506, info, sizeof(info), NULL);
    if (rc != 0) {
        MME_LOG(2, "changer_active_slot_get", 422, 0, "devctl DCMD_HBDRV_GETLOADERINFO_QUEUED failed: %s (%d).", strerror(rc), rc);
        errno = rc;
        return -1;
    }
    return info[13];
}

int srvr_slot_state(unsigned slot)
{
    if (slot > srvr_nslots || slot == 0) {
        errno = EINVAL;
        return 0;
    }
    delay(510);
    return srvr_slots[slot - 1].state;
}

int srvr_eject_handle(void *db, uint64_t msid)
{
    const char *path = "/fs/cd0";

    if (verbose > 3)
        MME_LOG(5, "eject_handle", 473, 4, "Handling ejection of media store with ID %llu.", msid);
    return ms_state_change(db, msid, 1, NULL, path, 0);
}

struct srvr_slot_info {
    unsigned char count;
    unsigned char current;
    unsigned status[10];
};

struct srvr_loader_info {
    unsigned mech;
    unsigned loader;
    unsigned door;
    struct srvr_slot_info slots;
    unsigned disc_type;
    char pad60[0xf8 - 60];
    unsigned range;
    unsigned padfc;
    unsigned error;
    unsigned mask;
    unsigned pad108;
};

int srvr_available_handle(void *db, uint64_t msid, int slot) __asm__("FUN_0817b080");
int srvr_active_handle(void *db, uint64_t msid, int slot) __asm__("FUN_0817b120");
void srvr_log_slot_info(struct srvr_slot_info *info) __asm__("FUN_0817b1c0");

int srvr_available_handle(void *db, uint64_t msid, int slot)
{
    char name[8];

    sprintf(name, "%s%d", srvr_slot_prefix, slot);
    if (verbose > 3)
        MME_LOG(5, "available_handle", 499, 4, "Handling change of media store with ID %llu to available.", msid);
    return ms_state_change(db, msid, 2, name, "/fs/cd0", 0);
}

int srvr_active_handle(void *db, uint64_t msid, int slot)
{
    char name[8];

    sprintf(name, "%s%d", srvr_slot_prefix, slot);
    if (verbose > 3)
        MME_LOG(5, "active_handle", 526, 4, "Handling change of media store with ID %llu to active.", msid);
    return ms_state_change(db, msid, 3, name, "/fs/cd0", 0);
}

void srvr_log_slot_info(struct srvr_slot_info *info)
{
    unsigned i;

    if (verbose > 4)
        MME_LOG(5, "log_slot_info", 539, 5, "Current slot is slot %d.", info->current);
    for (i = 0; i < info->count; i++) {
        if (verbose > 4)
            MME_LOG(5, "log_slot_info", 542, 5, "Status of slot %u is %s.", i + 1, srvr_slot_status_str(info->status[i]));
    }
}

extern struct srvr_dbh srvr_db __asm__("d_0822e47c");
const char *mme_ms_state_str(int state);

void srvr_slot_state_change(unsigned idx, unsigned status) __asm__("FUN_0817b280");

void srvr_slot_state_change(unsigned idx, unsigned status)
{
    unsigned old;
    int state;

    old = srvr_slots[idx].status;
    srvr_slots[idx].status = status;
    switch (status) {
    case 0:
        break;
    case 1:
    case 2:
        if (srvr_slots[idx].state == 2 || srvr_slots[idx].state == 3) {
            if (verbose > 4)
                MME_LOG(5, "slot_state_change", 570, 5, "Changer slot %u state change: %s to unavailable.", idx + 1, mme_ms_state_str(srvr_slots[idx].state));
            srvr_slots[idx].state = 1;
            srvr_eject_handle(&srvr_db, srvr_slots[idx].msid);
        }
        break;
    case 4:
        if (srvr_slots[idx].state != 3) {
            state = srvr_slots[idx].state;
            if (verbose > 4)
                MME_LOG(5, "slot_state_change", 589, 5, "Changer slot %u state change: %s to active.", idx + 1, mme_ms_state_str(srvr_slots[idx].state));
            srvr_slots[idx].state = 3;
            if (state == 2) {
                if (access("/fs/cd0", X_OK) == 0)
                    srvr_active_handle(&srvr_db, srvr_slots[idx].msid, idx);
                else if (verbose > 4)
                    MME_LOG(5, "slot_state_change", 601, 5, "Path not accessible yet; not informing MME.");
            }
        }
        break;
    case 5:
        if (srvr_slots[idx].state == 3 || old == 0) {
            if (srvr_slots[idx].state != 2) {
                if (verbose > 4)
                    MME_LOG(5, "slot_state_change", 611, 5, "Changer slot %u state change: %s to available.", idx + 1, mme_ms_state_str(srvr_slots[idx].state));
                srvr_slots[idx].state = 2;
                srvr_available_handle(&srvr_db, srvr_slots[idx].msid, idx);
            }
        }
        break;
    }
}

int srvr_status_handle(struct srvr_loader_info *info) __asm__("FUN_0817b520");

int srvr_status_handle(struct srvr_loader_info *info)
{
    unsigned i;
    unsigned slot;
    int rc = 0;

    if (info->mask & 0x80) {
        for (i = 0; i < info->slots.count; i++) {
            switch (info->slots.status[i]) {
            case 0:
                srvr_slot_state_change(i, 0);
                break;
            case 1:
                if (i == info->slots.current - 1)
                    srvr_slot_state_change(i, 4);
                else
                    srvr_slot_state_change(i, 5);
                break;
            case 2:
                srvr_slot_state_change(i, 1);
                break;
            case 3:
                srvr_slot_state_change(i, 0);
                break;
            }
        }
    }
    if (info->mask & 0x08) {
        for (i = 0; i < info->slots.count; i++) {
            switch (info->slots.status[i]) {
            case 0:
                srvr_slot_state_change(i, 0);
                break;
            case 1:
                if (i != info->slots.current - 1)
                    srvr_slot_state_change(i, 5);
                break;
            case 2:
                srvr_slot_state_change(i, 1);
                break;
            case 3:
                srvr_slot_state_change(i, 0);
                break;
            }
        }
    }
    if (info->mask & 0x01) {
        switch (info->mech) {
        case 2:
            if (info->slots.current - 1 < 6)
                srvr_slot_state_change(info->slots.current - 1, 2);
            break;
        case 3:
            if (info->slots.current - 1 < 6)
                srvr_slot_state_change(info->slots.current - 1, 3);
            break;
        case 0:
        case 1:
        case 4:
        case 5:
            break;
        }
    }
    if (info->mask & 0x04) {
        slot = info->slots.current - 1;
        if (slot < 6) {
            switch (info->loader) {
            case 0:
                srvr_slot_state_change(slot, 0);
                break;
            case 1:
                srvr_slot_state_change(slot, 0);
                break;
            case 2:
                srvr_slot_state_change(slot, 1);
                break;
            case 3:
                srvr_slot_state_change(slot, 2);
                break;
            case 4:
                srvr_slot_state_change(slot, 4);
                break;
            case 6:
                srvr_slot_state_change(slot, 0);
                break;
            }
        }
    }
    return rc;
}

extern int srvr_notify __asm__("d_0822e478");
extern void *mmedb;
int mmpl_connect(void *h, void *db);
int mmpl_disconnect(void *h);

void *srvr_device_monitor(void *arg) __asm__("FUN_0817b7e0");

void *srvr_device_monitor(void *arg)
{
    struct srvr_loader_info info;
    const char *mask;
    const char *value;
    int rc;

    if (mmpl_connect(&srvr_db, mmedb) == -1) {
        MME_LOG(2, "devicemonitor", 743, 0, "Unable to connect to MME database; exitting.");
        return NULL;
    }
    srvr_notify = 20;
    rc = devctl(srvr_fd, 0xc0040509, &srvr_notify, sizeof(srvr_notify), NULL);
    if (rc != 0) {
        MME_LOG(2, "devicemonitor", 754, 0, "devctl DCMD_HBDRV_CREATE_NOTIFICATION_BUF failed: %s (%d).", strerror(rc), rc);
        mmpl_disconnect(&srvr_db);
        return NULL;
    }
next:
    memset(&info, 0, sizeof(info));
    info.mech = srvr_notify;
    rc = devctl(srvr_fd, 0xc10c0507, &info, sizeof(info), NULL);
    if (rc != 0) {
        MME_LOG(2, "devicemonitor", 770, 0, "devctl DCMD_HBDRV_GETLOADERINFO_QUEUED failed: %s (%d).", strerror(rc), rc);
        goto fail;
    }
    if (verbose > 4)
        MME_LOG(5, "devicemonitor", 783, 5, "Received driver notification: change mask %s; disk status %s; current slot %d.", srvr_mask_str(info.mask), srvr_loader_status_str(info.loader), info.slots.current);
    if (pthread_mutex_lock(&srvr_mutex) != 0) {
        MME_LOG(1, "devicemonitor", 790, 0, "Unable lock cancel mutex: %s (%d).", strerror(errno), errno);
fail:
        devctl(srvr_fd, 0x8004050a, &srvr_notify, sizeof(srvr_notify), NULL);
        mmpl_disconnect(&srvr_db);
        return NULL;
    }
    if (info.mask == 8) {
        if (verbose > 4)
            MME_LOG(5, "devicemonitor", 801, 5, "Notification received: %s changed.", srvr_mask_str(info.mask));
        srvr_log_slot_info(&info.slots);
    } else if (verbose > 4) {
        mask = srvr_mask_str(info.mask);
        if (info.mask != 0) {
            if (info.mask == 1)
                value = srvr_mech_status_str(info.mech);
            else if (info.mask == 2)
                value = srvr_door_str(info.door);
            else if (info.mask == 4)
                value = srvr_loader_status_str(info.loader);
            else if (info.mask == 16)
                value = srvr_disc_type_str(info.disc_type);
            else if (info.mask == 32)
                value = srvr_range_str(info.range);
            else if (info.mask == 64)
                value = srvr_error_str(info.error);
            else
                value = "<unknown>";
        } else {
            value = "";
        }
        MME_LOG(5, "devicemonitor", 820, 5, "Notification received: %s change: %s.", mask, value);
    }
    srvr_status_handle(&info);
    pthread_mutex_unlock(&srvr_mutex);
    goto next;
}

extern char auto_sync;
int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
char *qdb_geterrmsg(void *hdl);
uint64_t ms_inserted(void **db, uint64_t slotid, const char *path, const char *location, const char *name, char startup, char autosync);

int srvr_device_info_get(void **db, const char *path, uint64_t *slotid, char *name, int size) __asm__("FUN_0817bc00");
int srvr_inserted(void **db, const char *path, unsigned slot) __asm__("FUN_0817bd80");

int srvr_device_info_get(void **db, const char *path, uint64_t *slotid, char *name, int size)
{
    struct sql_arg arg;
    void *res;
    char *err;

    arg.idx = 1;
    arg.type = 3;
    arg.len = strlen(path);
    arg.data = (void *)path;
    if (sql_exec(db, 321, "SELECT slotid,name  FROM slots WHERE path=?1 LIMIT 1;", &arg, 1, &res) == -1) {
        do {
            err = qdb_geterrmsg(*db);
            mme_log(171, "device_info_get", 856, 0, "Error getting info from slot table:  (qdb error: %s)", err ? err : "null");
        } while (0);
        return -1;
    }
    if (qdb_rows(res) != 1) {
        MME_LOG(2, "device_info_get", 861, 0, "Got %d rows from slot table for path \"%s\"; expected 1.", qdb_rows(res), path);
        qdb_freeresult(res);
        return -1;
    }
    *slotid = *(uint64_t *)qdb_cell(res, 0, 0);
    *name = '\0';
    if (qdb_cell(res, 0, 2) != NULL) {
        strncpy(name, qdb_cell(res, 0, 1), size);
        name[size - 1] = '\0';
    }
    qdb_freeresult(res);
    return 0;
}

int srvr_inserted(void **db, const char *path, unsigned slot)
{
    char name[128];
    char location[8];
    uint64_t slotid;

    if (srvr_device_info_get(db, path, &slotid, name, sizeof(name)) == -1)
        return -1;
    sprintf(location, "%s%d", srvr_slot_prefix, slot);
    if (ms_inserted(db, slotid, path, location, name, 0, auto_sync) == 0)
        return -1;
    return 0;
}

int srvr_check_available(void **db, const char *path) __asm__("FUN_0817be40");

int srvr_check_available(void **db, const char *path)
{
    struct srvr_loader_info info;
    unsigned i;
    int rc;

    memset(&info, 0, sizeof(info));
    rc = devctl(srvr_fd, 0xc10c0506, &info, sizeof(info), NULL);
    if (rc != 0) {
        MME_LOG(2, "check_available", 936, 0, "devctl DCMD_HBDRV_GETLOADERINFO failed: %s (%d).", strerror(rc), rc);
        errno = rc;
        return -1;
    }
    for (i = 0; i < info.slots.count; i++) {
        if (i != info.slots.current - 1) {
            if (info.slots.status[i] == 1) {
                if (verbose > 4)
                    MME_LOG(5, "check_available", 949, 5, "Non-current slot %u is assumed to be available.", i + 1);
                srvr_inserted(db, path, i + 1);
            } else {
                if (verbose > 4)
                    MME_LOG(5, "check_available", 953, 5, "Non-current slot %u is assumed to be unavailable.", i + 1);
            }
        } else {
            if (info.loader == 4) {
                if (verbose > 4)
                    MME_LOG(5, "check_available", 958, 5, "Current slot %u is assumed to be active.", i + 1);
            } else if (info.loader == 5) {
                if (verbose > 4)
                    MME_LOG(5, "check_available", 962, 5, "Current slot %u is assumed to be available.", i + 1);
                srvr_inserted(db, path, i + 1);
            } else {
                if (verbose > 4)
                    MME_LOG(5, "check_available", 966, 5, "Current slot %u is assumed to be unavailable.", i + 1);
            }
        }
    }
    return 0;
}

struct mmdev_io {
    const char *name;
    int flags;
    int (*init)(void);
    int (*terminate)(void);
    void *probe;
    void *inserted;
    void *state_get;
    void *ejected;
    void *make_active;
    void *startup;
};

extern const struct mmdev_io mme_mmdev_hb_srvr_changer;
extern char cd_changer_internal;
extern int sync_prio;

int srvr_init(void) __asm__("FUN_0817c060");

int srvr_init(void)
{
    struct srvr_loader_info info;
    pthread_attr_t attr;
    struct sched_param param;
    int policy;
    unsigned i;
    int rc;

    if (!cd_changer_internal)
        return 0;
    if (verbose > 2)
        MME_LOG(5, "init", 995, 3, "mmdev plugin \"%s\" initializing.", mme_mmdev_hb_srvr_changer.name);
    srvr_slots = malloc(6 * sizeof(struct srvr_slot));
    if (srvr_slots == NULL) {
        MME_LOG(1, "init", 1002, 0, "Unable to allocate array of slot information.");
        return -1;
    }
    for (i = 0; i < srvr_maxslots; i++) {
        srvr_slots[i].msid = 0;
        srvr_slots[i].status = 0;
        srvr_slots[i].state = 0;
    }
    srvr_fd = open64("/srv/hbdrv0", O_RDWR);
    if (srvr_fd == -1) {
        MME_LOG(1, "init", 1019, 0, "Unable to open device \"%s\": %s (%d).", "/srv/hbdrv0", strerror(errno), errno);
        free(srvr_slots);
        srvr_slots = NULL;
        return -1;
    }
    memset(&info, 0, sizeof(info));
    rc = devctl(srvr_fd, 0xc10c0506, &info, sizeof(info), NULL);
    if (rc != 0) {
        MME_LOG(2, "init", 1031, 0, "devctl DCMD_HBDRV_GETLOADERINFO failed: %s (%d).", strerror(rc), rc);
        close(srvr_fd);
        goto fail;
    }
    srvr_nslots = info.slots.count;
    if (srvr_nslots > 6) {
        MME_LOG(1, "init", 1042, 0, "Maximum number of slots is too high for source code; must change and recompile.");
        close(srvr_fd);
        free(srvr_slots);
        srvr_slots = NULL;
        return -1;
    }
    srvr_status_handle(&info);
    pthread_attr_init(&attr);
    if (srvr_prio != 0) {
        rc = pthread_getschedparam(pthread_self(), &policy, &param);
        if (rc != 0) {
            if (verbose > 0)
                MME_LOG(3, "init", 1069, 1, "Error getting scheduling; cannot adjust monitor priority: %s (%d).", strerror(rc), rc);
        } else {
            param.sched_priority += srvr_prio;
            rc = pthread_attr_setschedparam(&attr, &param);
            if (rc != 0) {
                if (verbose > 0)
                    MME_LOG(3, "init", 1076, 1, "Error setting monitor priority to %d: %s (%d).", sync_prio, strerror(rc), rc);
            } else {
                rc = pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
                if (rc != 0) {
                    if (verbose > 0)
                        MME_LOG(3, "init", 1083, 1, "Error setting monitor thread attributes to explicit: %s (%d).", strerror(rc), rc);
                } else if (verbose > 3) {
                    MME_LOG(5, "init", 1088, 4, "mmdev plugin \"%s\" monitor thread priority set to %d.", mme_mmdev_hb_srvr_changer.name, param.sched_priority);
                }
            }
        }
    }
    rc = pthread_create(&srvr_tid, &attr, srvr_device_monitor, NULL);
    if (rc != 0) {
        MME_LOG(2, "init", 1096, 0, "Unable to start monitor thread: %s (%d).", strerror(rc), rc);
        goto fail;
    }
    pthread_attr_destroy(&attr);
    return 0;
fail:
    free(srvr_slots);
    srvr_slots = NULL;
    errno = rc;
    return -1;
}

int srvr_terminate(void) __asm__("FUN_0817c500");

int srvr_terminate(void)
{
    int rc;

    if (cd_changer_internal) {
        if (verbose > 2)
            MME_LOG(5, "terminate", 1125, 3, "mmdev plugin \"%s\" terminating.", mme_mmdev_hb_srvr_changer.name);
        if (srvr_tid != -1) {
            if (pthread_mutex_lock(&srvr_mutex) != 0) {
                MME_LOG(1, "terminate", 1133, 0, "Could not lock cancel mutex");
                return -1;
            }
            rc = pthread_cancel(srvr_tid);
            pthread_mutex_unlock(&srvr_mutex);
            if (rc == 0) {
                rc = pthread_join(srvr_tid, NULL);
                if (rc != 0 && rc != ESRCH)
                    MME_LOG(2, "terminate", 1140, 0, "Unable to terminate monitor thread: %s (%d).", strerror(rc), rc);
            }
            if (srvr_fd != -1) {
                devctl(srvr_fd, 0x8004050a, &srvr_notify, sizeof(srvr_notify), NULL);
                close(srvr_fd);
                srvr_fd = -1;
            }
            mmpl_disconnect(&srvr_db);
        }
        free(srvr_slots);
        srvr_slots = NULL;
    }
    return 0;
}

struct ms_info {
    char *serial;
    int rating;
    int state;
    int type;
    char *name;
    char *volname;
};

struct probe_req {
    const char *path;
    const char *location;
    int type;
};

struct srvr_mmpl {
    void *hdl;
    char rest[0x588 - 4];
};

int sql_exec_uint64(void *db, int flags, const char *sql, struct sql_arg *args, int nargs, uint64_t *out);

int srvr_probe(struct probe_req *req, struct ms_info *res) __asm__("FUN_0817c6a0");

int srvr_probe(struct probe_req *req, struct ms_info *res)
{
    struct srvr_mmpl db;
    struct sql_arg arg;
    char location[8];
    uint64_t slottype;
    char *err;
    int slot;
    int rc;

    if (verbose > 2)
        MME_LOG(5, "probe", 1206, 3, "mmdev plugin \"%s\" probing path \"%s\" location \"%s\".", mme_mmdev_hb_srvr_changer.name, req->path, req->location ? req->location : "<none>");
    if (!cd_changer_internal) {
        res->rating = cd_changer_internal;
        return 0;
    }
    if (mmpl_connect(&db, mmedb) == -1) {
        MME_LOG(2, "probe", 1223, 0, "Unable to connect to MME database.");
        return -1;
    }
    arg.idx = 1;
    arg.type = 3;
    arg.len = strlen(req->path);
    arg.data = (void *)req->path;
    rc = sql_exec_uint64(&db, 322, "SELECT slottype  FROM slots WHERE path=?1 LIMIT 1;", &arg, 1, &slottype);
    if (rc == -1) {
        err = qdb_geterrmsg(db.hdl);
        MME_LOG(171, "probe", 1235, 0, "Unable to get slottype for path \"%s\". (qdb error: %s)", req->path, err ? err : "null");
        mmpl_disconnect(&db);
        return -1;
    }
    mmpl_disconnect(&db);
    if (rc == 0) {
        res->rating = rc;
        return 0;
    }
    if (slottype != 6) {
        res->rating = 0;
        return 0;
    }
    if (req->location != NULL) {
        slot = atoi(req->location + strlen(srvr_slot_prefix));
        if (slot == 0) {
            MME_LOG(2, "probe", 1270, 0, "Probing of location \"%s\" not valid.", req->location);
            return -1;
        }
        res->state = srvr_slot_state(slot);
        if (res->state == 2 || res->state == 3)
            res->name = strdup(req->location);
    } else {
        slot = srvr_active_slot_get();
        if (slot <= 0) {
            MME_LOG(2, "probe", 1285, 0, "Media store at \"%s\" is not in active slot.", req->path);
            return -1;
        }
        res->state = 3;
        sprintf(location, "%s%d", srvr_slot_prefix, slot);
        res->name = strdup(location);
    }
    res->rating = 50;
    res->type = 0;
    res->serial = NULL;
    res->volname = NULL;
    return 0;
}

int srvr_mediastore_monitor_start(const char *path, uint64_t msid, unsigned slot) __asm__("FUN_0817c960");

int srvr_mediastore_monitor_start(const char *path, uint64_t msid, unsigned slot)
{
    int rc;

    if (slot > 6) {
        MME_LOG(2, "mediastore_monitor_start", 1318, 0, "Request to monitor slot %u is invalid.", slot);
        errno = EINVAL;
        return -1;
    }
    slot--;
    rc = pthread_mutex_lock(&srvr_slots_mutex);
    if (rc != 0) {
        MME_LOG(1, "mediastore_monitor_start", 1327, 0, "Error taking file descriptor list mutex: %s (%d).", strerror(rc), rc);
        return -1;
    }
    if (srvr_slots[slot].msid != 0) {
        MME_LOG(2, "mediastore_monitor_start", 1335, 0, "A media store in slot %u is already being monitored.", slot + 1);
        errno = EBUSY;
        rc = -1;
    } else {
        srvr_slots[slot].msid = msid;
        strncpy(srvr_slots[slot].path, path, sizeof(srvr_slots[slot].path) - 1);
        srvr_slots[slot].path[sizeof(srvr_slots[slot].path) - 1] = '\0';
    }
    pthread_mutex_unlock(&srvr_slots_mutex);
    if (rc == 0 && verbose > 3)
        MME_LOG(5, "mediastore_monitor_start", 1347, 4, "Monitoring media store at \"%s\" in slot %u.", path, slot);
    return rc;
}

int srvr_inserted_mediastore(void *db, const char *path, const char *location, uint64_t msid, int *state) __asm__("FUN_0817cb20");

int srvr_inserted_mediastore(void *db, const char *path, const char *location, uint64_t msid, int *state)
{
    int slot;

    if (verbose > 2)
        MME_LOG(5, "inserted", 1388, 3, "mmdev plugin \"%s\" inserting mediastore path \"%s\", location \"%s\", ID %llu.", mme_mmdev_hb_srvr_changer.name, path, location ? location : "<none>", msid);
    if (location == NULL) {
        slot = srvr_active_slot_get();
        if (slot <= 0) {
            MME_LOG(2, "inserted", 1396, 0, "Unable to get slot for device at path \"%s\".", path);
            return -1;
        }
    } else {
        slot = atoi(location + strlen(srvr_slot_prefix));
        if (slot == 0) {
            MME_LOG(2, "inserted", 1405, 0, "Probing of location \"%s\" not valid.", location);
            errno = EINVAL;
            return -1;
        }
    }
    if (srvr_mediastore_monitor_start(path, msid, slot) == -1)
        return -1;
    *state = srvr_slot_state(slot);
    return 0;
}

int srvr_state_get(void *db, const char *path, uint64_t msid, int *state, char *buf, unsigned size) __asm__("FUN_0817cc80");

int srvr_state_get(void *db, const char *path, uint64_t msid, int *state, char *buf, unsigned size)
{
    unsigned i;
    int rc;

    if (verbose > 2)
        MME_LOG(5, "state_get", 1437, 3, "mmdev plugin \"%s\" getting state of media store with ID %llu at \"%s\".", mme_mmdev_hb_srvr_changer.name, msid, path);
    rc = pthread_mutex_lock(&srvr_slots_mutex);
    if (rc != 0) {
        MME_LOG(1, "state_get", 1442, 0, "Error taking file descriptor list mutex: %s (%d).", strerror(rc), rc);
        return 0;
    }
    rc = 0;
    for (i = 0; i < srvr_maxslots; i++) {
        if (srvr_slots[i].msid == msid) {
            *state = srvr_slot_state(i + 1);
            if (*state == 0) {
                MME_LOG(2, "state_get", 1451, 0, "Unable to get state of slot %u.", i + 1);
                rc = -1;
                break;
            }
            if (buf != NULL)
                snprintf(buf, size, "%s%d", srvr_slot_prefix, i + 1);
            if (verbose > 3)
                MME_LOG(5, "state_get", 1462, 4, "Media store with ID %llu in slot %u is %s.", msid, i + 1, mme_ms_state_str(*state));
            break;
        }
    }
    pthread_mutex_unlock(&srvr_slots_mutex);
    return rc;
}

int srvr_ejected(void *db, const char *path, uint64_t msid) __asm__("FUN_0817ce40");
int srvr_make_active(void *db, const char *path, uint64_t msid) __asm__("FUN_0817cfa0");
int srvr_startup(void **db) __asm__("FUN_0817d020");

int srvr_ejected(void *db, const char *path, uint64_t msid)
{
    unsigned i;
    int rc;

    if (verbose > 2)
        MME_LOG(5, "ejected", 1480, 3, "mmdev plugin \"%s\" ejecting mediastore path \"%s\", ID %llu.", mme_mmdev_hb_srvr_changer.name, path, msid);
    rc = pthread_mutex_lock(&srvr_slots_mutex);
    if (rc != 0) {
        MME_LOG(1, "ejected", 1485, 0, "Error taking file descriptor list mutex: %s (%d).", strerror(rc), rc);
        errno = rc;
        return -1;
    }
    for (i = 0; i < srvr_maxslots; i++) {
        if (srvr_slots[i].msid == msid) {
            srvr_slots[i].msid = 0;
            rc = 0;
            break;
        }
    }
    pthread_mutex_unlock(&srvr_slots_mutex);
    if (rc == -1) {
        MME_LOG(2, "ejected", 1502, 0, "Media store with ID %llu not monitored by %s.", msid, mme_mmdev_hb_srvr_changer.name);
        errno = ENOENT;
    }
    return rc;
}

int srvr_make_active(void *db, const char *path, uint64_t msid)
{
    if (verbose > 2)
        MME_LOG(5, "make_active", 1527, 3, "mmdev plugin \"%s\" called to make media store at \"%s\" with ID %llu active.", mme_mmdev_hb_srvr_changer.name, path, msid);
    errno = ENOTSUP;
    return -1;
}

int srvr_startup(void **db)
{
    if (!cd_changer_internal)
        return 0;
    return srvr_check_available(db, "/fs/cd0");
}

const struct mmdev_io mme_mmdev_hb_srvr_changer = {
    "hb-srvr-changer",
    0x100,
    srvr_init,
    srvr_terminate,
    srvr_probe,
    srvr_inserted_mediastore,
    srvr_state_get,
    srvr_ejected,
    srvr_make_active,
    srvr_startup,
};
