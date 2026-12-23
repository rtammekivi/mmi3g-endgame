#include "scp.h"

struct HostAgent;

typedef struct HaMem {
    int (*alloc)(struct HaMem *m, int size, char **out);
    int (*free)(struct HaMem *m, char *p);
    int (*send)(struct HaMem *m, struct HostAgent *agent, char *msg, int timeout);
} HaMem;

typedef struct HaData {
    HaMem *mem;
    void *parser;
    int a8[6];
    StarRec_PAL_Mutex mutex;
    int a36[7];
    int overflow;
} HaData;

typedef struct HostAgent {
    void *fn[4];
    HaData *data;
} HostAgent;

int GCFDecollator_ReadGCFMsg(void *dec, char *buf, int *len);
int sHostAgent_SendMsg(HostAgent *o, char *text) __asm__("FUN_0001644c");
int sHostAgent_DataReceived(void *dec, HostAgent *agent) __asm__("FUN_00016c98");
extern const char *kMsgTooLong __asm__("d_00059c44") __attribute__((visibility("hidden")));

int sHostAgent_DataReceived(void *dec, HostAgent *agent)
{
    int stop = 0;
    char *buf = NULL;
    int len = 0;
    int rc;
    HaData *d;
    HaData *t;
    char *text;

    if (dec == NULL) {
    } else if (agent == NULL) {
    } else if ((t = agent->data) == NULL) {
    } else {
        d = t;
        do {
            len = 0;
            rc = GCFDecollator_ReadGCFMsg(dec, buf, &len);
            if (rc == 0) {
                if (d->mem->alloc(d->mem, len, &buf) != 0) {
                    stop = 1;
                } else if (GCFDecollator_ReadGCFMsg(dec, buf, &len) != 0) {
                    stop = 1;
                } else if (StarRec_PAL_MutexWait(d->mutex) != 0) {
                    stop = 1;
                } else {
                    if (d->overflow == 0) {
                        if (d->mem->send(d->mem, agent, buf, 256) != 0) {
                            stop = 1;
                        }
                    } else {
                        text = NULL;
                        if (d->mem->alloc(d->mem, StarRec_PAL_strlen(kMsgTooLong) + 1, &text) != 0) {
                            stop = 1;
                        } else {
                            StarRec_PAL_strcpy(text, kMsgTooLong);
                            if (sHostAgent_SendMsg(agent, text) != 0) {
                                d->mem->free(d->mem, text);
                                stop = 1;
                            } else {
                                d->overflow = 0;
                                if (d->mem->free(d->mem, buf) != 0) {
                                    stop = 1;
                                }
                            }
                        }
                    }
                    if (StarRec_PAL_MutexSignal(d->mutex) != 0) {
                        stop = 1;
                    }
                }
            }
        } while (rc == 0 && stop != 1);
    }
    return 0;
}
