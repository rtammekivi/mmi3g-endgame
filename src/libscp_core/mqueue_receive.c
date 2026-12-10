#include "scp.h"

typedef struct MqRxSub {
    int a0[2];
    void *handle;
    int a12;
    int a16[2];
    unsigned int value;
    unsigned char *buf;
    int a32;
    unsigned int size;
    int a40[4];
    StarRec_PAL_Mutex mutex;
} MqRxSub;

typedef struct MqRxObj {
    int a[7];
    MqRxSub *sub;
} MqRxObj;

extern const char closeConnection[] __attribute__((visibility("hidden")));

int starRec_PAL_PosixQueuesReceive(void *q, unsigned int *kind, unsigned char *buf, unsigned int size);
int StarRec_PAL_strcmp(const char *a, const char *b);
int sMQueue_Receive(MqRxObj *o, unsigned int *out) __asm__("FUN_0003a098");

int sMQueue_Receive(MqRxObj *o, unsigned int *out)
{
    int ret = 0;
    unsigned int kind = 0;
    unsigned int i = 0;
    unsigned char c;
    MqRxSub *s;
    MqRxSub *t;

    if (o == NULL) {
        ret = 4;
    } else if ((t = o->sub) == NULL) {
        ret = 4;
    } else if (t->a12 == 0) {
        ret = 4;
    } else if (t->buf == NULL || out == NULL) {
        ret = 4;
    } else {
        s = t;
        *out = 0;
        if (StarRec_PAL_MutexWait(s->mutex) != 0) {
            ret = 7;
        } else {
            if (starRec_PAL_PosixQueuesReceive(s->handle, &kind, s->buf, s->size) != 0) {
                ret = 7;
            } else if (kind > 2) {
                ret = 9;
                if (StarRec_PAL_strcmp((const char *)s->buf, closeConnection) != 0) {
                    ret = 7;
                }
            } else {
                if (s->buf[10] != ':') {
                    ret = 7;
                }
                for (i = 0; i < 10; i++) {
                    c = s->buf[i];
                    *out = *out * 10 + c;
                }
                s->value = *out;
            }
            if (StarRec_PAL_MutexSignal(s->mutex) != 0) {
                ret = 7;
            }
        }
    }
    return ret;
}
