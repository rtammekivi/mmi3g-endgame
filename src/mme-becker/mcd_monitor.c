#include <pthread.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/neutrino.h>
#include <sys/iomsg.h>
#include "mmeint.h"

#define MCD_MAX_INSTANCES 8

int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
uint64_t ms_inserted(void *db, uint64_t slotid, const char *path, const char *location, const char *name, char startup, char autosync);
int ms_ejected(void *db, uint64_t slotid, const char *path, uint64_t msid);
int mmpl_connect(void *db, const char *name);
int mmpl_disconnect(void *db);
extern const char *mmedb;
extern char auto_sync;
extern int sync_prio;
extern int pathmonitor_prio;
void *xml_get_child(void *node);
void *xml_get_next_sibling(void *node);
const char *ixmlNode_getNodeName(void *node);
int conf_get_str_from_element_attr(void *el, const char *path, const char *attr, char *buf, int size, const char *def);

struct mcd_instance {
    char paths[3][256];
    char *host;
    unsigned index;
    char autosync;
    int coid;
    int tid;
    pthread_mutex_t *mutex;
};


const char *mcd_root = "/dev/mcd/";
const char *mcd_inserted = "INSERTED";
const char *mcd_available = "AVAILABLE";
const char *mcd_ejected = "EJECTED";
char mcd_running = 0;
pthread_mutex_t mcd_instances_mutex = PTHREAD_MUTEX_INITIALIZER;
extern void *mcd_instances[MCD_MAX_INSTANCES] __asm__("d_08233268");

static int mcd_instances_init(void)
{
    unsigned i;

    for (i = 0; i < MCD_MAX_INSTANCES; i++)
        mcd_instances[i] = NULL;
    return 0;
}

static int mcd_instance_add(void *inst)
{
    unsigned i = 0;

    if (pthread_mutex_lock(&mcd_instances_mutex) != 0) {
        MME_LOG(1, "mcd_instance_add", 124, 0, "Could not lock MCD instances mutex");
    } else {
        for (; i < MCD_MAX_INSTANCES; i++) {
            if (mcd_instances[i] == NULL) {
                mcd_instances[i] = inst;
                break;
            }
        }
        pthread_mutex_unlock(&mcd_instances_mutex);
        if (i < MCD_MAX_INSTANCES)
            return 0;
        MME_LOG(2, "mcd_instance_add", 137, 0, "Unable to add MCD instance; have reached limit of %d instances.", MCD_MAX_INSTANCES);
    }
    return -1;
}

static int mcd_instance_remove(void *inst)
{
    unsigned i = 0;

    if (pthread_mutex_lock(&mcd_instances_mutex) != 0) {
        MME_LOG(1, "mcd_instance_remove", 154, 0, "Could not lock MCD instances mutex");
        return -1;
    }
    for (; i < MCD_MAX_INSTANCES; i++) {
        if (mcd_instances[i] == inst) {
            mcd_instances[i] = NULL;
            break;
        }
    }
    pthread_mutex_unlock(&mcd_instances_mutex);
    return i < MCD_MAX_INSTANCES ? 0 : -1;
}

static int slot_info_get(void *db, const char *path, uint64_t *slotid, uint64_t *msid, char *name, int namesize)
{
    struct sql_arg arg;
    void *res;

    arg.idx = 1;
    arg.type = 3;
    arg.len = strlen(path);
    arg.data = (void *)path;
    if (sql_exec(db, 334, "SELECT slotid,msid,name  FROM slots WHERE path=?1 LIMIT 1;", &arg, 1, &res) == -1) {
        MME_LOG(2, "slot_info_get", 189, 0, "Error getting info from slot table where path = %s", path);
        return -1;
    }
    if (qdb_rows(res) != 1) {
        MME_LOG(2, "slot_info_get", 194, 0, "Got %d rows from slot table for path \"%s\"; expected 1.", qdb_rows(res), path);
        qdb_freeresult(res);
        return -1;
    }
    *slotid = *(uint64_t *)qdb_cell(res, 0, 0);
    *msid = *(uint64_t *)qdb_cell(res, 0, 1);
    name[0] = '\0';
    if (qdb_cell(res, 0, 2) != NULL) {
        strncpy(name, qdb_cell(res, 0, 2), namesize);
        name[namesize - 1] = '\0';
    }
    qdb_freeresult(res);
    return 0;
}

