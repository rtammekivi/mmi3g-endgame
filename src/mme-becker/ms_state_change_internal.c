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

extern struct ms_cache *ms_cache_head __asm__("d_0822bc1c");
extern const char msg_mss_tid[] __asm__("s_0820ea64");

int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
const char *mme_ms_state_str(int state);
int ms_cache_find(uint64_t msid, struct ms_cache **out) __asm__("FUN_08193d00");
int mediastores_entry_update(void **db, uint64_t msid, unsigned state, const char *location, unsigned slotid, const char *mountpath, char lastseen) __asm__("FUN_081944c0");
int mediastores_entry_update_lastseen(void **db, uint64_t msid) __asm__("FUN_08194400");
int ms_event_emit(void **db, uint64_t msid, int state, int prev, int *action) __asm__("FUN_081947e0");
int ms_mmdev_insert(void **db, struct ms_cache *e, int *state) __asm__("FUN_08194fc0");
int ms_state_change_mounts(unsigned oldstate, unsigned newstate, char remount) __asm__("FUN_08196000");
int state_change_nonexistent_active(void **db, struct ms_cache *e, char autosync) __asm__("FUN_08195560");
int state_change_available(void **db, struct ms_cache *e, const char *location) __asm__("FUN_081956c0");
int state_change_active(void **db, struct ms_cache *e, const char *location, char autosync) __asm__("FUN_08195780");
int state_change_delete(void **db, struct ms_cache *e) __asm__("FUN_08195880");
int state_change_unavailable(void **db, struct ms_cache *e) __asm__("FUN_08195940");
int state_change_available_active(void **db, struct ms_cache *e, char autosync, char lastseen) __asm__("FUN_08195a40");
int state_change_active_delete(void **db, struct ms_cache *e) __asm__("FUN_08195ca0");
int state_change_active_nonexistent(void **db, struct ms_cache *e) __asm__("FUN_08195d80");
int state_change_active_available(void **db, struct ms_cache *e, char lastseen) __asm__("FUN_08195e80");
int state_change_active_active(void **db, struct ms_cache *e, char autosync, char lastseen) __asm__("FUN_08195f20");

int ms_state_change_internal(void **db, struct ms_cache *e, int newstate, const char *location, const char *mountpath, char startup, char autosync) __asm__("FUN_08196080");

