#include <alloca.h>
#include <fcntl.h>
#include <pthread.h>
#include <sys/neutrino.h>
#include <sys/siginfo.h>
#include <sys/iomgr.h>
#include <unistd.h>
#include "db_cleanup.h"
#include "mmeint.h"
#include "xml.h"

struct media_type {
    const char *name;
    int type;
};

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
    void *reserved;
};

extern const struct mmdev_io mme_mmdev_io_fs_changer;

char *changer_infoxml = ".FS_info./info.xml";
char *changer_field_serial = "media/serial";
char *changer_field_slot = "media/slot";
char *changer_field_type = "media/type";
char *changer_field_driver = "device/driver";
char *changer_field_name = "media/name";
char *changer_drivers[] = { "hbextdrive", NULL };
struct media_type changer_media_types[] = {
    { "FS", 2 },
    { "AUDIOCD", 1 },
    { "DVDVIDEO", 6 },
    { "DVDAUDIO", 3 },
    { "VCD", 4 },
    { "UNKNOWN", 0 },
    { NULL, 0 },
};
char *changer_dev_name = ".FS_info./dev";
char *changer_short_dev_name = ".FS_info.";
pthread_t changer_monitor_tid = -1;
char changer_running = 0;
int changer_prio = 0;
int changer_chid = -1;
int changer_coid = -1;
unsigned changer_nslots = 6;
pthread_mutex_t changer_mutex = PTHREAD_MUTEX_INITIALIZER;
int changer_count = 0;

int device_fd_open(const char *path) __asm__("FUN_08178340");
int short_device_fd_open(const char *path) __asm__("FUN_081784a0");

int device_fd_open(const char *path)
{
    unsigned len;
    char *name;
    int fd;

    len = strlen(path) + strlen(changer_dev_name) + 2;
    name = alloca(len);
    if (name == NULL) {
        MME_LOG(2, "device_fd_open", 258, 0, "mmdev plugin \"%s\" unable to allocate %u bytes for filename.", mme_mmdev_io_fs_changer.name, len);
        errno = ENOMEM;
        return -1;
    }
    strcpy(name, path);
    strcat(name, "/");
    strcat(name, changer_dev_name);
    if (verbose > 3)
        MME_LOG(5, "device_fd_open", 266, 4, "Opening device fd named \"%s\".", name);
    fd = open64(name, O_RDONLY);
    if (fd == -1) {
        MME_LOG(2, "device_fd_open", 275, 0, "Cannot handle device at path \"%s\"; unable to open \"%s\": %s (%d).", path, name, strerror(errno), errno);
        return -1;
    }
    return fd;
}

int short_device_fd_open(const char *path)
{
    unsigned len;
    char *name;
    int fd;

    len = strlen(path) + strlen(changer_short_dev_name) + 2;
    name = alloca(len);
    if (name == NULL) {
        MME_LOG(2, "short_device_fd_open", 307, 0, "mmdev plugin \"%s\" unable to allocate %u bytes for filename.", mme_mmdev_io_fs_changer.name, len);
        return -1;
    }
    strcpy(name, path);
    strcat(name, "/");
    strcat(name, changer_short_dev_name);
    if (verbose > 3)
        MME_LOG(5, "short_device_fd_open", 314, 4, "Opening device fd named \"%s\".", name);
    fd = open64(name, O_RDONLY);
    if (fd == -1) {
        MME_LOG(2, "short_device_fd_open", 323, 0, "Cannot handle device at path \"%s\"; unable to open \"%s\": %s (%d).", path, name, strerror(errno), errno);
        return -1;
    }
    return fd;
}

struct changer_slot {
    uint64_t msid;
    int fd;
    unsigned slot;
    int state;
    char mountpath[260];
};

int devctl(int fd, int dcmd, void *data, int size, int *info);
const char *mme_ms_state_str(int state);
int ms_state_change(void *db, uint64_t msid, int state, const char *a, const char *b, char c);

int slot_state_get(int fd, unsigned slot, int *state) __asm__("FUN_08178600");
int event_handle(void *db, struct changer_slot *s) __asm__("FUN_08178760");

