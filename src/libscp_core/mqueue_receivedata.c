#include "scp.h"

typedef struct MqRdSub {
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
} MqRdSub;

typedef struct MqRdObj {
    int a[7];
    MqRdSub *sub;
} MqRdObj;

extern const char closeConnection[] __attribute__((visibility("hidden")));

int starRec_PAL_PosixQueuesReceive(void *q, unsigned int *kind, unsigned char *buf, unsigned int size);
int StarRec_PAL_strcmp(const char *a, const char *b);
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n);
int sMQueue_ReceiveData(MqRdObj *o, unsigned char *dst, unsigned int max, unsigned int *out) __asm__("FUN_0003a17c");

int sMQueue_ReceiveData(MqRdObj *o, unsigned char *dst, unsigned int max, unsigned int *out)
{
    unsigned int pos = 0;
    int ret = 0;
    unsigned int kind = 0;
    MqRdSub *s;
    MqRdSub *t;

    if (o == NULL || o->sub == NULL || (t = o->sub)->a12 == 0 || (t->buf == NULL || dst == NULL) || out == NULL ||
        t->mutex == NULL) {
        if (out != NULL) {
            *out = 0;
        }
        ret = 4;
    } else {
        s = t;
        if (StarRec_PAL_MutexWait(s->mutex) != 0) {
            ret = 7;
            *out = 0;
        } else {
            if (max < s->value) {
                *out = 0;
                ret = 4;
            }
            while (s->value > pos && ret == 0) {
                if (starRec_PAL_PosixQueuesReceive(s->handle, &kind, s->buf, s->size) != 0) {
                    *out = 0;
                    ret = 7;
                } else if (kind > 2) {
                    if (StarRec_PAL_strcmp((const char *)s->buf, closeConnection) == 0) {
                        ret = 9;
                        *out = 0;
                    }
                } else {
                    if (max - pos < s->size) {
                        StarRec_PAL_memcpy(dst + pos, s->buf, max - pos);
                    } else {
                        StarRec_PAL_memcpy(dst + pos, s->buf, s->size);
                    }
                    pos += s->size;
                }
            }
            if (StarRec_PAL_MutexSignal(s->mutex) != 0) {
                *out = 0;
                ret = 7;
            }
        }
        if (ret == 0) {
            *out = s->value;
        } else {
            *out = 0;
        }
        s->value = 0;
    }
    return ret;
}