int ms_state_change_internal(void **db, struct ms_cache *e, int newstate, const char *location, const char *mountpath, char startup, char autosync)
{
    struct sql_arg args[2];
    void *res;
    struct ms_cache *other;
    struct ms_cache *p;
    uint64_t msid;
    int oldstate;
    int requested;
    int rc;

    oldstate = e->state;
    rc = 0;
    if (ms_state_change_mounts(oldstate, newstate, startup)) {
        requested = newstate;
        rc = ms_mmdev_insert(db, e, &newstate);
        if (rc == -1) {
        if (errno == EBUSY) {
            msid = 0;
            args[0].idx = 1;
            args[0].type = 3;
            args[0].len = strlen(mountpath);
            args[0].data = (void *)mountpath;
            args[1].idx = 2;
            args[1].type = 3;
            args[1].len = strlen(location);
            args[1].data = (void *)location;
            rc = sql_exec(db, 0xe5, "SELECT msid  FROM mediastores WHERE mountpath=?1   AND location=?2 LIMIT 1;", args, 2, &res);
            if (rc == -1) {
                MME_LOG(2, "ms_state_change_internal", 2155, 0, "Unable to look for exiting mediastore at \"%s:%s\".", mountpath, location);
                return -1;
            }
            if (qdb_rows(res) == 1)
                msid = *(uint64_t *)qdb_cell(res, 0, 0);
            qdb_freeresult(res);
            if (msid != 0) {
                other = NULL;
                if ((rc = ms_cache_find(msid, &other)) == -1) {
                    MME_LOG(2, "ms_state_change_internal", 2173, 0, "No cache entry found for media store with ID %llu at \"%s:%s\".", msid, mountpath, location);
                    return -1;
                }
                if ((rc = ms_state_change_internal(db, other, 1, NULL, mountpath, 0, 0)) == -1) {
                    MME_LOG(2, "ms_state_change_internal", 2185, 0, "Unable to remove mediastore with ID %llu at \"%s:%s\".", msid, mountpath, location);
                    return -1;
                }
                rc = ms_mmdev_insert(db, e, &newstate);
            }
        }
        if (rc == -1)
            return rc;
        }
        if (requested != newstate && verbose > 2)
            MME_LOG(5, "ms_state_change_internal", 2205, 3, "New state of media store %llu changed from %s to %s.", e->msid, mme_ms_state_str(requested), mme_ms_state_str(newstate));
    }
    if (verbose > 2)
        MME_LOG(5, "ms_state_change_internal", 2213, 3, "Media store %llu state change: %s->%s; location \"%s\"->\"%s\".", e->msid, mme_ms_state_str(oldstate), mme_ms_state_str(newstate), e->location ? e->location : "<none>", location ? location : "<none>");
    for (p = ms_cache_head; p != NULL; p = p->next) {
        if (verbose > 5)
            MME_LOG(5, "ms_state_change_internal", 2215, 6, "ms cache: MSID: %llu %s; name: %s; path: %s; id: %s; drvr id: %s.", p->msid, mme_ms_state_str(p->state), p->name ? p->name : "<>", p->path ? p->path : "<>", p->id ? p->id : "<>", p->drvid ? p->drvid : "<>");
    }
    switch (oldstate) {
    case 0:
        switch (newstate) {
        case 0:
        case 1:
            MME_LOG(2, "ms_state_change_internal", 2225, 0, "Request for invalid transition for media store with ID %llu; from nonexistent to %s.", e->msid, mme_ms_state_str(newstate));
            rc = -1;
            break;
        case 2:
            rc = mediastores_entry_update(db, e->msid, 2, e->location, e->slotid, e->path, 1);
            do { if (rc == -1) break; e->state = 2;
            ms_event_emit(db, e->msid, 0, newstate, NULL); } while (0);
            break;
        case 3:
            if (verbose >= 0)
                MME_LOG(5, "ms_state_change_internal", 2254, 0, msg_mss_tid, e->plugin, pthread_self());
            rc = state_change_nonexistent_active(db, e, autosync);
            break;
        }
        break;
    case 1:
        switch (newstate) {
        case 0:
        case 1:
            MME_LOG(2, "ms_state_change_internal", 2270, 0, "Request for invalid transition for media store with ID %llu; from nonexistent to %s.", e->msid, mme_ms_state_str(newstate));
            rc = -1;
            break;
        case 2:
            rc = state_change_available(db, e, location);
            break;
        case 3:
            rc = state_change_active(db, e, location, autosync);
            break;
        }
        break;
    case 2:
        switch (newstate) {
        case 0:
            rc = state_change_delete(db, e);
            if (rc == 0)
                e = NULL;
            break;
        case 1:
            rc = state_change_unavailable(db, e);
            if (rc == 0)
                e = NULL;
            break;
        case 2:
            if (!startup) {
                MME_LOG(2, "ms_state_change_internal", 2303, 0, "Attempt to make media store with ID %llu at \"%s\" available from available when not at startup.", e->msid, e->path);
                rc = -1;
            } else
                rc = mediastores_entry_update_lastseen(db, e->msid);
            break;
        case 3:
            rc = state_change_available_active(db, e, autosync, startup);
            break;
        }
        break;
    case 3:
        switch (newstate) {
        case 0:
            rc = state_change_active_delete(db, e);
            if (rc == 0)
                e = NULL;
            break;
        case 1:
            rc = state_change_active_nonexistent(db, e);
            if (rc == 0)
                e = NULL;
            break;
        case 2:
            rc = state_change_active_available(db, e, startup);
            break;
        case 3:
            if (!startup) {
                MME_LOG(2, "ms_state_change_internal", 2338, 0, "Attempt to make media store with ID %llu at \"%s\" active from active when not at startup.", e->msid, e->path);
                rc = -1;
            } else
                rc = state_change_active_active(db, e, autosync, startup);
            break;
        }
        break;
    }
    for (p = ms_cache_head; p != NULL; p = p->next) {
        if (verbose > 5)
            MME_LOG(5, "ms_state_change_internal", 2349, 6, "ms cache: MSID: %llu %s; name: %s; path: %s; id: %s; drvr id: %s.", p->msid, mme_ms_state_str(p->state), p->name ? p->name : "<>", p->path ? p->path : "<>", p->id ? p->id : "<>", p->drvid ? p->drvid : "<>");
    }
    return rc;
}

__asm__(".global s_0820ef74\n\t.set s_0820ef74, .LC7");
__asm__(".global s_0820ef7c\n\t.set s_0820ef7c, .LC8");
__asm__(".global s_0820efc0\n\t.set s_0820efc0, .LC9");
