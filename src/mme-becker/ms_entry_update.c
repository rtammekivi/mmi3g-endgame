#include "mmeint.h"

uint64_t mmpl_get_time_now(void);
const char *mme_ms_state_str(int state);

int mediastores_entry_update(void *db, uint64_t msid, unsigned state, const char *location, unsigned slotid, const char *mountpath, char lastseen) __asm__("FUN_081944c0");

int mediastores_entry_update(void *db, uint64_t msid, unsigned state, const char *location, unsigned slotid, const char *mountpath, char lastseen)
{
    struct sql_arg args[8];
    uint64_t active, available, fullsyncflags, now;

    active = 0;
    available = 0;
    fullsyncflags = 0;
    switch (state) {
    case 0:
        MME_LOG(2, "mediastores_entry_update", 538, 0, "Invalid media state for database entry attempted (nonexistent).");
        errno = EINVAL;
        return -1;
    case 1:
        break;
    case 2:
        available = 1;
        fullsyncflags = -1;
        break;
    case 3:
        active = 1;
        available = 1;
        fullsyncflags = -1;
        break;
    }
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &msid;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &active;
    args[2].idx = 3;
    args[2].type = 1;
    args[2].len = 8;
    args[2].data = &available;
    do {
        if (location != NULL) {
            args[3].idx = 4;
            args[3].type = 3;
            args[3].len = strlen(location);
            args[3].data = (void *)location;
        } else {
            args[3].idx = 4;
            args[3].type = 6;
            args[3].len = 0;
            args[3].data = NULL;
        }
    } while (0);
    args[4].idx = 5;
    args[4].type = 1;
    args[4].value = slotid;
    args[4].len = 8;
    args[4].data = &args[4].value;
    do {
        if (mountpath != NULL) {
            args[5].idx = 6;
            args[5].type = 3;
            args[5].len = strlen(mountpath);
            args[5].data = (void *)mountpath;
        } else {
            args[5].idx = 6;
            args[5].type = 6;
            args[5].len = 0;
            args[5].data = NULL;
        }
    } while (0);
    args[6].idx = 7;
    args[6].type = 1;
    args[6].len = 8;
    args[6].data = &fullsyncflags;
    if (lastseen) {
        now = mmpl_get_time_now();
        args[7].idx = 8;
        args[7].type = 1;
        args[7].len = 8;
        args[7].data = &now;
        if (sql_exec(db, 0xe2, "UPDATE mediastores   SET active    = ?2,       available = ?3,       location  = ?4,       slotid    = ?5,       mountpath = ?6,       fullsyncflags=((SELECT fullsyncflags FROM mediastores WHERE msid = ?1) & ?7),       lastseen  = ?8 WHERE msid      = ?1;", args, 8, NULL) == -1)
            return -1;
    } else {
        if (sql_exec(db, 0xe1, "UPDATE mediastores   SET active    = ?2,       available = ?3,       location  = ?4,       slotid    = ?5,       mountpath = ?6,       fullsyncflags=((SELECT fullsyncflags FROM mediastores WHERE msid = ?1) & ?7) WHERE msid      = ?1;", args, 7, NULL) == -1)
            return -1;
    }
    if (verbose > 2)
        MME_LOG(5, "mediastores_entry_update", 596, 3, "Set database state to %s for media store with ID %llu.", mme_ms_state_str(state), msid);
    return 0;
}
