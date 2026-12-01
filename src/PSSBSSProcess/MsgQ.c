/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Lock {
    char pad0[8];
    void **mutex;
};

struct MsgQ {
    struct MsgQ *self;
    char *buf;
    unsigned size;
    unsigned count;
    int f10;
    struct Lock lock;
    unsigned head;
    unsigned used;
    unsigned peak;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
int Lock_Init(struct Lock *lock) __asm__("FUN_08104ea0");
int Lock_DeInit(struct Lock *lock) __asm__("FUN_08104ee8");
int Lock_Wait(struct Lock *lock) __asm__("FUN_08104f2c");
int Lock_Signal(struct Lock *lock) __asm__("FUN_08104f5c");

int MsgQ_Init(struct MsgQ *q, unsigned count, unsigned size, void *buf) __asm__("FUN_08159474");
int MsgQ_DeInit(struct MsgQ *q) __asm__("FUN_081594e0");
int MsgQ_Put(struct MsgQ *q, const void *msg) __asm__("FUN_08159514");
int MsgQ_Get(struct MsgQ *q, void *msg) __asm__("FUN_081595b4");
int MsgQ_Peek(struct MsgQ *q, unsigned idx, void **msg) __asm__("FUN_08159640");

int MsgQ_Init(struct MsgQ *q, unsigned count, unsigned size, void *buf)
{
    int ret = 0;

    if (q == 0 || q == q->self)
        ret = -9999;
    else if (buf == 0)
        ret = -9998;
    else {
        StarRec_PAL_memset(q, 0, sizeof *q);
        Lock_Init(&q->lock);
        q->count = count;
        q->size = size;
        q->buf = buf;
        q->self = q;
    }
    return ret;
}

int MsgQ_DeInit(struct MsgQ *q)
{
    int ret = 0;

    if (q == 0 || q != q->self)
        ret = -9999;
    else {
        q->self = 0;
        Lock_DeInit(&q->lock);
    }
    return ret;
}

int MsgQ_Put(struct MsgQ *q, const void *msg)
{
    int ret = 0;

    if (q == 0 || q != q->self)
        ret = -9999;
    else if (msg == 0)
        ret = -9998;
    else {
        Lock_Wait(&q->lock);
        if (q->used >= q->count)
            ret = -10;
        else {
            StarRec_PAL_memcpy(q->buf + ((q->head + q->used) % q->count) * q->size, msg, q->size);
            if (q->peak < ++q->used)
                q->peak = q->used;
        }
        Lock_Signal(&q->lock);
    }
    return ret;
}

int MsgQ_Get(struct MsgQ *q, void *msg)
{
    int ret = 0;

    if (q != 0 && q == q->self) {
        Lock_Wait(&q->lock);
        if (q->used != 0) {
            if (msg != 0)
                StarRec_PAL_memcpy(msg, q->buf + q->head * q->size, q->size);
            q->head = (q->head + 1) % q->count;
            ret = q->used--;
        }
        Lock_Signal(&q->lock);
    }
    return ret;
}

int MsgQ_Peek(struct MsgQ *q, unsigned idx, void **msg)
{
    int ret = 0;
    unsigned pos;

    if (q == 0 || q != q->self)
        ret = -9999;
    else {
        Lock_Wait(&q->lock);
        if (idx >= q->used) {
            *msg = 0;
            ret = -9997;
        } else {
            register unsigned s __asm__ ("r7") = q->head + idx;
            register unsigned n __asm__ ("r2") = q->count;

            pos = s % n;
            if (msg != 0)
                *msg = q->buf + pos * q->size;
        }
        Lock_Signal(&q->lock);
    }
    return ret;
}
