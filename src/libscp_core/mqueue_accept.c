#include "scp.h"

typedef struct PosixQ {
    int mode;
    char **addr;
    void *readQueue;
    void *writeQueue;
    char *readName;
    char *writeName;
    int f24;
    char *readBuf;
    char *writeBuf;
    unsigned int msgSize;
    unsigned int maxMsg;
    unsigned int clientMsgSize;
    unsigned int clientMaxMsg;
    char *path;
    StarRec_PAL_Mutex mutex;
} PosixQ;

typedef struct MQueue {
    int a[7];
    PosixQ *q;
} MQueue;

extern const char requestConnection[] __attribute__((visibility("hidden")));
extern const char closeConnection[] __attribute__((visibility("hidden")));

static unsigned int connectionCount = 0;

int starRec_PAL_PosixQueuesSend(void *q, int prio, const char *data, unsigned int len);
int starRec_PAL_PosixQueuesReceive(void *q, unsigned int *len, char *buf, unsigned int size);
int IPC_Com_DeInit_MQUEUE_QNX(MQueue **h);
int sPtrDist(const char *a, const char *b) __asm__("FUN_000390c8");
MQueue *sMQueue_Create(char **name) __asm__("FUN_000390f4");
int sPosixQ_Setup(PosixQ *p, char *key, int mode) __asm__("FUN_0003958c");
int sMQueue_Close(MQueue *owner) __asm__("FUN_00039b58");
int sMQueue_Accept(MQueue *owner, MQueue **out, char *key) __asm__("FUN_0003a3c0");

static __inline__ MQueue *sMQueue_Connect(PosixQ *q)
{
    char *name = NULL;
    unsigned int time = StarRec_PAL_getCurrentTime();
    MQueue *conn = NULL;
    char *slash;
    int len;
    int rc;

    if (q == NULL) {
        conn = NULL;
    } else {
        slash = StarRec_PAL_strrchr(q->readName, '/');
        if (slash == NULL) {
            name = internStarRec_PAL_calloc(1, 35);
            if (name != NULL) {
                StarRec_PAL_sprintf(name, "%x_%x|%i|%i", time, connectionCount, q->clientMaxMsg, q->clientMsgSize);
            }
        } else {
            name = internStarRec_PAL_calloc(1, sPtrDist(slash, q->readName) + 36);
            if (name != NULL) {
                StarRec_PAL_strncpy(name, q->readName, sPtrDist(slash, q->readName) + 1);
                StarRec_PAL_sprintf(name, "%s%x_%x|%i|%i", name, time, connectionCount, q->clientMaxMsg,
                                    q->clientMsgSize);
            }
        }
        if (name == NULL || q->msgSize < StarRec_PAL_strlen(name)) {
            conn = NULL;
        } else {
            conn = sMQueue_Create(q->addr);
            if (conn != NULL) {
                rc = sPosixQ_Setup(conn->q, name, 3);
                if (rc != 0) {
                    IPC_Com_DeInit_MQUEUE_QNX(&conn);
                    conn = NULL;
                } else {
                    conn->q->mode = 3;
                    slash = StarRec_PAL_strrchr(q->readName, '/');
                    if (slash == NULL) {
                        StarRec_PAL_sprintf(name, "%x_%x", time, connectionCount);
                    } else {
                        len = sPtrDist(slash, q->readName);
                        StarRec_PAL_strncpy(name, q->readName, len + 1);
                        name[len + 1] = 0;
                        StarRec_PAL_sprintf(name, "%s%x_%x", name, time, connectionCount);
                    }
                    if (starRec_PAL_PosixQueuesSend(q->writeQueue, 2, name, q->msgSize) != 0) {
                        sMQueue_Close(conn);
                        IPC_Com_DeInit_MQUEUE_QNX(&conn);
                        conn = NULL;
                    }
                }
            }
            connectionCount++;
            if (connectionCount > 99999999) {
                connectionCount = 0;
            }
        }
    }
    if (name != NULL) {
        internStarRec_PAL_free(name);
    }
    return conn;
}

int sMQueue_Accept(MQueue *owner, MQueue **out, char *key)
{
    int ret = 0;
    unsigned int len = 0;
    PosixQ *q = NULL;
    PosixQ *t;
    int rc;

    if (owner == NULL || out == NULL || (t = owner->q) == NULL) {
        ret = 4;
    } else {
        q = t;
        if (q->readQueue == NULL || q->writeQueue == NULL || q->readBuf == NULL || q->writeBuf == NULL) {
            ret = sPosixQ_Setup(q, key, 1);
        }
        StarRec_PAL_MutexWait(q->mutex);
    }
    if (q != NULL && ret == 0) {
        rc = starRec_PAL_PosixQueuesReceive(q->readQueue, &len, q->readBuf, q->msgSize);
        if (rc != 0 || out == NULL) {
            ret = 7;
        } else if (StarRec_PAL_strcmp(q->readBuf, closeConnection) == 0) {
            ret = 1;
            *out = NULL;
        } else if (StarRec_PAL_strcmp(q->readBuf, requestConnection) == 0) {
            *out = sMQueue_Connect(q);
            if (*out == NULL) {
                ret = 7;
            }
        } else {
            ret = 7;
        }
        StarRec_PAL_MutexSignal(q->mutex);
    }
    return ret;
}
