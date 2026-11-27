#include "sync.h"

struct sync_pass_data {
    pthread_mutex_t mutex;
    struct sync_pass1 *in1;
    struct sync_file *in2;
    unsigned in1_count;
    unsigned in2_count;
};

struct sync_merge_data {
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    struct sync_pass1 *in1;
    struct sync_file *in2;
};

struct sync_ms_updated {
    char pad[40];
};

extern struct sync_pass_data sync_pass __asm__("d_08233c38");
extern struct sync_merge_data sync_merge_data __asm__("d_08233c70");
extern uint64_t sync_pass_checked __asm__("d_08233c30");
extern void *sync_prio_folders __asm__("d_0822bcd8");
extern pthread_mutex_t sync_prio_mutex __asm__("d_08233698");
extern char sync_count_data[] __asm__("d_082336a0");
extern unsigned sync_ms_updated_count __asm__("d_0822bce8");
extern struct sync_ms_updated *sync_ms_updated __asm__("d_0822bce4");
extern unsigned max_sync_threads;
extern unsigned option_sync_buffer;
extern char *mmedb;

int mmpl_connect(void *db, const char *name);

int sync_context_data_init(void)
{
    unsigned i;
    int rc;

    rc = pthread_mutex_init(&sync_context_data.mutex, NULL);
    if (rc != 0) {
        MME_LOG(1, "sync_context_data_init", 152, 0, "Unable to create sync thread context mutex: %s (%d).", strerror(rc), rc);
        goto fail;
    }
    rc = pthread_cond_init(&sync_context_data.cond, NULL);
    if (rc != 0) {
        MME_LOG(1, "sync_context_data_init", 160, 0, "Unable to create sync thread context condvar: %s (%d).", strerror(rc), rc);
        pthread_mutex_destroy(&sync_context_data.mutex);
fail:
        errno = rc;
        return -1;
    }
    sync_context_data.count = max_sync_threads;
    sync_context_data.active = 0;
    sync_context_data.threads = malloc(max_sync_threads * sizeof(struct sync_thread));
    if (sync_context_data.threads == NULL) {
        MME_LOG(1, "sync_context_data_init", 172, 0, "Unable to allocate sync thread context space.");
        pthread_cond_destroy(&sync_context_data.cond);
        pthread_mutex_destroy(&sync_context_data.mutex);
        return -1;
    }
    for (i = 0; i < sync_context_data.count; i++)
        sync_context_data.threads[i].msid = 0;
    sync_context_data.pending = NULL;
    return 0;
}

int sync_pass_data_init(void)
{
    if (pthread_mutex_init(&sync_pass.mutex, NULL) != 0) {
        MME_LOG(1, "sync_pass_data_init", 193, 0, "Could not initialize mutex for sync pass data.");
        return -1;
    }
    sync_pass.in1 = calloc(option_sync_buffer, sizeof(struct sync_pass1));
    if (sync_pass.in1 == NULL) {
        MME_LOG(1, "sync_pass_data_init", 200, 0, "Could not allocate buffer for first pass input.");
        pthread_mutex_destroy(&sync_pass.mutex);
        return -1;
    }
    sync_pass.in2 = calloc(option_sync_buffer, sizeof(struct sync_file));
    if (sync_pass.in2 == NULL) {
        MME_LOG(1, "sync_pass_data_init", 208, 0, "Could not allocate buffer for second pass input.");
        free(sync_pass.in1);
        pthread_mutex_destroy(&sync_pass.mutex);
        return -1;
    }
    sync_pass.in1_count = 0;
    sync_pass.in2_count = 0;
    return 0;
}

