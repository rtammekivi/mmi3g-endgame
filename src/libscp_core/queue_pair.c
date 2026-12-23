#include "scp.h"

typedef struct CloseOwner {
    int a[15];
    StarRec_PAL_Mutex mutex;
} CloseOwner;

typedef struct PqPair {
    int state;
    int a4;
    void *wq;
    void *rq;
    char *wname;
    char *rname;
    int a24;
    void *rbuf;
    void *wbuf;
    unsigned int maxsize;
} PqPair;

int starRec_PAL_PosixQueuesOpen(void **q, const char *name, int mode);

extern const char posixQueueWrite[] __attribute__((visibility("hidden")));
extern const char posixQueueRead[] __attribute__((visibility("hidden")));
const char closeConnection[] __attribute__((visibility("hidden"))) = "CLOSE_CONNECTION";

int starRec_PAL_PosixQueuesGetMaxMessageSize(void *q, unsigned int *size);
int starRec_PAL_PosixQueuesSend(void *q, int prio, const char *data, unsigned int len);
int sQueue_SendClose(CloseOwner *o, void *q) __asm__("FUN_000398f0");
int sQueue_OpenPair(PqPair *p, const char *name) __asm__("FUN_000399ac");

int sQueue_SendClose(CloseOwner *o, void *q)
{
    int ret = 0;
    unsigned int max = 0;

    if (o == NULL || o->mutex == 0 || q == NULL) {
        return 7;
    }
    ret = starRec_PAL_PosixQueuesGetMaxMessageSize(q, &max);
    if (ret == 0) {
        if (StarRec_PAL_MutexWait(o->mutex) != 0) {
            ret = 7;
        }
        if (max >= StarRec_PAL_strlen(closeConnection) + 1) {
            ret = starRec_PAL_PosixQueuesSend(q, 4, closeConnection, StarRec_PAL_strlen(closeConnection) + 1);
        }
        if (StarRec_PAL_MutexSignal(o->mutex) != 0) {
            ret = 7;
        }
    }
    return ret;
}

int sQueue_OpenPair(PqPair *p, const char *name)
{
    int ret = 4;
    __asm__ ("" : "+r" (ret));
    int len;
    char *t;

    len = StarRec_PAL_strlen(name);
    len += StarRec_PAL_strlen(posixQueueRead);
    len++;
    if (p != NULL) {
        ret = 5;
        t = internStarRec_PAL_calloc(1, len);
        p->rname = t;
        if (t != NULL) {
            StarRec_PAL_strcpy(t, name);
            StarRec_PAL_strcat(p->rname, posixQueueRead);
            p->state = 2;
            ret = starRec_PAL_PosixQueuesOpen(&p->rq, p->rname, 1);
            if (ret == 0) {
                ret = 5;
                len = StarRec_PAL_strlen(name) + StarRec_PAL_strlen(posixQueueWrite) + 1;
                t = internStarRec_PAL_calloc(1, len);
                p->wname = t;
                if (t != NULL) {
                    StarRec_PAL_strcpy(t, name);
                    StarRec_PAL_strcat(p->wname, posixQueueWrite);
                    ret = starRec_PAL_PosixQueuesOpen(&p->wq, p->wname, 0);
                }
                if (ret == 0 && (ret = starRec_PAL_PosixQueuesGetMaxMessageSize(p->wq, &p->maxsize)) == 0) {
                    p->rbuf = internStarRec_PAL_calloc(1, p->maxsize);
                    if (p->rbuf == NULL) {
                        ret = 5;
                    }
                    p->wbuf = internStarRec_PAL_calloc(1, p->maxsize);
                    if (p->wbuf == NULL) {
                        ret = 5;
                    }
                }
            }
        }
        if (ret != 0) {
            if (p->wname != NULL) {
                internStarRec_PAL_free(p->wname);
                p->wname = NULL;
            }
            if (p->rname != NULL) {
                internStarRec_PAL_free(p->rname);
                p->rname = NULL;
            }
            if (p->rbuf != NULL) {
                internStarRec_PAL_free(p->rbuf);
                p->rbuf = NULL;
            }
            if (p->wbuf != NULL) {
                internStarRec_PAL_free(p->wbuf);
                p->wbuf = NULL;
            }
        }
    }
    return ret;
}