static int mcd_arm(int coid, int fd)
{
    struct sigevent ev;

    SIGEV_PULSE_INIT(&ev, coid, -1, 0, fd);
    return ionotify(fd, _NOTIFY_ACTION_POLLARM, _NOTIFY_COND_INPUT, &ev);
}

static int handle_insert(void *db, int fd, const char *file, char *buf, int bufsize, char active, char autosync)
{
    char name[256];
    uint64_t slotid;
    uint64_t msid;
    int n;

    while ((n = read(fd, buf, bufsize)) != 0) {
        if (n == -1) {
            if (errno != EAGAIN) {
                MME_LOG(2, "handle_insert", 258, 0, "Error reading \"%s\": %s (%d).", file, strerror(errno), errno);
                return -1;
            }
            MME_VLOG(2, 5, "handle_insert", 264, 3, "No more data on \"%s\".", file);
            return 0;
        }
        buf[n] = '\0';
        MME_VLOG(2, 5, "handle_insert", 274, 3, "Device \"%s\" inserted a%se.", buf, active ? "ctiv" : "vailabl");
        if (slot_info_get(db, buf, &slotid, &msid, name, sizeof name) == -1)
            return -1;
        msid = ms_inserted(db, slotid, buf, NULL, name, active, autosync);
        if (msid == 0)
            return -1;
    }
    return 0;
}

static int handle_eject(void *db, int fd, const char *file, char *buf, int bufsize)
{
    char name[256];
    uint64_t slotid;
    uint64_t msid;
    int n;

    while ((n = read(fd, buf, bufsize)) != 0) {
        if (n == -1) {
            if (errno != EAGAIN) {
                MME_LOG(2, "handle_eject", 329, 0, "Error reading \"%s\": %s (%d).", file, strerror(errno), errno);
                return -1;
            }
            MME_VLOG(2, 5, "handle_eject", 335, 3, "No more data on \"%s\".", file);
            return 0;
        }
        buf[n] = '\0';
        MME_VLOG(2, 5, "handle_eject", 344, 3, "Device \"%s\" ejected.", buf);
        if (slot_info_get(db, buf, &slotid, &msid, name, sizeof name) == -1)
            return -1;
        if (msid == 0) {
            MME_LOG(2, "handle_eject", 358, 0, "Got device ejection on path \"%s\", but have no media store ID.", buf);
            return -1;
        }
        if (ms_ejected(db, slotid, buf, msid) == -1) {
            MME_LOG(2, "handle_eject", 366, 0, "Deactivate failure path on '%s'.", buf);
            return -1;
        }
    }
    return 0;
}

