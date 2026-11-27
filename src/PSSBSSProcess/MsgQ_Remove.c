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

void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
void *StarRec_PAL_memmove(void *d, const void *s, int n) __asm__("FUN_08049340");
int Lock_Wait(struct Lock *lock) __asm__("FUN_08104f2c");
int Lock_Signal(struct Lock *lock) __asm__("FUN_08104f5c");

int MsgQ_Remove(struct MsgQ *q, void *msg, unsigned idx) __asm__("FUN_081596cc");
int MsgQ_Count(struct MsgQ *q) __asm__("FUN_081597d8");

int MsgQ_Remove(struct MsgQ *q, void *msg, unsigned idx)
{
    int ret = 0;
    unsigned pos;
    unsigned next;
    unsigned i;

    if (q == 0 || q != q->self)
        ret = -9999;
    else {
        Lock_Wait(&q->lock);
        if (idx >= q->used)
            ret = -9997;
        else {
            pos = q->head + idx;
            pos %= q->count;
            if (msg != 0)
                StarRec_PAL_memcpy(msg, q->buf + pos * q->size, q->size);
            if (pos == q->head)
                q->head = (pos + 1) % q->count;
            else {
                next = pos;
                for (i = idx; i < q->used - 1; i++) {
                    next++;
                    next %= q->count;
                    StarRec_PAL_memmove(q->buf + pos * q->size, q->buf + next * q->size, q->size);
                    pos++;
                    pos %= q->count;
                }
            }
            q->used--;
        }
        Lock_Signal(&q->lock);
    }
    return ret;
}

int MsgQ_Count(struct MsgQ *q)
{
    int ret = 0;

    if (q != 0 && q == q->self)
        ret = q->used;
    return ret;
}
