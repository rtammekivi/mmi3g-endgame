#include "mmeint.h"
#include <pthread.h>

struct ms_cache {
    struct ms_cache *next;
    int pad4;
    uint64_t msid;
    char *id;
    char *name;
    char *path;
    int pad28;
    int state;
    void *mmdev;
    void *plugin;
    char *drvid;
    char *mssname;
    char *location;
    unsigned storage_type;
    unsigned slotid;
    short devtype;
};

extern const char msg_mss_tid[] __asm__("s_0820ea64");
extern const char str_empty[] __asm__("s_0820e678");

int mediastores_entry_update(void **db, uint64_t msid, unsigned state, const char *location, unsigned slotid, const char *mountpath, char lastseen) __asm__("FUN_081944c0");
int ms_cache_location_update(struct ms_cache *e, const char *loc) __asm__("FUN_08194060");
int slots_table_set_active(void *hdl, uint64_t slotid, uint64_t msid) __asm__("FUN_08194300");
int ms_device_type_get(void **db, uint64_t msid, short *type);
int update_identifier(void **db, struct ms_cache *e) __asm__("FUN_08194ca0");
int ms_mss_mount(void **db, struct ms_cache *e) __asm__("FUN_081950c0");
int ms_event_emit(void **db, uint64_t msid, int state, int prev, int *action) __asm__("FUN_081947e0");
int ms_attempt_sync(void **db, char autosync, struct ms_cache *e, int *busy) __asm__("FUN_08194900");

int ms_delete(void **db, uint64_t msid);
int ms_mmdev_eject(void **db, struct ms_cache *e) __asm__("FUN_08195040");
int ms_delete_on_ejection(void **db, struct ms_cache *e) __asm__("FUN_08195460");
int ms_cache_remove(struct ms_cache *e) __asm__("FUN_08193e80");
void ms_cache_free(struct ms_cache *e) __asm__("FUN_08193ec0");
int mediastores_entry_update_lastseen(void **db, uint64_t msid) __asm__("FUN_08194400");
int slots_table_set_inactive(void *hdl, uint64_t msid) __asm__("FUN_08194240");
int ms_mss_unmount(void **db, struct ms_cache *e) __asm__("FUN_081951e0");
int sql_exec_uint64(void **db, int flags, const char *sql, struct sql_arg *args, int nargs, uint64_t *out);
int mmpl_ms_updateCapabilities(void **db, uint64_t msid, uint64_t *caps);
int mmpl_createdevfid(void **db, uint64_t msid, const char *name, int type, int a, int b);

extern char option_undocumented_disable_play_file_and_device_fid;

int state_change_nonexistent_active(void **db, struct ms_cache *e, char autosync) __asm__("FUN_08195560");
int state_change_available(void **db, struct ms_cache *e, const char *location) __asm__("FUN_081956c0");
int state_change_active(void **db, struct ms_cache *e, const char *location, char autosync) __asm__("FUN_08195780");
int state_change_available_active(void **db, struct ms_cache *e, char autosync, char lastseen) __asm__("FUN_08195a40");
int state_change_delete(void **db, struct ms_cache *e) __asm__("FUN_08195880");
int state_change_active_delete(void **db, struct ms_cache *e) __asm__("FUN_08195ca0");
int state_change_active_nonexistent(void **db, struct ms_cache *e) __asm__("FUN_08195d80");
int state_change_active_available(void **db, struct ms_cache *e, char lastseen) __asm__("FUN_08195e80");
int state_change_active_active(void **db, struct ms_cache *e, char autosync, char lastseen) __asm__("FUN_08195f20");
int ms_state_change_mounts(unsigned oldstate, unsigned newstate, char remount) __asm__("FUN_08196000");
int state_change_unavailable(void **db, struct ms_cache *e) __asm__("FUN_08195940");