int slot_state_get(int fd, unsigned slot, int *state)
{
    unsigned char st[0x404];
    int active;
    int rc;

    active = -1;
    rc = devctl(fd, 0xc4040c40, st, sizeof(st), NULL);
    if (rc == EBADF) {
        *state = 1;
        return 0;
    }
    if (rc != 0) {
        if (verbose >= 0)
            MME_LOG(3, "slot_state_get", 360, 0, "Error getting device status: %s (%d).", strerror(rc), rc);
        return -1;
    }
    if ((unsigned char)(st[0] >> 5) == 0) {
        active = ((st[1] & 7) << 5) | (st[0] & 31);
        if (verbose > 3)
            mme_log(5, "slot_state_get", 370, 4, "Active slot is %d; this slot is %u.", active, slot);
    } else {
        if (verbose > 3)
            MME_LOG(5, "slot_state_get", 372, 4, "Changer is not ready.");
    }
    if (active != -1 && slot == active)
        *state = 3;
    else
        *state = 2;
    return 0;
}

int event_handle(void *db, struct changer_slot *s)
{
    char name[8];
    int state;

    if (verbose > 3)
        MME_LOG(5, "event_handle", 403, 4, "Handling event for media store with ID %llu at \"%s\".", s->msid, s->mountpath);
    if (slot_state_get(s->fd, s->slot, &state) == -1)
        return -1;
    if (state != s->state) {
        snprintf(name, sizeof(name), "slot%u", s->slot);
        switch (state) {
        case 0:
        case 1:
            MME_LOG(2, "event_handle", 434, 0, "Invalid state transition from %s to %s found.", mme_ms_state_str(s->state), mme_ms_state_str(state));
            return -1;
        case 2:
        case 3:
            ms_state_change(db, s->msid, state, name, s->mountpath, 0);
            break;
        }
    }
    s->state = state;
    return 0;
}

extern struct changer_slot changer_slots[] __asm__("d_0822dde8");

int changer_arm(int idx) __asm__("FUN_08178880");
int changer_disarm(int idx) __asm__("FUN_081788e0");
void *monitor_loop(void *arg) __asm__("FUN_08178920");

int changer_arm(int idx)
{
    struct sigevent ev;

    SIGEV_PULSE_INIT(&ev, changer_coid, -1, 0, idx);
    return ionotify(changer_slots[idx].fd, _NOTIFY_ACTION_POLLARM, _NOTIFY_COND_OBAND, &ev);
}

int changer_disarm(int idx)
{
    return ionotify(changer_slots[idx].fd, _NOTIFY_ACTION_POLLARM, _NOTIFY_COND_OBAND, NULL);
}