int sync_merge_data_init(void)
{
    if (pthread_mutex_init(&sync_merge_data.mutex, NULL) != 0) {
        MME_LOG(1, "sync_merge_data_init", 226, 0, "Could not initialize mutex for sync merge data.");
        return -1;
    }
    sync_merge_data.in1 = calloc(option_sync_buffer, sizeof(struct sync_pass1));
    if (sync_merge_data.in1 == NULL) {
        MME_LOG(1, "sync_merge_data_init", 232, 0, "Could not allocate buffer for first pass input.");
        pthread_mutex_destroy(&sync_merge_data.mutex);
        return -1;
    }
    sync_merge_data.in2 = calloc(option_sync_buffer, sizeof(struct sync_file));
    if (sync_merge_data.in2 == NULL) {
        MME_LOG(1, "sync_merge_data_init", 239, 0, "Could not allocate buffer for second pass input.");
        free(sync_merge_data.in1);
        pthread_mutex_destroy(&sync_merge_data.mutex);
        return -1;
    }
    if (pthread_cond_init(&sync_merge_data.cond, NULL) != 0) {
        MME_LOG(1, "sync_merge_data_init", 247, 0, "Could not initial conditional variable for sync merge data.");
        free(sync_merge_data.in2);
        free(sync_merge_data.in1);
        pthread_mutex_destroy(&sync_merge_data.mutex);
        return -1;
    }
    return 0;
}

int sync_init(void)
{
    sync_prio_folders = NULL;
    sync_pass_checked = 0;
    if (pthread_mutex_init(&sync_prio_mutex, NULL) != 0) {
        MME_LOG(1, "sync_init", 266, 0, "Could not initialize mutex for sync merge data.");
        return -1;
    }
    if (mmpl_connect(sync_count_data, mmedb) == -1) {
        MME_LOG(1, "sync_init", 271, 0, "Could not connect to Multi Media Playlist database");
        return -1;
    }
    sync_ms_updated_count = max_sync_threads;
    sync_ms_updated = malloc(max_sync_threads * sizeof(struct sync_ms_updated));
    if (sync_ms_updated == NULL) {
        MME_LOG(1, "sync_init", 281, 0, "Could not allocated media store updated array.");
        return -1;
    }
    if (sync_context_data_init() == -1)
        return -1;
    if (sync_pass_data_init() == -1)
        return -1;
    if (sync_merge_data_init() == -1)
        return -1;
    return 0;
}

