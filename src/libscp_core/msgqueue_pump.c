#include "scp.h"

typedef struct PumpSink {
    int fn[5];
    int (*write)(struct PumpSink *s, const char *text, int len);
} PumpSink;

typedef struct PumpPool {
    int fn0;
    int (*release)(struct PumpPool *p, char *text);
} PumpPool;

typedef struct PumpState {
    PumpPool *pool;
    int a4;
    PumpSink *sink;
    int a12[7];
    MsgQueue *queue;
} PumpState;

typedef struct PumpOwner {
    int a[4];
    PumpState *state;
} PumpOwner;

int MsgQueue_ReceiveMsg(MsgQueue *q, void **msg);
int sMsgQueue_Pump(PumpOwner *o) __asm__("FUN_00016bac");

int sMsgQueue_Pump(PumpOwner *o)
{
    int err = 0;
    char *msg = NULL;
    int done = 0;
    PumpState *s;
    char *text;

    if (o == NULL) {
    } else if (o->state == NULL) {
    } else {
        s = o->state;
        do {
            if (MsgQueue_ReceiveMsg(s->queue, (void **)&msg) == 0) {
                text = msg;
                if (text == NULL) {
                    done = 1;
                } else {
                    if (s->sink->write(s->sink, text, StarRec_PAL_strlen(text)) != 0) {
                        err = 4;
                    }
                    if (s->pool->release(s->pool, msg) != 0) {
                        err = 4;
                    }
                }
            }
        } while (err == 0 && done != 1);
    }
    return 0;
}
