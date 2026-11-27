#include <pthread.h>
#include "mmeint.h"

int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);

struct outputdevice_attr {
    unsigned volume;
    unsigned balance;
    int fade;
    unsigned mute;
    uint64_t delay;
};

struct outputdevice {
    uint64_t id;
    int pad8[2];
    int type;
    int pad14;
    struct outputdevice_attr attr;
    int pad30;
    struct outputdevice *next;
};

struct outputdevices {
    struct outputdevice *head;
    pthread_mutex_t mutex;
};

static struct outputdevice *add_node(void *db, struct outputdevices *od, uint64_t id) __asm__("FUN_081c6e40");
static struct outputdevice *get_node(void *db, struct outputdevices *od, uint64_t id) __asm__("FUN_081c6fe0");

static struct outputdevice *add_node(void *db, struct outputdevices *od, uint64_t id)
{
    struct sql_arg args[1];
    void *res;
    struct outputdevice *node;

    node = calloc(1, sizeof *node);
    if (node == NULL) {
        MME_LOG(1, "add_node", 38, 0, "Could not allocate memory for an output device node");
        return NULL;
    }
    node->id = id;
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &id;
    if (sql_exec(db, 0x156, "SELECT type FROM outputdevices WHERE outputdeviceid=?1;", args, 1, &res) == -1) {
        free(node);
        return NULL;
    }
    if (qdb_rows(res) != 1) {
        MME_LOG(2, "add_node", 53, 0, "Could not get output device type for outputdeviceid=%lld", id);
        free(node);
        qdb_freeresult(res);
        errno = EINVAL;
        return NULL;
    }
    node->type = *(int *)qdb_cell(res, 0, 0);
    qdb_freeresult(res);
    if (node->type == 1) {
        node->attr.volume = 50;
        node->attr.balance = 50;
        node->attr.fade = 50;
        node->attr.mute = 0;
        node->attr.delay = 0;
    } else if (node->type == 2) {
        node->attr.volume = 0;
    }
    node->next = od->head;
    od->head = node;
    return node;
}

static struct outputdevice *get_node(void *db, struct outputdevices *od, uint64_t id)
{
    struct outputdevice *node;

    for (node = od->head; node; node = node->next) {
        if (node->id == id)
            return node;
    }
    return add_node(db, od, id);
}

int outputdevices_getattr(void *db, struct outputdevices *od, uint64_t id, struct outputdevice_attr *attr)
{
    struct outputdevice *node;

    if (id == 0) {
        MME_LOG(1, "outputdevices_getattr", 112, 0, "Invalid mmeid passed into getattr");
        return -1;
    }
    if (pthread_mutex_lock(&od->mutex) != 0) {
        MME_LOG(1, "outputdevices_getattr", 117, 0, "Could not lock a mutex");
        return -1;
    }
    node = get_node(db, od, id);
    if (node == NULL) {
        MME_LOG(2, "outputdevices_getattr", 123, 0, "Error getting output device attributes");
        pthread_mutex_unlock(&od->mutex);
        return -1;
    }
    *attr = node->attr;
    pthread_mutex_unlock(&od->mutex);
    return 0;
}

int outputdevices_saveattr(void *db, struct outputdevices *od, uint64_t id, struct outputdevice_attr *attr)
{
    struct outputdevice *node;

    if (id == 0) {
        MME_LOG(1, "outputdevices_saveattr", 141, 0, "Invalid mmeid passed into gettype");
        return -1;
    }
    if (pthread_mutex_lock(&od->mutex) != 0) {
        MME_LOG(1, "outputdevices_saveattr", 146, 0, "Could not lock a mutex");
        return -1;
    }
    node = get_node(db, od, id);
    if (node == NULL) {
        MME_LOG(2, "outputdevices_saveattr", 151, 0, "Error getting output device attributes");
        pthread_mutex_unlock(&od->mutex);
        return -1;
    }
    if (node->type == 1) {
        if (attr->volume > 100) {
            if (verbose > 0)
                MME_LOG(3, "outputdevices_saveattr", 158, 1, "Invalid volume %d", attr->volume);
            pthread_mutex_unlock(&od->mutex);
            errno = EINVAL;
            return -1;
        }
        if (attr->balance > 100) {
            if (verbose > 0)
                MME_LOG(3, "outputdevices_saveattr", 164, 1, "Invalid balance %d", attr->balance);
            pthread_mutex_unlock(&od->mutex);
            errno = EINVAL;
            return -1;
        }
        if (attr->fade < 0 || (int)attr->mute > 100) {
            if (verbose > 0)
                MME_LOG(3, "outputdevices_saveattr", 170, 1, "Invalid fade %d", attr->fade);
            pthread_mutex_unlock(&od->mutex);
            errno = EINVAL;
            return -1;
        }
        if (attr->delay < 0) {
            if (verbose > 0)
                MME_LOG(3, "outputdevices_saveattr", 176, 1, "Invalid delay %d", attr->delay);
            pthread_mutex_unlock(&od->mutex);
            errno = EINVAL;
            return -1;
        }
        if (attr->mute > 1) {
            if (verbose > 0)
                MME_LOG(3, "outputdevices_saveattr", 182, 1, "Invalid mute %d", attr->mute);
            pthread_mutex_unlock(&od->mutex);
            errno = EINVAL;
            return -1;
        }
    } else if (node->type == 2) {
        if ((int)attr->volume < 0) {
            if (verbose > 0)
                MME_LOG(3, "outputdevices_saveattr", 189, 1, "Invalid layer %d", attr->volume);
            pthread_mutex_unlock(&od->mutex);
            errno = EINVAL;
            return -1;
        }
    } else {
        MME_LOG(1, "outputdevices_saveattr", 195, 0, "Unsupported outputdevice type %d", node->type);
        pthread_mutex_unlock(&od->mutex);
        errno = EINVAL;
        return -1;
    }
    node->attr = *attr;
    pthread_mutex_unlock(&od->mutex);
    return 0;
}

int outputdevices_init(struct outputdevices *od)
{
    if (pthread_mutex_init(&od->mutex, NULL) != 0) {
        MME_LOG(1, "outputdevices_init", 210, 0, "Could not initialize a mutex");
        return -1;
    }
    od->head = NULL;
    return 0;
}

void outputdevices_free(struct outputdevices *od)
{
    struct outputdevice *node;
    struct outputdevice *next;

    if (pthread_mutex_lock(&od->mutex) != 0) {
        MME_LOG(1, "outputdevices_free", 222, 0, "Could not lock a mutex.  Leaking memory");
        od->head = NULL;
        return;
    }
    for (node = od->head; node; node = next) {
        next = node->next;
        free(node);
    }
    pthread_mutex_unlock(&od->mutex);
}