void *monitor_loop(void *arg)
{
    char db[0x588];
    struct _pulse pulse;

    if (verbose > 3)
        MME_LOG(5, "monitor_loop", 498, 4, "mmdev plugin \"%s\" starting monitor thread.", mme_mmdev_io_fs_changer.name);
    if (mmpl_connect(db, mmedb) == -1) {
        MME_LOG(2, "monitor_loop", 509, 0, "mmdev plugin \"%s\" monitor thread exitting.", mme_mmdev_io_fs_changer.name);
        return NULL;
    }
    changer_chid = ChannelCreate(0);
    if (changer_chid == -1) {
        MME_LOG(2, "monitor_loop", 517, 0, "mmdev plugin \"%s\" monitor thread unable to create channel: %s (%d).", mme_mmdev_io_fs_changer.name, strerror(errno), errno);
        return NULL;
    }
    changer_coid = ConnectAttach(0, 0, changer_chid, _NTO_SIDE_CHANNEL, 0);
    if (changer_coid == -1) {
        MME_LOG(2, "monitor_loop", 525, 0, "mmdev plugin \"%s\" monitor thread unable to attach connection: %s (%d).", mme_mmdev_io_fs_changer.name, strerror(errno), errno);
        ChannelDestroy(changer_chid);
        return NULL;
    }
    changer_running = 1;
    do {
        if (MsgReceivePulse(changer_chid, &pulse, sizeof(pulse), NULL) == -1) {
            MME_LOG(2, "monitor_loop", 541, 0, "mmdev plugin \"%s\" monitor thread had error receiving pulse: %s (%d).", mme_mmdev_io_fs_changer.name, strerror(errno), errno);
            goto done;
        }
        if (verbose > 4)
            MME_LOG(5, "monitor_loop", 548, 5, "mmdev plugin \"%s\" monitor thread got pulse with code %d and index %d.", mme_mmdev_io_fs_changer.name, pulse.code, pulse.value.sival_int);
        switch (pulse.code) {
        case 1:
            if (verbose > 2)
                MME_LOG(5, "monitor_loop", 558, 3, "mmdev plugin \"%s\" monitor thread received termination request.", mme_mmdev_io_fs_changer.name);
            goto done;
        default:
            MME_LOG(2, "monitor_loop", 563, 0, "mmdev plugin \"%s\" monitor thread received invalid pulse code of %d.", mme_mmdev_io_fs_changer.name, pulse.code);
            break;
        case 0:
            if ((unsigned)pulse.value.sival_int > 6) {
                MME_LOG(2, "monitor_loop", 570, 0, "mmdev plugin \"%s\" monitor thread received invalid pulse value of %d.", mme_mmdev_io_fs_changer.name, pulse.value.sival_int);
                break;
            }
            changer_arm(pulse.value.sival_int);
            event_handle(db, &changer_slots[pulse.value.sival_int]);
            break;
        }
    } while (changer_running);
done:
    changer_running = 0;
    ConnectDetach(changer_coid);
    ChannelDestroy(changer_chid);
    mmpl_disconnect(db);
    if (verbose > 3)
        MME_LOG(5, "monitor_loop", 594, 4, "mmdev plugin \"%s\" exitting monitor thread.", mme_mmdev_io_fs_changer.name);
    changer_monitor_tid = -1;
    return NULL;
}

extern int sync_prio;

int start_monitor_thread(void) __asm__("FUN_08178ce0");
int slot_find(const char *path, struct changer_slot **out) __asm__("FUN_08178f20");
int mediastore_monitor_start(int fd, const char *path, uint64_t msid, unsigned slot, int *state) __asm__("FUN_08178fc0");

int start_monitor_thread(void)
{
    pthread_attr_t attr;
    struct sched_param param;
    int policy;
    int rc;

    if (verbose > 2)
        MME_LOG(5, "start_monitor_thread", 614, 3, "mmdev plugin \"%s\" monitor thread starting.", mme_mmdev_io_fs_changer.name);
    pthread_attr_init(&attr);
    if (changer_prio != 0) {
        rc = pthread_getschedparam(pthread_self(), &policy, &param);
        if (rc != 0) {
            if (verbose > 0)
                MME_LOG(3, "start_monitor_thread", 636, 1, "Error getting scheduling; cannot adjust monitor priority: %s (%d).", strerror(rc), rc);
        } else {
            param.sched_priority += changer_prio;
            rc = pthread_attr_setschedparam(&attr, &param);
            if (rc != 0) {
                if (verbose > 0)
                    MME_LOG(3, "start_monitor_thread", 643, 1, "Error setting monitor priority to %d: %s (%d).", sync_prio, strerror(rc), rc);
            } else {
                rc = pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
                if (rc != 0) {
                    if (verbose > 0)
                        MME_LOG(3, "start_monitor_thread", 650, 1, "Error setting monitor thread attributes to explicit: %s (%d).", strerror(rc), rc);
                } else if (verbose > 3) {
                    MME_LOG(5, "start_monitor_thread", 655, 4, "mmdev plugin \"%s\" monitor thread priority set to %d.", mme_mmdev_io_fs_changer.name, param.sched_priority);
                }
            }
        }
    }
    rc = pthread_create(&changer_monitor_tid, &attr, monitor_loop, NULL);
    if (rc != 0) {
        MME_LOG(2, "start_monitor_thread", 665, 0, "mmdev plugin \"%s\" unable to spawn monitor thread: %s (%d).", mme_mmdev_io_fs_changer.name, strerror(rc), rc);
        errno = rc;
        return -1;
    }
    return 0;
}