int sync_msid_known(uint64_t msid) __asm__("FUN_081a0240");
int sync_msid_known(uint64_t msid)
{
    struct sync_thread *p;
    unsigned i;
    int found;

    found = 0;
    for (i = 0; i < sync_context_data.count; i++) {
        if (sync_context_data.threads[i].msid == msid) {
            found = 1;
            break;
        }
    }
    if (!found) {
        for (p = sync_context_data.pending; p != NULL; p = p->next) {
            if (p->msid == msid) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

void sync_status_get_by_msid(uint64_t msid, short *state, short *type, int *status)
{
    struct sync_thread *p;
    unsigned i;
    int found;

    found = 0;
    *state = 0;
    *type = 0;
    i = pthread_mutex_lock(&sync_context_data.mutex);
    if (i != 0) {
        MME_LOG(1, "sync_status_get_by_msid", 350, 0, "Unable to take sync context data mutex: %s (%d).", strerror(i), i);
        return;
    }
    for (i = 0; i < sync_context_data.count; i++) {
        if (sync_context_data.threads[i].msid == msid) {
            *state = sync_context_data.threads[i].state;
            *type = sync_context_data.threads[i].type;
            *status = sync_context_data.threads[i].status;
            found = 1;
            break;
        }
    }
    if (!found) {
        for (p = sync_context_data.pending; p != NULL; p = p->next) {
            if (p->msid == msid) {
                *type = p->type;
                *status = p->status;
                break;
            }
        }
    }
    pthread_mutex_unlock(&sync_context_data.mutex);
}

int sync_has_ms(uint64_t msid)
{
    int found;
    int rc;

    found = 0;
    rc = pthread_mutex_lock(&sync_context_data.mutex);
    if (rc == 0) {
        do {
            found = sync_msid_known(msid);
        } while (0);
        pthread_mutex_unlock(&sync_context_data.mutex);
    } else {
        MME_LOG(1, "sync_has_ms", 388, 0, "Unable to take sync context data mutex: %s (%d).", strerror(rc), rc);
    }
    return found;
}

uint64_t *sync_active_msids_get(void)
{
    struct sync_thread *p;
    uint64_t *list;
    unsigned i;
    unsigned j;
    unsigned n;

    n = 0;
    list = NULL;
    i = pthread_mutex_lock(&sync_context_data.mutex);
    if (i != 0) {
        MME_LOG(1, "sync_active_msids_get", 409, 0, "Unable to take sync context data mutex: %s (%d).", strerror(i), i);
        return NULL;
    }
    for (i = 0; i < sync_context_data.count; i++)
        if (sync_context_data.threads[i].msid != 0)
            n++;
    for (p = sync_context_data.pending; p != NULL; p = p->next)
        if (p->msid != 0)
            n++;
    if (n != 0) {
        j = 0;
        list = malloc((n + 1) * sizeof *list);
        for (i = 0; i < sync_context_data.count; i++)
            if (sync_context_data.threads[i].msid != 0)
                list[j++] = sync_context_data.threads[i].msid;
        for (p = sync_context_data.pending; p != NULL; p = p->next)
            if (p->msid != 0)
                list[j++] = p->msid;
        list[j] = 0;
    }
    pthread_mutex_unlock(&sync_context_data.mutex);
    return list;
}

struct sync_thread *pending_sync_context_block_add(void)
{
    struct sync_thread *block;
    struct sync_thread *p;
    int i;

    block = malloc(8 * sizeof *block);
    if (block == NULL)
        return NULL;
    p = block;
    for (i = 0; i < 7; i++) {
        p->msid = 0;
        p->next = p + 1;
        p = p->next;
    }
    p->msid = 0;
    p->next = NULL;
    return block;
}

void *sync_target_folder_get(void *thread)
{
    struct sync_thread *t = thread;

    return t->folder[0] != '\0' ? t->folder : NULL;
}

static void sync_context_set(struct sync_thread *t, uint64_t msid, const char *mountpath, const char *folder, int status, unsigned flags, const char *file, uint64_t id)
{
    t->msid = msid;
    t->cancelled = 0;
    strcpy(t->mountpath, mountpath);
    strcpy(t->folder, folder);
    t->state = 0;
    t->type = flags & 7;
    if ((flags & 7) == 0)
        t->type = 7;
    t->flags = flags & ~7;
    t->tid = 0;
    t->status = status;
    if (file != NULL)
        strcpy(t->file, file);
    else
        t->file[0] = '\0';
    t->id = id;
}

int pending_sync_add(uint64_t msid, const char *mountpath, const char *folder, int status, unsigned flags, const char *file, uint64_t id) __asm__("FUN_081a07c0");
int pending_sync_add(uint64_t msid, const char *mountpath, const char *folder, int status, unsigned flags, const char *file, uint64_t id)
{
    struct sync_thread *p;
    struct sync_thread *prev;

    p = sync_context_data.pending;
    prev = NULL;
    if (verbose > 5)
        MME_LOG(5, "pending_sync_add", 559, 6, "%s entry: location %p, previous %p.", "pending_sync_add", p, prev);
    while (p != NULL && p->msid != 0) {
        prev = p;
        p = p->next;
    }
    if (p == NULL) {
        p = pending_sync_context_block_add();
        if (p == NULL)
            return -1;
        if (prev != NULL)
            prev->next = p;
        else
            sync_context_data.pending = p;
    }
    if (verbose > 5)
        MME_LOG(5, "pending_sync_add", 599, 6, "%s: location %p, msid %llu at '%s'.", "pending_sync_add", p, msid, mountpath);
    sync_context_set(p, msid, mountpath, folder, status, flags, file, id);
    return 0;
}

struct sync_thread *sync_active_add(uint64_t msid, const char *mountpath, const char *folder, int status, unsigned flags, const char *file, uint64_t id)
{
    struct sync_thread *t;
    unsigned i;

    t = NULL;
    for (i = 0; i < sync_context_data.count; i++) {
        if (sync_context_data.threads[i].msid == 0) {
            sync_context_data.threads[i].msid = msid;
            t = &sync_context_data.threads[i];
            sync_context_set(t, msid, mountpath, folder, status, flags, file, id);
            sync_context_data.active++;
            break;
        }
    }
    return t;
}

int sync_cancel_by_status(int status)
{
    struct {
        uint64_t msid;
        int status;
    } ev;
    struct sync_thread *p;
    unsigned i;

    for (i = 0; i < sync_context_data.count; i++) {
        if (sync_context_data.threads[i].msid != 0 && sync_context_data.threads[i].status == status) {
            sync_context_data.threads[i].cancelled = 1;
            break;
        }
    }
    if (i >= sync_context_data.count) {
        for (p = sync_context_data.pending; p != NULL; p = p->next) {
            if (p->status == status) {
                ev.msid = p->msid;
                ev.status = status;
                ntfy_add_event(0, 2, 29, &ev, sizeof ev);
                p->msid = 0;
            }
        }
    }
    return 0;
}

int sync_cancel_by_msid(uint64_t msid) __asm__("FUN_081a0aa0");
int sync_cancel_by_msid(uint64_t msid)
{
    unsigned i;
    int rc;

    rc = 0;
    for (i = 0; i < sync_context_data.count; i++) {
        if (sync_context_data.threads[i].msid == msid) {
            if (sync_context_data.threads[i].status != 0)
                sync_context_data.threads[i].cancelled = 1;
            else
                rc = -1;
            break;
        }
    }
    return rc;
}
struct sync_thread *sync_context_create(uint64_t msid, const char *mountpath, const char *folder, int status, unsigned flags, const char *file, uint64_t id)
{
    struct sync_thread *t;
    int pending;
    int rc;

    pending = 0;
    rc = pthread_mutex_lock(&sync_context_data.mutex);
    if (rc != 0) {
        MME_LOG(1, "sync_context_create", 739, 0, "Unable to take sync context data mutex: %s (%d).", strerror(rc), rc);
        errno = rc;
        return NULL;
    }
    if (sync_msid_known(msid)) {
        if (!(flags & 0x2000)) {
            pthread_mutex_unlock(&sync_context_data.mutex);
            MME_VLOG(0, 3, "sync_context_create", 757, 1, "Mediastore %llu '%s' already being synchronized.", msid, mountpath);
            errno = EBUSY;
            return NULL;
        }
        if (sync_cancel_by_msid(msid) == -1) {
            pthread_mutex_unlock(&sync_context_data.mutex);
            MME_VLOG(0, 3, "sync_context_create", 769, 1, "Mediastore %llu '%s' already being synchronized by full sync (can't be cancelled).", msid, mountpath);
            errno = EBUSY;
            return NULL;
        }
        pending = 1;
    } else if (sync_context_data.active >= sync_context_data.count) {
        pending = 1;
    }
    if (pending) {
        if ((rc = pending_sync_add(msid, mountpath, folder, status, flags, file, id)) == -1)
            MME_LOG(1, "sync_context_create", 794, 0, "Unable to sync msid %lld at '%s': %s (%d).", msid, mountpath, strerror(errno), errno);
        else
            errno = 0;
        pthread_mutex_unlock(&sync_context_data.mutex);
        return NULL;
    }
    t = sync_active_add(msid, mountpath, folder, status, flags, file, id);
    pthread_mutex_unlock(&sync_context_data.mutex);
    if (t != NULL && verbose > 5)
        mme_log(5, "sync_context_create", 812, 6, "Allocated context for sync thread for msid %lld at %p.", msid, t);
    return t;
}