int state_change_nonexistent_active(void **db, struct ms_cache *e, char autosync)
{
    int action;

    if (verbose >= 0)
        MME_LOG(5, "state_change_nonexistent_active", 1245, 0, msg_mss_tid, e->plugin, pthread_self());
    if (mediastores_entry_update(db, e->msid, 3, e->location, e->slotid, e->path, 1) == -1)
        return -1;
    e->state = 3;
    if (slots_table_set_active(*db, e->slotid, e->msid) == -1)
        return -1;
    ms_device_type_get(db, e->msid, &e->devtype);
    if (verbose >= 0)
        MME_LOG(5, "state_change_nonexistent_active", 1279, 0, msg_mss_tid, e->plugin, pthread_self());
    if (ms_mss_mount(db, e) == -1)
        return -1;
    ms_event_emit(db, e->msid, 0, 3, &action);
    e->state = 3;
    if (ms_attempt_sync(db, autosync, e, &action) == -1)
        return -1;
    return 0;
}

int state_change_available(void **db, struct ms_cache *e, const char *location)
{
    if (mediastores_entry_update(db, e->msid, 2, location, e->slotid, e->path, 1) == -1)
        return -1;
    e->state = 2;
    ms_cache_location_update(e, location);
    ms_event_emit(db, e->msid, 1, 2, NULL);
    return 0;
}

int state_change_active(void **db, struct ms_cache *e, const char *location, char autosync)
{
    int action;

    if (mediastores_entry_update(db, e->msid, 3, location, e->slotid, e->path, 1) == -1)
        return -1;
    e->state = 3;
    ms_cache_location_update(e, location);
    if (slots_table_set_active(*db, e->slotid, e->msid) == -1)
        return -1;
    ms_device_type_get(db, e->msid, &e->devtype);
    if (e->id == NULL && update_identifier(db, e) == -1)
        return -1;
    if (ms_mss_mount(db, e) == -1)
        return -1;
    ms_event_emit(db, e->msid, 1, 3, &action);
    if (ms_attempt_sync(db, autosync, e, &action) == -1)
        return -1;
    return 0;
}

int state_change_delete(void **db, struct ms_cache *e)
{
    if (mediastores_entry_update(db, e->msid, 1, str_empty, 0, str_empty, 1) == -1)
        return -1;
    if (ms_delete(db, e->msid) == -1)
        return -1;
    if (ms_mmdev_eject(db, e) == -1)
        return -1;
    ms_event_emit(db, e->msid, 2, 0, NULL);
    ms_cache_remove(e);
    ms_cache_free(e);
    return 0;
}

int state_change_unavailable(void **db, struct ms_cache *e)
{
    if (ms_delete_on_ejection(db, e))
        return state_change_delete(db, e);
    if (mediastores_entry_update(db, e->msid, 1, str_empty, 0, str_empty, 1) == -1)
        return -1;
    e->state = 1;
    ms_cache_location_update(e, str_empty);
    if (ms_mmdev_eject(db, e) == -1)
        return -1;
    ms_event_emit(db, e->msid, 2, 1, NULL);
    ms_cache_remove(e);
    ms_cache_free(e);
    return 0;
}

int state_change_available_active(void **db, struct ms_cache *e, char autosync, char lastseen)
{
    struct sql_arg args[1];
    uint64_t slotid;
    uint64_t caps;
    int action;

    if (e->slotid == 0) {
        args[0].idx = 1;
        args[0].type = 3;
        args[0].len = strlen(e->path);
        args[0].data = e->path;
        if (sql_exec_uint64(db, 0xe3, "SELECT slotid  FROM slots WHERE path=?1 LIMIT 1;", args, 1, &slotid) != 1) {
            MME_LOG(2, "state_change_available_active", 1626, 0, "No slots table row found for path \"%s\".", e->path);
            return -1;
        }
        e->slotid = slotid;
    }
    if (mediastores_entry_update(db, e->msid, 3, e->location, e->slotid, e->path, lastseen) == -1)
        return -1;
    e->state = 3;
    if (slots_table_set_active(*db, e->slotid, e->msid) == -1)
        return -1;
    if (e->id == NULL) {
        caps = 0;
        if (update_identifier(db, e) == -1)
            return -1;
        if (mmpl_ms_updateCapabilities(db, e->msid, &caps) == -1) {
            if (verbose > 0)
                MME_LOG(3, "state_change_available_active", 1687, 1, "Could not update capabilities for media store %llu: %s (%d).", e->msid, strerror(errno), errno);
        } else if ((caps & 0x400) || (!option_undocumented_disable_play_file_and_device_fid && (caps & 0x2000))) {
            mmpl_createdevfid(db, e->msid, e->name, 5, 0, 0);
        }
        ms_device_type_get(db, e->msid, &e->devtype);
    }
    if (ms_mss_mount(db, e) == -1)
        return -1;
    ms_event_emit(db, e->msid, 2, 3, &action);
    if (ms_attempt_sync(db, autosync, e, &action) == -1)
        return -1;
    return 0;
}

