#include "scp.h"

typedef struct PqPair {
    int state;
    char **name;
    void *wq;
    void *rq;
    char *wname;
    char *rname;
    int a24;
    char *rbuf;
    char *wbuf;
    unsigned int maxsize;
} PqPair;

typedef struct PqOwner {
    int a[7];
    PqPair *q;
} PqOwner;

int starRec_PAL_PosixQueuesClose(void *q);
int starRec_PAL_PosixQueuesSend(void *q, int prio, const char *data, unsigned int len);
int starRec_PAL_PosixQueuesReceive(void *q, unsigned int *len, char *buf, unsigned int size);
int sQueue_SplitName(char *name, void *arg, char **out, int major, int minor, int mode) __asm__("FUN_000393c8");
int sQueue_OpenPair(PqPair *p, const char *name) __asm__("FUN_000399ac");
int sMQueue_Reconnect(PqOwner *owner, void *arg) __asm__("FUN_00039cd8");
extern const char requestConnection[] __asm__("d_00055b94") __attribute__((visibility("hidden")));
extern const char closeConnection[] __attribute__((visibility("hidden")));

int sMQueue_Reconnect(PqOwner *owner, void *arg)
{
    int ret = 0;
    char *name = NULL;
    unsigned int len = 0;
    PqPair *q;
    PqPair *t;
    char *rbuf;
    char *wbuf;
    int rc;

    if (owner == NULL || (t = owner->q) == NULL) {
        ret = 4;
    } else {
        q = t;
        ret = sQueue_SplitName(*q->name, arg, &name, 0, 0, 2);
        if (ret != 0) {
            return 4;
        }
        rbuf = NULL;
        wbuf = NULL;
        if (sQueue_OpenPair(q, name) != 0) {
            ret = 7;
        } else {
            register void *rq __asm__("r8") = q->rq;

            if (starRec_PAL_PosixQueuesSend(rq, 2, requestConnection, StarRec_PAL_strlen(requestConnection)) != 0) {
                ret = 7;
            } else if (starRec_PAL_PosixQueuesReceive(q->wq, &len, q->rbuf, q->maxsize) != 0) {
                ret = 7;
            } else if (len > 2 && StarRec_PAL_strcmp(q->rbuf, closeConnection) == 0) {
                ret = 1;
            }
            if (starRec_PAL_PosixQueuesClose(&q->wq) != 0) {
                ret = 7;
            } else {
                q->wq = NULL;
            }
            if (starRec_PAL_PosixQueuesClose(&q->rq) != 0) {
                ret = 7;
            } else {
                q->rq = NULL;
            }
            if (q->wname != NULL) {
                internStarRec_PAL_free(q->wname);
                q->wname = NULL;
            }
            if (q->rname != NULL) {
                internStarRec_PAL_free(q->rname);
                q->rname = NULL;
            }
            if (q->rbuf != NULL) {
                rbuf = q->rbuf;
            }
            if (q->wbuf != NULL) {
                wbuf = q->wbuf;
            }
            if (ret != 0) {
                return ret;
            }
            rc = sQueue_OpenPair(q, rbuf);
            if (rbuf != NULL) {
                internStarRec_PAL_free(rbuf);
            }
            if (wbuf != NULL) {
                internStarRec_PAL_free(wbuf);
            }
            if (rc != 0) {
                ret = 7;
            }
        }
    }
    return ret;
}