int slot_find(const char *path, struct changer_slot **out)
{
    struct changer_slot *s;
    unsigned i;

    s = NULL;
    for (i = 0; i < changer_nslots; i++) {
        s = &changer_slots[i];
        if (strcmp(path, s->mountpath) == 0)
            break;
    }
    if (i >= changer_nslots)
        return -1;
    *out = s;
    return 0;
}

int mediastore_monitor_start(int fd, const char *path, uint64_t msid, unsigned slot, int *state)
{
    unsigned i;
    int rc;

    rc = pthread_mutex_lock(&changer_mutex);
    if (rc != 0) {
        MME_LOG(1, "mediastore_monitor_start", 730, 0, "Error taking file descriptor list mutex: %s (%d).", strerror(rc), rc);
        errno = rc;
        return -1;
    }
    for (i = 0; i < changer_nslots; i++) {
        if (changer_slots[i].fd == -1) {
            rc = slot_state_get(fd, slot, &changer_slots[i].state);
            if (rc == -1) {
                MME_LOG(2, "mediastore_monitor_start", 746, 0, "Cannot monitor media store at \"%s\".", path);
                break;
            }
            changer_slots[i].slot = slot;
            changer_slots[i].fd = fd;
            changer_slots[i].msid = msid;
            strncpy(changer_slots[i].mountpath, path, 255);
            changer_slots[i].mountpath[255] = '\0';
            if (state != NULL)
                *state = changer_slots[i].state;
            changer_count++;
            break;
        }
    }
    pthread_mutex_unlock(&changer_mutex);
    if (i >= changer_nslots) {
        MME_LOG(2, "mediastore_monitor_start", 771, 0, "Unable to monitor media store at \"%s\"; no available spots.", path);
        errno = EBUSY;
        return -1;
    }
    if (rc == 0 && verbose > 3)
        MME_LOG(5, "mediastore_monitor_start", 778, 4, "Monitoring media store at \"%s\".", path);
    rc = changer_arm(i);
    if (rc == -1) {
        MME_LOG(2, "mediastore_monitor_start", 785, 0, "Unable to monitor media store at \"%s\"; failed to arm: %s (%d).", path, strerror(errno), errno);
        return -1;
    }
    return rc;
}

extern char cd_changer_external;

int changer_init(void) __asm__("FUN_08179200");
int changer_terminate(void) __asm__("FUN_081792c0");
int find_open_fd(const char *path) __asm__("FUN_08179540");

int changer_init(void)
{
    unsigned i;

    for (i = 0; i < changer_nslots; i++)
        changer_slots[i].fd = -1;
    if (cd_changer_external) {
        if (verbose > 2)
            MME_LOG(5, "init", 815, 3, "mmdev plugin \"%s\" initializing.", mme_mmdev_io_fs_changer.name);
        if (start_monitor_thread() == -1)
            goto fail;
    }
    return 0;
fail:
    MME_LOG(2, "init", 820, 0, "mmdev plugin \"%s\" error starting monitor thread.", mme_mmdev_io_fs_changer.name);
    return -1;
}