int state_change_active_delete(void **db, struct ms_cache *e)
{
    if (mediastores_entry_update(db, e->msid, 1, str_empty, 0, str_empty, 1) == -1)
        return -1;
    if (ms_delete(db, e->msid) == -1)
        return -1;
    if (slots_table_set_inactive(*db, e->msid) == -1)
        return -1;
    if (ms_mss_unmount(db, e) == -1)
        return -1;
    if (ms_mmdev_eject(db, e) == -1)
        return -1;
    ms_event_emit(db, e->msid, 3, 0, NULL);
    ms_cache_remove(e);
    ms_cache_free(e);
    return 0;
}

int state_change_active_nonexistent(void **db, struct ms_cache *e)
{
    if (ms_delete_on_ejection(db, e))
        return state_change_active_delete(db, e);
    if (mediastores_entry_update(db, e->msid, 1, str_empty, 0, str_empty, 1) == -1)
        return -1;
    if (slots_table_set_inactive(*db, e->msid) == -1)
        return -1;
    if (ms_mss_unmount(db, e) == -1)
        return -1;
    if (ms_mmdev_eject(db, e) == -1)
        return -1;
    ms_event_emit(db, e->msid, 3, 1, NULL);
    ms_cache_remove(e);
    ms_cache_free(e);
    return 0;
}

int state_change_active_available(void **db, struct ms_cache *e, char lastseen)
{
    if (mediastores_entry_update(db, e->msid, 2, e->location, 0, e->path, lastseen) == -1)
        return -1;
    e->slotid = 0;
    e->state = 2;
    if (slots_table_set_inactive(*db, e->msid) == -1)
        return -1;
    if (ms_mss_unmount(db, e) == -1)
        return -1;
    ms_event_emit(db, e->msid, 3, 2, NULL);
    return 0;
}

int state_change_active_active(void **db, struct ms_cache *e, char autosync, char lastseen)
{
    int action;

    action = 0;
    if (e->plugin == NULL) {
        MME_LOG(2, "state_change_active_active", 1989, 0, "Media store with ID %llu at \"%s\" active at startup has no MSS.", e->msid, e->path);
        return -1;
    }
    if (ms_mss_mount(db, e) == -1)
        return -1;
    if (lastseen && mediastores_entry_update_lastseen(db, e->msid) == -1)
        return -1;
    if (ms_attempt_sync(db, autosync, e, &action) == -1)
        return -1;
    return 0;
}

int ms_state_change_mounts(unsigned oldstate, unsigned newstate, char remount)
{
    int rc;

    rc = 0;
    switch (oldstate) {
    case 0:
        switch (newstate) {
        case 0:
        case 1:
            break;
        case 2:
        case 3:
            rc = 1;
            break;
        }
        break;
    case 1:
        switch (newstate) {
        case 0:
        case 1:
            break;
        case 2:
        case 3:
            rc = 1;
            break;
        }
        break;
    case 2:
        switch (newstate) {
        case 0:
        case 1:
            break;
        case 2:
        case 3:
            if (remount)
                rc = 1;
            break;
        }
        break;
    case 3:
        switch (newstate) {
        case 0:
        case 1:
            break;
        case 2:
        case 3:
            if (remount)
                rc = 1;
            break;
        }
        break;
    }
    return rc;
}

__asm__(".global s_0820ed50\n\t.set s_0820ed50, .LC4");