static void *mcd_monitor(void *arg)
{
    struct mcd_instance *inst = arg;
    int oflag = O_RDONLY | O_NONBLOCK;
    char db[0x588];
    struct _pulse pulse;
    char buf[4000];
    int chid;
    int fd0;
    const char *path0;
    int fd1;
    const char *path1;
    int fd2;
    const char *path2;
    int rc;

    path0 = inst->paths[0];
    path1 = inst->paths[1];
    path2 = inst->paths[2];
    MME_VLOG(2, 5, "mcd_monitor", 411, 3, "Instance %u using MCD paths \"%s\", \"%s\" and \"%s\" on host \"%s\".", inst->index, path0, path1, path2, inst->host ? inst->host : "<local>");
    if (inst->host != NULL) {
        if (snprintf(buf, sizeof buf, "%s/%s", inst->host, path0) > sizeof buf) {
            MME_LOG(2, "mcd_monitor", 418, 0, "Cannot use MCD: Path name of \"%s\" to host \"%s\" is too long.", path0, inst->host);
            return (void *)-1;
        }
        fd0 = open64(buf, oflag);
    } else {
        fd0 = open64(path0, oflag);
    }
    if (fd0 == -1) {
        MME_LOG(2, "mcd_monitor", 429, 0, "Unable to open MCD inserted active file \"%s\" on \"%s\": %s (%d).", path0, inst->host ? inst->host : "<local>", strerror(errno), errno);
        return (void *)-1;
    }
    if (inst->host != NULL) {
        if (snprintf(buf, sizeof buf, "%s/%s", inst->host, path1) > sizeof buf) {
            MME_LOG(2, "mcd_monitor", 438, 0, "Cannot use MCD: Path name of \"%s\" to host \"%s\" is too long.", path1, inst->host);
            return (void *)-1;
        }
        fd1 = open64(buf, oflag);
    } else {
        fd1 = open64(path1, oflag);
    }
    if (fd1 == -1) {
        MME_LOG(2, "mcd_monitor", 449, 0, "Unable to open MCD inserted available file \"%s\" on \"%s\": %s (%d).", path1, inst->host ? inst->host : "<local>", strerror(errno), errno);
        close(fd0);
        return (void *)-1;
    }
    if (inst->host != NULL) {
        if (snprintf(buf, sizeof buf, "%s/%s", inst->host, path2) > sizeof buf) {
            MME_LOG(2, "mcd_monitor", 459, 0, "Cannot use MCD: Path name of \"%s\" to host \"%s\" is too long.", path2, inst->host);
            return (void *)-1;
        }
        fd2 = open64(buf, oflag);
    } else {
        fd2 = open64(path2, oflag);
    }
    if (fd2 == -1) {
        MME_LOG(2, "mcd_monitor", 469, 0, "Unable to open MCD ejection file \"%s\" on \"%s\": %s (%d).", path2, inst->host ? inst->host : "<local>", strerror(errno), errno);
        close(fd1);
        close(fd0);
        return (void *)-1;
    }
    if (mmpl_connect(db, mmedb) == -1) {
        MME_LOG(1, "mcd_monitor", 477, 0, "Could not connect to MME database.");
        close(fd2);
        close(fd1);
        close(fd0);
        return (void *)-1;
    }
    chid = ChannelCreate(0);
    if (chid == -1) {
        MME_LOG(2, "mcd_monitor", 486, 0, "Unable to create channel: %s (%d).", strerror(errno), errno);
        mmpl_disconnect(db);
        close(fd2);
        close(fd1);
        close(fd0);
        return (void *)-1;
    }
    inst->coid = ConnectAttach(0, 0, chid, _NTO_SIDE_CHANNEL, 0);
    if (inst->coid == -1) {
        MME_LOG(2, "mcd_monitor", 497, 0, "Unable to attach connection: %s (%d).", strerror(errno), errno);
        ChannelDestroy(chid);
        mmpl_disconnect(db);
        close(fd2);
        close(fd1);
        close(fd0);
        return (void *)-1;
    }
    if ((rc = pthread_mutex_lock(inst->mutex)) != 0) {
        MME_LOG(1, "mcd_monitor", 512, 0, "Unable to take path monitor thread mutex: %s (%d).", strerror(rc), rc);
        return NULL;
    }
    if ((rc = pthread_mutex_unlock(inst->mutex)) != 0) {
        MME_LOG(1, "mcd_monitor", 518, 0, "Unable to release path monitor thread mutex: %s (%d).", strerror(rc), rc);
        return NULL;
    }
    while ((rc = mcd_arm(inst->coid, fd0)) > 0)
        handle_insert(db, fd0, path0, buf, sizeof buf, 1, inst->autosync);
    if (rc == -1) {
        MME_LOG(2, "mcd_monitor", 532, 0, "Unable to arm \"%s\" for pulses: %s (%d).", path0, strerror(errno), errno);
        ConnectDetach(inst->coid);
        ChannelDestroy(chid);
        mmpl_disconnect(db);
        close(fd2);
        close(fd1);
        close(fd0);
        return (void *)-1;
    }
    while ((rc = mcd_arm(inst->coid, fd1)) > 0)
        handle_insert(db, fd1, path1, buf, sizeof buf, 0, inst->autosync);
    if (rc == -1) {
        MME_LOG(2, "mcd_monitor", 547, 0, "Unable to arm \"%s\" for pulses: %s (%d).", path1, strerror(errno), errno);
        ConnectDetach(inst->coid);
        ChannelDestroy(chid);
        mmpl_disconnect(db);
        close(fd2);
        close(fd1);
        close(fd0);
        return (void *)-1;
    }
    while ((rc = mcd_arm(inst->coid, fd2)) > 0)
        handle_eject(db, fd2, path2, buf, sizeof buf);
    if (rc == -1) {
        MME_LOG(2, "mcd_monitor", 562, 0, "Unable to arm \"%s\" for pulses: %s (%d).", path2, strerror(errno), errno);
        ConnectDetach(inst->coid);
        ChannelDestroy(chid);
        mmpl_disconnect(db);
        close(fd2);
        close(fd1);
        close(fd0);
        return (void *)-1;
    }
    rc = mcd_instance_add(inst);
    if (rc == -1) {
        ConnectDetach(inst->coid);
        ChannelDestroy(chid);
        mmpl_disconnect(db);
        close(fd2);
        close(fd1);
        close(fd0);
        return (void *)-1;
    }
    while (mcd_running) {
        rc = MsgReceivePulse(chid, &pulse, sizeof pulse, NULL);
        if (rc == -1) {
            MME_LOG(2, "mcd_monitor", 594, 0, "Error receiving pulse: %s (%d).", strerror(errno), errno);
            break;
        }
        MME_VLOG(4, 5, "mcd_monitor", 599, 5, "Got pulse with code %d and index %d.", pulse.code, pulse.value.sival_int);
        if (pulse.code == 1) {
            MME_VLOG(2, 5, "mcd_monitor", 605, 3, "Instance %u received termination request.", inst->index);
            break;
        }
        if (pulse.code != 0) {
            MME_LOG(2, "mcd_monitor", 613, 0, "Instance %u received unsupported pulse code of %d.", inst->index, pulse.code);
            continue;
        }
        if (pulse.value.sival_int == fd2) {
            handle_eject(db, fd2, path2, buf, sizeof buf);
            while ((rc = mcd_arm(inst->coid, fd2)) > 0)
                handle_eject(db, fd2, path2, buf, sizeof buf);
            if (rc == -1) {
                MME_LOG(2, "mcd_monitor", 630, 0, "Unable to arm \"%s\" for pulses: %s (%d).", path2, strerror(errno), errno);
                break;
            }
        } else if (pulse.value.sival_int == fd0) {
            handle_insert(db, fd0, path0, buf, sizeof buf, 1, inst->autosync);
            while ((rc = mcd_arm(inst->coid, fd0)) > 0)
                handle_insert(db, fd0, path0, buf, sizeof buf, 1, inst->autosync);
            if (rc == -1) {
                MME_LOG(2, "mcd_monitor", 649, 0, "Unable to arm \"%s\" for pulses: %s (%d).", path0, strerror(errno), errno);
                break;
            }
        } else if (pulse.value.sival_int == fd1) {
            handle_insert(db, fd1, path1, buf, sizeof buf, 0, inst->autosync);
            while ((rc = mcd_arm(inst->coid, fd1)) > 0)
                handle_insert(db, fd1, path1, buf, sizeof buf, 0, inst->autosync);
            if (rc == -1) {
                MME_LOG(2, "mcd_monitor", 668, 0, "Unable to arm \"%s\" for pulses: %s (%d).", path1, strerror(errno), errno);
                break;
            }
        } else {
            MME_LOG(2, "mcd_monitor", 672, 0, "Received unknown fd value of %d.", pulse.value.sival_int);
        }
    }
    mcd_instance_remove(inst);
    ConnectDetach(inst->coid);
    ChannelDestroy(chid);
    mmpl_disconnect(db);
    close(fd2);
    close(fd1);
    close(fd0);
    MME_VLOG(2, 5, "mcd_monitor", 690, 3, "MCD monitor instance %u exitting.", inst->index);
    free(inst->host);
    free(inst);
    return (void *)rc;
}