int changer_terminate(void)
{
    unsigned i;
    int rc;

    if (!cd_changer_external)
        return 0;
    if (verbose > 2)
        MME_LOG(5, "terminate", 848, 3, "mmdev plugin \"%s\" terminating.", mme_mmdev_io_fs_changer.name);
    changer_running = 0;
    rc = pthread_mutex_lock(&changer_mutex);
    if (rc != 0) {
        MME_LOG(1, "terminate", 861, 0, "Error taking file descriptor list mutex: %s (%d).", strerror(rc), rc);
        return -1;
    }
    for (i = 0; i < changer_nslots; i++) {
        if (changer_slots[i].fd != -1) {
            if (close(changer_slots[i].fd) == -1)
                MME_LOG(2, "terminate", 872, 0, "Error closing device file for media store at \"%s\": %s (%d).", changer_slots[i].mountpath, strerror(errno), errno);
            changer_slots[i].fd = -1;
            changer_count--;
        }
    }
    pthread_mutex_unlock(&changer_mutex);
    if (changer_monitor_tid != -1) {
        if (MsgSendPulse(changer_coid, sched_get_priority_max(SCHED_FIFO), 1, 0) == -1) {
            MME_LOG(2, "terminate", 893, 0, "Unable to terminate monitor thread: %s (%d).", strerror(errno), errno);
        } else if (changer_monitor_tid != -1) {
            rc = pthread_join(changer_monitor_tid, NULL);
            if (rc != 0) {
                MME_LOG(2, "terminate", 902, 0, "Unable to terminate monitor thread: %s (%d).", strerror(rc), rc);
                errno = rc;
                return -1;
            }
        }
    } else if (verbose > 2) {
        MME_LOG(5, "terminate", 908, 3, "No monitor thread to terminate.");
    }
    return 0;
}

int find_open_fd(const char *path)
{
    unsigned i;
    int fd;

    fd = pthread_mutex_lock(&changer_mutex);
    if (fd != 0) {
        MME_LOG(1, "find_open_fd", 933, 0, "Error taking file descriptor list mutex: %s (%d).", strerror(fd), fd);
        errno = fd;
        return -1;
    }
    fd = -1;
    for (i = 0; i < changer_nslots; i++) {
        if (changer_slots[i].fd != -1 && strcmp(changer_slots[i].mountpath, path) == 0) {
            fd = changer_slots[i].fd;
            break;
        }
    }
    pthread_mutex_unlock(&changer_mutex);
    if (fd == -1)
        errno = ENOENT;
    return fd;
}

struct ms_info {
    char *serial;
    int rating;
    int state;
    int type;
    char *name;
    char *volname;
};

int ms_info_get(const char *path, struct xml_node *doc, struct ms_info *info) __asm__("FUN_08179660");

int ms_info_get(const char *path, struct xml_node *doc, struct ms_info *info)
{
    char name[8];
    char *serial;
    int slot;
    int type;
    const char *v;
    const char *t;
    unsigned i;
    int fd;
    int err;
    char borrowed;

    type = 0;
    serial = xmlgetdocfield(doc, changer_field_serial);
    if (serial == NULL || *serial == '\0') {
        if (verbose > 3)
            MME_LOG(5, "ms_info_get", 985, 4, "Info file for media store at \"%s\" has no \"%s\" element.", path, changer_field_serial);
        return -1;
    }
    v = xmlgetdocfield(doc, changer_field_slot);
    if (v == NULL || *v == '\0') {
        if (verbose > 3)
            MME_LOG(5, "ms_info_get", 993, 4, "Info file for media store at \"%s\" has no \"%s\" element.", path, changer_field_slot);
        return -1;
    }
    slot = atoi(v);
    snprintf(name, sizeof(name), "slot%u", slot);
    t = xmlgetdocfield(doc, changer_field_type);
    if (t == NULL || *t == '\0') {
        if (verbose > 3)
            MME_LOG(5, "ms_info_get", 1003, 4, "Info file for media store at \"%s\" has no \"%s\" element.", path, changer_field_type);
        return -1;
    }
    for (i = 0; changer_media_types[i].name != NULL; i++) {
        if (strcmp(t, changer_media_types[i].name) == 0) {
            type = changer_media_types[i].type;
            break;
        }
    }
    if (type == 0) {
        if (verbose > 1)
            MME_LOG(3, "ms_info_get", 1016, 2, "Info file for media store at \"%s\" has \"%s\" element with unknown value of \"%s\".", path, changer_field_type, t);
        return -2;
    }
    borrowed = 0;
    fd = find_open_fd(path);
    if (fd == -1) {
        fd = device_fd_open(path);
        if (fd == -1)
            return -1;
    } else {
        if (verbose > 3)
            MME_LOG(5, "ms_info_get", 1042, 4, "Using borrowed fd for path \"%s\".", path);
        borrowed = 1;
    }
    if (slot_state_get(fd, slot, &info->state) == -1) {
        err = errno;
        if (verbose > 0)
            MME_LOG(3, "ms_info_get", 1049, 1, "Unable to get media store state.");
        if (!borrowed)
            close(fd);
        errno = err;
        return -2;
    }
    if (!borrowed)
        close(fd);
    info->type = type;
    info->rating = 50;
    info->serial = strdup(serial);
    info->name = strdup(name);
    v = xmlgetdocfield(doc, changer_field_name);
    if (v == NULL || *v == '\0') {
        if (verbose > 3)
            MME_LOG(5, "ms_info_get", 1074, 4, "Info file for media store at \"%s\" has no \"%s\" element.", path, changer_field_name);
        info->volname = NULL;
    } else {
        if (verbose > 3)
            MME_LOG(5, "ms_info_get", 1077, 4, "Media store at \"%s\" has name \"%s\".", path, v);
        info->volname = strdup(v);
    }
    return 0;
}

