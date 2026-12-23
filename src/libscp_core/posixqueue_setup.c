#include "scp.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct QueueAddr {
    char *name;
} QueueAddr;

typedef struct PosixQ {
    int mode;
    QueueAddr *addr;
    void *readQueue;
    void *writeQueue;
    char *readName;
    char *writeName;
    int f24;
    void *readBuf;
    void *writeBuf;
    unsigned int msgSize;
    unsigned int maxMsg;
    unsigned int clientMsgSize;
    unsigned int clientMaxMsg;
    char *path;
} PosixQ;

const char requestConnection[] __attribute__((visibility("hidden"), aligned(4))) = "REQUEST_CONNECTION";
const char posixQueueWrite[] __attribute__((visibility("hidden"), aligned(4))) = "_WRITE_";
const char posixQueueRead[] __attribute__((visibility("hidden"), aligned(4))) = "_READ_";

int starRec_PAL_PosixQueuesCreate(void **q, const char *name, int mode, unsigned int maxMsg, unsigned int size);
int starRec_PAL_PosixQueuesClose(void **q);
int starRec_PAL_PosixQueuesDestroy(const char *name);
int sPtrDist(const char *a, const char *b) __asm__("FUN_000390c8");
int sQueue_SplitName(char *name, char *arg, char **out, unsigned int *major, unsigned int *minor, int mode)
    __asm__("FUN_000393c8");
int sPosixQ_Setup(PosixQ *p, char *key, int mode) __asm__("FUN_0003958c");

static inline int sPosixQ_Create(PosixQ *q, const char *name, unsigned int maxMsg, unsigned int size)
{
    unsigned int len = 0;
    int err = 0;

    if (MAX(StarRec_PAL_strlen(requestConnection), 10u) >= size) {
        size = MAX(StarRec_PAL_strlen(requestConnection), 10u) + 1;
    }
    if (name != NULL) {
        len = StarRec_PAL_strlen(name) + StarRec_PAL_strlen(posixQueueWrite) + 1;
    } else {
        err = 4;
    }
    if (err == 0) {
        if (q == NULL) {
            err = 4;
        } else {
            q->msgSize = size;
            q->maxMsg = maxMsg;
            q->writeName = internStarRec_PAL_calloc(1, len);
            if (q->writeName == NULL) {
                err = 6;
            } else {
                StarRec_PAL_strcpy(q->writeName, name);
                StarRec_PAL_strcat(q->writeName, posixQueueWrite);
                len = StarRec_PAL_strlen(name);
                len += StarRec_PAL_strlen(posixQueueRead);
                q->readName = internStarRec_PAL_calloc(1, len + 1);
                if (q->readName == NULL) {
                    internStarRec_PAL_free(q->writeName);
                    q->writeName = NULL;
                    err = 6;
                } else {
                    StarRec_PAL_strcpy(q->readName, name);
                    StarRec_PAL_strcat(q->readName, posixQueueRead);
                    if (q->readBuf == NULL) {
                        q->readBuf = internStarRec_PAL_calloc(1, q->msgSize);
                        if (q->readBuf == NULL) {
                            err = 6;
                        }
                    }
                    if (q->writeBuf == NULL) {
                        q->writeBuf = internStarRec_PAL_calloc(1, q->msgSize);
                        if (q->writeBuf == NULL) {
                            err = 6;
                        }
                    }
                }
            }
        }
    }
    if (q != NULL && err == 0) {
        if (q->readQueue == NULL) {
            starRec_PAL_PosixQueuesDestroy(q->readName);
            if (starRec_PAL_PosixQueuesCreate(&q->readQueue, q->readName, 2, maxMsg, q->msgSize) != 0) {
                err = 7;
            }
        }
        if (q->writeQueue == NULL) {
            starRec_PAL_PosixQueuesDestroy(q->writeName);
            if (starRec_PAL_PosixQueuesCreate(&q->writeQueue, q->writeName, 1, maxMsg, q->msgSize) != 0) {
                err = 7;
            }
        }
    }
    if (q != NULL && err != 0) {
        if (q->writeQueue != NULL) {
            starRec_PAL_PosixQueuesClose(&q->writeQueue);
        }
        if (q->readQueue != NULL) {
            starRec_PAL_PosixQueuesClose(&q->readQueue);
        }
        if (q->readName != NULL) {
            internStarRec_PAL_free(q->readName);
            q->readName = NULL;
        }
        if (q->writeName != NULL) {
            internStarRec_PAL_free(q->writeName);
            q->writeName = NULL;
        }
        if (q->readBuf != NULL) {
            internStarRec_PAL_free(q->readBuf);
            q->readBuf = NULL;
        }
        if (q->writeBuf != NULL) {
            internStarRec_PAL_free(q->writeBuf);
            q->writeBuf = NULL;
        }
    }
    return err;
}

int sPosixQ_Setup(PosixQ *p, char *key, int mode)
{
    int ret = 4;
    char *name = NULL;
    unsigned int maxMsg = 0;
    unsigned int size = 0;

    if (p != NULL) {
        p->mode = mode;
        ret = sQueue_SplitName(p->addr->name, key, &name, &maxMsg, &size, 1);
        if (ret != 0) {
            ret = 4;
        } else {
            if (mode == 1) {
                char *slash = StarRec_PAL_strrchr(name, '/');

                p->clientMsgSize = size;
                p->clientMaxMsg = maxMsg;
                size = 40;
                maxMsg = 100;
                if (slash != NULL) {
                    unsigned int len = sPtrDist(slash, name);

                    size = size + len + 1;
                    p->path = internStarRec_PAL_calloc(1, len + 1);
                    if (p->path != NULL) {
                        StarRec_PAL_strncpy(p->path, name, len);
                    } else {
                        ret = 6;
                    }
                }
            }
            if (ret == 0) {
                ret = sPosixQ_Create(p, name, maxMsg, size);
            }
        }
        if (name != NULL) {
            internStarRec_PAL_free(name);
        }
    }
    return ret;
}