static void *mcd_monitor_thread(void *arg)
{
    mcd_monitor(arg);
    return NULL;
}

static int monitor_thread_start(const char *host, const char *root, const char *active, const char *available, const char *eject, unsigned index, char autosync, pthread_attr_t *attr, pthread_mutex_t *mutex)
{
    struct mcd_instance *inst;
    int rc;

    inst = malloc(sizeof *inst);
    if (inst == NULL) {
        MME_LOG(1, "monitor_thread_start", 745, 0, "Unable to allocate MCD instance object: %s (%d).", strerror(errno), errno);
    } else {
        inst->autosync = autosync;
        inst->index = index;
        inst->coid = -1;
        inst->mutex = mutex;
        strcpy(inst->paths[0], root);
        strcat(inst->paths[0], active);
        strcpy(inst->paths[1], root);
        strcat(inst->paths[1], available);
        strcpy(inst->paths[2], root);
        strcat(inst->paths[2], eject);
        inst->host = NULL;
        if (host != NULL && (inst->host = strdup(host)) == NULL) {
            MME_LOG(2, "monitor_thread_start", 771, 0, "Unable to start MCD; no memory.");
            free(inst);
        } else {
            rc = pthread_create(&inst->tid, attr, mcd_monitor_thread, inst);
            if (rc == 0)
                return 0;
            errno = rc;
            MME_LOG(2, "monitor_thread_start", 784, 0, "Unable to start device monitor thread: %s (%d).", strerror(rc), errno);
            free(inst->host);
            free(inst);
        }
    }
    return -1;
}