struct probe_req {
    const char *path;
    const char *location;
    int type;
};

int changer_probe(struct probe_req *req, struct ms_info *res) __asm__("FUN_08179a00");

int changer_probe(struct probe_req *req, struct ms_info *res)
{
    char *name;
    struct xml_node *doc;
    const char *v;
    int rc;
    unsigned i;

    if (!cd_changer_external || req->type != 7) {
        res->rating = 0;
        return 0;
    }
    if (verbose > 2)
        MME_LOG(5, "probe", 1123, 3, "mmdev plugin \"%s\" probing path \"%s\" location \"%s\".", mme_mmdev_io_fs_changer.name, req->path, req->location ? req->location : "<none>");
    name = alloca(strlen(req->path) + strlen(changer_infoxml) + 2);
    if (name == NULL) {
        MME_LOG(1, "probe", 1127, 0, "Unable to allocate space for filename.");
        return -1;
    }
    strcpy(name, req->path);
    strcat(name, "/");
    strcat(name, changer_infoxml);
    rc = eaccess(name, R_OK);
    if (rc == -1) {
        if (verbose > 3)
            MME_LOG(5, "probe", 1139, 4, "File \"%s\" not found.", name);
        res->rating = 0;
        return 0;
    }
    doc = load_xmlfile(name);
    if (doc == NULL) {
        if (verbose > 3)
            MME_LOG(5, "probe", 1150, 4, "Media store at \"%s\" is not on a device of type \"%s\".", req->path, mme_mmdev_io_fs_changer.name);
        res->rating = 0;
        return 0;
    }
    v = xmlgetdocfield(doc, changer_field_driver);
    if (v == NULL || *v == '\0') {
        if (verbose > 3)
            MME_LOG(5, "probe", 1161, 4, "File \"%s\" has no \"%s\" element.", name, changer_field_driver);
        res->rating = 0;
        xmldestroy(doc);
        return 0;
    }
    rc = -1;
    for (i = 0; changer_drivers[i] != NULL; i++) {
        if (strcmp(v, changer_drivers[i]) == 0) {
            rc = ms_info_get(req->path, doc, res);
            break;
        }
    }
    xmldestroy(doc);
    if (rc == -1) {
        res->rating = 0;
        rc = 0;
    } else if (rc == -2) {
        rc = -1;
    }
    return rc;
}

int changer_state_get(void *db, const char *path, uint64_t msid, int *state, char *buf, unsigned size) __asm__("FUN_08179ce0");

