#include "mmeint.h"
#include <pthread.h>

struct devattr {
    char pad0[0x78];
    uint64_t ctrlid;
    void *cc;
    int pad84;
    int refs;
    int pad8c;
};

struct ocb {
    char pad0[24];
    struct devattr *dev;
    int pad28;
    char area[12];
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    char explore;
    char pad61[3];
    char explore_db[0x5c8 - 64];
    char explore_db2[0x1b00 - 0x5c8];
    void *ntfy;
    char db[0x208c - 0x1b04];
    pthread_mutex_t lock;
    int pad2094;
};

struct ctp {
    int rcvid;
    int nd;
    int srcnd;
    int pid;
    int tid;
};

extern void *mmedb;
extern int ocb_locked __asm__("d_0822bc3c");

void *ntfy_allocateClient(uint64_t ctrlid, void *cc);
void ntfy_freeClient(void *ntfy);
int mmpl_connect(void *db, void *name);
void mmpl_disconnect(void *db);
void explore_client_terminated(struct ocb *ocb, void *db);
int browse_end(struct ocb *ocb);
void atomic_add(volatile unsigned *loc, unsigned incr);
void atomic_sub(volatile unsigned *loc, unsigned decr);

struct ocb *ocb_calloc(void *ctp, struct devattr *dev)
{
    struct ocb *ocb;
    int stage;
    int rc;

    stage = 0;
    ocb = calloc(1, sizeof *ocb);
    if (ocb == NULL) {
        MME_LOG(2, "ocb_calloc", 37, 0, "Could not calloc() ocb!\n");
        goto fail;
    }
    ocb->explore = 0;
    stage++;
    ocb->ntfy = ntfy_allocateClient(dev->ctrlid, dev->cc);
    if (ocb->ntfy == NULL) {
        MME_LOG(2, "ocb_calloc", 46, 0, "Too many clients connected.  Forcing disconnect.");
        goto fail;
    }
    stage++;
    memset(ocb->area, 0, 0x1ae0);
    if (pthread_mutex_init(&ocb->mutex, NULL) != 0) {
        MME_LOG(1, "ocb_calloc", 53, 0, "Could not initialize mutex");
        goto fail;
    }
    stage++;
    if (pthread_cond_init(&ocb->cond, NULL) != 0) {
        MME_LOG(1, "ocb_calloc", 59, 0, "Could not initialize condition variable");
        goto fail;
    }
    stage++;
    if (mmpl_connect(ocb->db, mmedb) == -1) {
        MME_LOG(1, "ocb_calloc", 65, 0, "Could not connect to MME database");
        goto fail;
    }
    stage++;
    rc = pthread_mutex_init(&ocb->lock, NULL);
    if (rc != 0) {
        MME_LOG(1, "ocb_calloc", 71, 0, "Could not initialize mutext: %s", strerror(rc));
        goto fail;
    }
    if (verbose > 1)
        MME_LOG(5, "ocb_calloc", 79, 2, "Connection to MME opened (ocb %p).", ocb);
    ocb->dev = dev;
    atomic_add((unsigned *)&dev->refs, 1);
    return ocb;
fail:
    switch (stage) {
    case 6:
        pthread_mutex_destroy(&ocb->lock);
    case 5:
        mmpl_disconnect(ocb->db);
    case 4:
        pthread_cond_destroy(&ocb->cond);
    case 3:
        pthread_mutex_destroy(&ocb->mutex);
    case 2:
        ntfy_freeClient(ocb->ntfy);
    case 1:
        free(ocb);
    case 0:
        break;
    }
    return NULL;
}

void ocb_free(struct ocb *ocb)
{
    int rc;

    atomic_sub((unsigned *)&ocb->dev->refs, 1);
    explore_client_terminated(ocb, ocb->db);
    rc = browse_end(ocb);
    if (rc == -1)
        MME_LOG(2, "ocb_free", 134, 0, "browse_end() failed, couldn't free ocb %s", strerror(errno));
    pthread_mutex_destroy(&ocb->mutex);
    pthread_cond_destroy(&ocb->cond);
    pthread_mutex_destroy(&ocb->lock);
    mmpl_disconnect(ocb->db);
    if (ocb->explore) {
        mmpl_disconnect(ocb->explore_db);
        mmpl_disconnect(ocb->explore_db2);
    }
    ntfy_freeClient(ocb->ntfy);
    if (verbose > 1)
        MME_LOG(5, "ocb_free", 149, 2, "Connection to MME closed (ocb %p).", ocb);
    if (rc == 1)
        free(ocb);
}

int ocb_lock(struct ctp *ctp, void *msg, struct ocb *ocb)
{
    int rc;

    rc = pthread_mutex_trylock(&ocb->lock);
    if (rc == 0)
        atomic_add((unsigned *)&ocb_locked, 1);
    else if (rc == EBUSY)
        MME_LOG(1, "ocb_lock", 179, 0, "Concurrent MME handle usage pid %d, tid %d!", ctp->pid, ctp->tid);
    return rc;
}

int ocb_unlock(void *ctp, void *msg, struct ocb *ocb)
{
    atomic_sub((unsigned *)&ocb_locked, 1);
    return pthread_mutex_unlock(&ocb->lock);
}