int mcd_monitor_start(pthread_mutex_t *mutex)
{
    char root[256];
    char active[256];
    char available[256];
    char eject[256];
    char hostpath[256];
    pthread_attr_t attr;
    struct sched_param param;
    int policy;
    unsigned count = 0;
    void *devices;
    void *node;
    const char *name;
    int rc;

    if (mcd_running) {
        MME_VLOG(0, 3, "mcd_monitor_start", 812, 1, "Device detection already running. ");
        errno = EEXIST;
        return -1;
    }
    mcd_instances_init();
    pthread_attr_init(&attr);
    if (pathmonitor_prio != 0) {
        if ((rc = pthread_getschedparam(pthread_self(), &policy, &param)) != 0) {
            MME_VLOG(0, 3, "mcd_monitor_start", 835, 1, "Error getting scheduling; cannot adjust device monitor priority: %s (%d).", strerror(rc), rc);
        } else {
            param.sched_priority = pathmonitor_prio;
            if ((rc = pthread_attr_setschedparam(&attr, &param)) != 0) {
                MME_VLOG(0, 3, "mcd_monitor_start", 843, 1, "Error setting device monitor priority to %d: %s (%d).", sync_prio, strerror(rc), rc);
            } else if ((rc = pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED)) != 0) {
                MME_VLOG(0, 3, "mcd_monitor_start", 851, 1, "Error setting device monitor thread attributes to explicit: %s (%d).", strerror(rc), rc);
            }
        }
    }
    devices = conf_get_element("Devices");
    if (devices != NULL && (node = xml_get_child(devices)) != NULL) {
        do {
            name = ixmlNode_getNodeName(node);
            MME_VLOG(3, 5, "mcd_monitor_start", 872, 4, "Found configuration element named \"%s\".", name);
            if (name != NULL && strcmp(name, "MCD") == 0) {
                if (conf_get_str_from_element_attr(node, "", "root", root, sizeof root, mcd_root) == -1) {
                    MME_LOG(2, "mcd_monitor_start", 886, 0, "Unable to get root to MCD files: %s (%d).", strerror(errno), errno);
                    return -1;
                }
                if (conf_get_str_from_element_attr(node, "", "insert_active", active, sizeof active, mcd_inserted) == -1) {
                    MME_LOG(2, "mcd_monitor_start", 897, 0, "Unable to get MCD insertion active file name: %s (%d).", strerror(errno), errno);
                    return -1;
                }
                if (conf_get_str_from_element_attr(node, "", "insert_available", available, sizeof available, mcd_available) == -1) {
                    MME_LOG(2, "mcd_monitor_start", 907, 0, "Unable to get MCD insertion available file name: %s (%d).", strerror(errno), errno);
                    return -1;
                }
                if (conf_get_str_from_element_attr(node, "", "ejection", eject, sizeof eject, mcd_ejected) == -1) {
                    MME_LOG(2, "mcd_monitor_start", 916, 0, "Unable to get MCD insertion file name: %s (%d).", strerror(errno), errno);
                    return -1;
                }
                if (conf_get_str_from_element_attr(node, "", "hostpath", hostpath, sizeof hostpath, "") == -1) {
                    MME_LOG(2, "mcd_monitor_start", 925, 0, "Unable to get MCD hostpath: %s (%d).", strerror(errno), errno);
                    return -1;
                }
                rc = monitor_thread_start(hostpath[0] ? hostpath : NULL, root, active, available, eject, ++count, auto_sync, &attr, mutex);
                if (rc == -1)
                    return -1;
                mcd_running = 1;
            }
        } while ((node = xml_get_next_sibling(node)) != NULL);
    }
    if (!mcd_running) {
        MME_VLOG(3, 5, "mcd_monitor_start", 947, 4, "Starting default MCD monitor thread.");
        rc = monitor_thread_start(NULL, mcd_root, mcd_inserted, mcd_available, mcd_ejected, ++count, auto_sync, &attr, mutex);
        if (rc == -1)
            return rc;
        mcd_running = 1;
    }
    return 0;
}