int changer_state_get(void *db, const char *path, uint64_t msid, int *state, char *buf, unsigned size)
{
    unsigned i;
    int fd;
    int rc;

    if (!cd_changer_external) {
        MME_LOG(2, "state_get", 1206, 0, "mmdev plugin \"%s\" not running.", mme_mmdev_io_fs_changer.name);
        return -1;
    }
    rc = pthread_mutex_lock(&changer_mutex);
    if (rc != 0) {
        MME_LOG(1, "state_get", 1213, 0, "Error taking file descriptor list mutex: %s (%d).", strerror(rc), rc);
        return -1;
    }
    for (i = 0; i < changer_nslots; i++) {
        if (changer_slots[i].msid == msid) {
            fd = short_device_fd_open(path);
            rc = slot_state_get(fd, changer_slots[i].slot, state);
            if (buf != NULL)
                snprintf(buf, size, "slot%u", changer_slots[i].slot);
            close(fd);
            break;
        }
    }
    pthread_mutex_unlock(&changer_mutex);
    if (rc == 0 && verbose > 3)
        MME_LOG(5, "state_get", 1243, 4, "Media store with ID %llu at \"%s\" has state %s.", msid, path, mme_ms_state_str(*state));
    return rc;
}

int changer_inserted(void *db, const char *path, const char *location, uint64_t msid, int *state) __asm__("FUN_08179ec0");

int changer_inserted(void *db, const char *path, const char *location, uint64_t msid, int *state)
{
    int fd;
    char *name;
    struct xml_node *doc;
    const char *v;
    unsigned slot;

    if (!cd_changer_external) {
        MME_LOG(2, "inserted", 1261, 0, "mmdev plugin \"%s\" not running.", mme_mmdev_io_fs_changer.name);
        errno = ENOSYS;
        return -1;
    }
    if (verbose > 3)
        MME_LOG(5, "inserted", 1269, 4, "mmdev plugin \"%s\" inserting mediastore path \"%s\" location \"%s\", ID %llu.", mme_mmdev_io_fs_changer.name, path, location ? location : "<none>", msid);
    fd = device_fd_open(path);
    if (fd == -1)
        return -1;
    name = alloca(strlen(path) + strlen(changer_infoxml) + 2);
    if (name == NULL) {
        MME_LOG(1, "inserted", 1285, 0, "Unable to allocate space for filename.");
        close(fd);
        errno = ENOMEM;
        return -1;
    }
    strcpy(name, path);
    strcat(name, "/");
    strcat(name, changer_infoxml);
    doc = load_xmlfile(name);
    if (doc == NULL) {
        MME_LOG(2, "inserted", 1297, 0, "Media store at \"%s\" is not on a device of type \"%s\".", path, mme_mmdev_io_fs_changer.name);
        close(fd);
        errno = EINVAL;
        return -1;
    }
    v = xmlgetdocfield(doc, changer_field_slot);
    xmldestroy(doc);
    if (v == NULL || *v == '\0') {
        MME_LOG(2, "inserted", 1310, 0, "Info file for media store at \"%s\" has no \"%s\" element.", path, changer_field_slot);
        close(fd);
        errno = EINVAL;
        return -1;
    }
    slot = atoi(v);
    if (mediastore_monitor_start(fd, path, msid, slot, state) == -1) {
        close(fd);
        return -1;
    }
    if (verbose > 2)
        MME_LOG(5, "inserted", 1332, 3, "mmdev plugin \"%s\" monitoring media store with ID %llu at path \"%s\" in slot %u.", mme_mmdev_io_fs_changer.name, msid, path, slot);
    return 0;
}

int changer_ejected(void *db, const char *path, uint64_t msid) __asm__("FUN_0817a1c0");

int changer_ejected(void *db, const char *path, uint64_t msid)
{
    unsigned i;
    int rc;

    rc = pthread_mutex_lock(&changer_mutex);
    if (rc != 0) {
        MME_LOG(1, "ejected", 1359, 0, "Error taking file descriptor list mutex: %s (%d).", strerror(rc), rc);
        errno = rc;
        return -1;
    }
    for (i = 0; i < changer_nslots; i++) {
        if (changer_slots[i].msid == msid) {
            if (changer_disarm(i) == -1 && verbose >= 0)
                MME_LOG(3, "ejected", 1374, 0, "Error dis-arming events from media store \"%s\": %s (%d).", changer_slots[i].mountpath, strerror(errno), errno);
            if (close(changer_slots[i].fd) == -1) {
                MME_LOG(2, "ejected", 1384, 0, "Error closing device file for media store at \"%s\": %s (%d).", changer_slots[i].mountpath, strerror(errno), errno);
            } else {
                changer_slots[i].fd = -1;
                changer_count--;
            }
            break;
        }
    }
    pthread_mutex_unlock(&changer_mutex);
    if (i >= changer_nslots) {
        if (verbose >= 0)
            MME_LOG(3, "ejected", 1399, 0, "Media store at \"%s\" not being monitored.", changer_slots[i].mountpath);
        errno = ENOENT;
        return -1;
    }
    if (verbose > 3)
        MME_LOG(5, "ejected", 1405, 4, "Stopped monitoring media store at \"%s\".", changer_slots[i].mountpath);
    return 0;
}

