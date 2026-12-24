#include "scp.h"

typedef struct MqSdSub {
    int a0[3];
    void *handle;
    int a16[4];
    char *buf;
    unsigned int size;
    int a40[5];
    StarRec_PAL_Mutex mutex;
} MqSdSub;

typedef struct MqSdObj {
    int a[7];
    MqSdSub *sub;
} MqSdObj;

int starRec_PAL_PosixQueuesSend(void *q, int prio, const char *data, unsigned int len);
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n);
int sMQueue_SendData(MqSdObj *o, const char *data, unsigned int len, unsigned int *out) __asm__("FUN_00039e60");

int sMQueue_SendData(MqSdObj *o, const char *data, unsigned int len, unsigned int *out)
{
    char head[11];
    MqSdSub *t;
    unsigned int j;
    unsigned int c;
    unsigned int sent;
    unsigned int pos;
    unsigned int i = 0;
    int ret = 0;
    MqSdSub *s = NULL;
    unsigned int digits = 0;
    unsigned int n = len;

    head[10] = ':';
    if (o == NULL || o->sub == NULL || (t = o->sub)->handle == NULL || t->mutex == NULL ||
        (t->buf == NULL || data == NULL) || out == NULL) {
        if (out != NULL) {
            *out = 0;
        }
        ret = 4;
    } else {
        if (StarRec_PAL_MutexWait(t->mutex) != 0) {
            ret = 7;
        } else {
            s = o->sub;
            if (len != 0) {
                do {
                    n /= 10;
                    digits++;
                } while (n != 0);
            }
            if (digits > 10) {
                *out = 0;
                ret = 4;
            } else {
                n = len;
                for (; i < 10 - digits; i++) {
                    head[i] = 0;
                }
                for (j = 1; i < 10; i++, j++) {
                    c = n % 10;
                    n /= 10;
                    head[10 - j] = c;
                }
                if (s->size <= 10) {
                    *out = 0;
                    ret = 4;
                } else {
                    StarRec_PAL_memcpy(s->buf, head, 11);
                    if (starRec_PAL_PosixQueuesSend(s->handle, 2, s->buf, s->size) != 0) {
                        *out = 0;
                        ret = 7;
                    }
                }
            }
            if (StarRec_PAL_MutexSignal(s->mutex) != 0) {
                ret = 7;
            }
        }
    }
    if (ret == 0 && s != NULL) {
        if (data != NULL) {
            sent = 0;
            pos = 0;
            while (ret == 0 && len > sent) {
                if (len - sent <= s->size) {
                    StarRec_PAL_memcpy(s->buf, data + pos, len - sent);
                    sent = len;
                } else {
                    StarRec_PAL_memcpy(s->buf, data + pos, s->size);
                    pos += s->size;
                    sent += s->size;
                }
                if (starRec_PAL_PosixQueuesSend(s->handle, 2, s->buf, s->size) != 0) {
                    if (out != NULL) {
                        *out = 0;
                    }
                    ret = 7;
                }
            }
        }
    }
    if (ret != 0) {
        if (out != NULL) {
            *out = 0;
        }
    } else if (out != NULL) {
        *out = len;
    }
    return ret;
}