int mcd_monitor_stop(void)
{
    pthread_t tids[MCD_MAX_INSTANCES];
    unsigned i = 0;
    struct mcd_instance *inst;
    int rc;

    if (!mcd_running) {
        MME_VLOG(3, 5, "mcd_monitor_stop", 969, 4, "MCD monitoring not running.");
    } else {
        MME_VLOG(3, 5, "mcd_monitor_stop", 973, 4, "Stopping MCD monitor threads.");
        if (pthread_mutex_lock(&mcd_instances_mutex) != 0) {
            MME_LOG(1, "mcd_monitor_stop", 979, 0, "Could not lock MCD instances mutex");
            return -1;
        }
        for (; i < MCD_MAX_INSTANCES; i++) {
            if ((inst = mcd_instances[i]) != NULL) {
                tids[i] = inst->tid;
                if (MsgSendPulse(inst->coid, sched_get_priority_max(SCHED_FIFO), 1, 0) == -1)
                    MME_LOG(2, "mcd_monitor_stop", 988, 0, "Unable to terminate monitor thread instance %u: %s (%d).", ((struct mcd_instance *)mcd_instances[i])->index, strerror(errno), errno);
            } else {
                tids[i] = -1;
            }
        }
        pthread_mutex_unlock(&mcd_instances_mutex);
        for (i = 0; i < MCD_MAX_INSTANCES; i++) {
            if (tids[i] != -1 && (rc = pthread_join(tids[i], NULL)) != 0 && rc != ESRCH)
                MME_LOG(2, "mcd_monitor_stop", 1005, 0, "Unable to join monitor thread: %s (%d).", strerror(rc), rc);
        }
        mcd_running = 0;
    }
    return 0;
}

int mcd_monitor_mountpath_valid(const char *path)
{
    int fd;

    fd = open64(path, O_RDONLY);
    if (fd == -1)
        return -1;
    close(fd);
    return 0;
}