struct changer_cmd {
    int op;
    unsigned slot;
    int arg;
};

int changer_make_active(void *db, const char *path, uint64_t msid) __asm__("FUN_0817a400");

int changer_make_active(void *db, const char *path, uint64_t msid)
{
    struct changer_cmd cmd;
    unsigned char st[0x404];
    struct changer_slot *s;
    unsigned tries;
    unsigned max;
    int rc;

    tries = 0;
    if (!cd_changer_external) {
        MME_LOG(2, "make_active", 1436, 0, "mmdev plugin \"%s\" not running.", mme_mmdev_io_fs_changer.name);
        return -1;
    }
    if (verbose > 2)
        MME_LOG(5, "make_active", 1442, 3, "mmdev plugin \"%s\": request to make device at \"%s\", ID %llu active.", mme_mmdev_io_fs_changer.name, path, msid);
    rc = pthread_mutex_lock(&changer_mutex);
    if (rc != 0) {
        MME_LOG(1, "make_active", 1447, 0, "Error taking file descriptor list mutex: %s (%d).", strerror(rc), rc);
        return -1;
    }
    if (slot_find(path, &s) == -1) {
        if (verbose > 0)
            MME_LOG(3, "make_active", 1456, 1, "Not monitoring media store at \"%s\".", path);
        pthread_mutex_unlock(&changer_mutex);
        return -1;
    }
    if (s->state == 3) {
        if (verbose > 1)
            MME_LOG(3, "make_active", 1465, 2, "Media store at \"%s\" already active.", path);
        pthread_mutex_unlock(&changer_mutex);
        return 0;
    }
    memset(&cmd, 0, sizeof(cmd));
    cmd.op = 3;
    cmd.slot = s->slot;
    rc = devctl(s->fd, 0x800c0c3f, &cmd, sizeof(cmd), NULL);
    if (rc != 0) {
        MME_LOG(2, "make_active", 1481, 0, "Unable to make media store at \"%s\" active: %s (%d).", path, strerror(rc), rc);
        pthread_mutex_unlock(&changer_mutex);
        errno = rc;
        return -1;
    }
    memset(st, 0, sizeof(st));
    max = 150;
    rc = -1;
    while (tries++ < max) {
        rc = devctl(s->fd, 0xc4040c40, st, sizeof(st), NULL);
        if (rc != 0) {
            if (verbose >= 0)
                MME_LOG(3, "make_active", 1499, 0, "Failed to get device status: %s (%d). Cannot verify device at \"%s\" is active.", strerror(rc), rc, path);
            pthread_mutex_unlock(&changer_mutex);
            errno = rc;
            return -1;
        }
        rc = -1;
        if ((((st[1] & 7) << 5) | (st[0] & 31)) == s->slot) {
            if (verbose > 1)
                MME_LOG(5, "make_active", 1508, 2, "Media store at \"%s\" is active.", path);
            rc = 0;
            break;
        }
        delay(200);
    }
    if (rc == -1)
        MME_LOG(2, "make_active", 1526, 0, "Unable to make media store at \"%s\" active: check loop timed-out.", path);
    pthread_mutex_unlock(&changer_mutex);
    return rc;
}

const struct mmdev_io mme_mmdev_io_fs_changer = {
    "io-fs-changer",
    0x100,
    changer_init,
    changer_terminate,
    changer_probe,
    changer_inserted,
    changer_state_get,
    changer_ejected,
    changer_make_active,
    NULL,
};
