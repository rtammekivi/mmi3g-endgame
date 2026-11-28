/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaRm_ringEntry {
    char *data;
    unsigned int len;
    unsigned int pos;
    void (*cb)(void *arg, void *data);
    void *arg;
};

struct MediaRm_format {
    int f0;
    unsigned int channels;
    unsigned int f8;
    int fc;
};

struct MediaRm_ring {
    int f0;
    void *mutex;
    struct MediaRm_format fmt;
    unsigned int size;
    int f1c;
    int f20;
    int f24;
    unsigned int head;
    unsigned int tail;
    struct MediaRm_ringEntry *current;
    void (*notify)(void *arg);
    void *notifyArg;
    struct MediaRm_ringEntry *buf;
    int flushing;
};

int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int StarRec_PAL_MutexInit(void **mutex) __asm__("FUN_08048380");
int StarRec_PAL_MutexDeInit(void **mutex) __asm__("FUN_08046924");
int StarRec_PAL_SemaInit(void *sema, int value) __asm__("FUN_08047120");
int StarRec_PAL_SemaDeInit(void *sema) __asm__("FUN_080480a8");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int n) __asm__("FUN_08048e38");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");

extern struct MediaRm_ring *MediaRm_rings[] __asm__("d_083e929c");

int MediaRm_RingDecodeFormat(unsigned int id, struct MediaRm_format *fmt) __asm__("FUN_0822f65c");
int MediaRm_RingPeek(struct MediaRm_ring *r, struct MediaRm_ringEntry **out) __asm__("FUN_0822f6c4");
int MediaRm_RingAdvance(struct MediaRm_ring *r) __asm__("FUN_0822f6fc");
int MediaRm_RingOpen(struct MediaRm_ring **out, unsigned int id, int f20, int count, int f1c) __asm__("FUN_0822f748");
int MediaRm_RingCreate(struct MediaRm_ring **out, int idx, void (*notify)(void *arg), void *notifyArg) __asm__("FUN_0822f804");
int MediaRm_RingPush(struct MediaRm_ring *r, char *data, unsigned int len, void (*cb)(void *arg, void *data), void *arg) __asm__("FUN_0822f8b4");
int MediaRm_RingRead(struct MediaRm_ring *r, char **data, unsigned int max, unsigned int *got) __asm__("FUN_0822f998");
int MediaRm_RingRelease(struct MediaRm_ring *r) __asm__("FUN_0822fa60");
int MediaRm_RingFlush(struct MediaRm_ring *r) __asm__("FUN_0822fac8");
int MediaRm_RingClose(struct MediaRm_ring **pr) __asm__("FUN_0822fb54");
int MediaRm_RingDestroy(struct MediaRm_ring **pr) __asm__("FUN_0822fbb4");
int MediaRm_RingGetInfo(struct MediaRm_ring *r, int *f24, int *f20) __asm__("FUN_0822fc20");

int MediaRm_RingDecodeFormat(unsigned int id, struct MediaRm_format *fmt)
{
    int ret = 0;

    if (fmt == 0)
        ret = -1;
    else {
        if ((id & 0xf) == 0)
            fmt->f0 = 0;
        else
            ret = -1;
        if (ret == 0) {
            fmt->channels = (id & 0xf0) >> 4;
            fmt->f8 = (id >> 8) & 0xf;
            switch (id & 0xf000) {
            case 0:
                fmt->fc = 0;
                break;
            case 0x1000:
                fmt->fc = 1;
                break;
            default:
                ret = -1;
            }
        }
    }
    return ret;
}

int MediaRm_RingPeek(struct MediaRm_ring *r, struct MediaRm_ringEntry **out)
{
    int ret = 0;

    if (r == 0)
        ret = 1;
    else if (out == 0)
        ret = 1;
    else if (r->tail == r->head || r->buf == 0)
        ret = 2;
    else
        *out = &r->buf[r->tail];
    return ret;
}

int MediaRm_RingAdvance(struct MediaRm_ring *r)
{
    int ret = 0;

    if (r == 0)
        ret = 1;
    else if (r->tail == r->head || r->buf == 0)
        ret = 2;
    else
        r->tail = (r->tail + 1) % r->size;
    return ret;
}

int MediaRm_RingOpen(struct MediaRm_ring **out, unsigned int id, int f20, int count, int f1c)
{
    int ret = 0;
    struct MediaRm_format fmt;
    struct MediaRm_ring **slot;
    struct MediaRm_ring *r;
    struct MediaRm_ringEntry *buf;

    if (out == 0)
        ret = 1;
    else if ((id & 0xffff0000) != 0)
        ret = 3;
    else if (f20 == 0)
        ret = 4;
    else if (count == 0)
        ret = 5;
    else if (MediaRm_RingDecodeFormat(id, &fmt) != 0)
        ret = 3;
    else if (*(slot = &MediaRm_rings[fmt.channels]) == 0)
        ret = 3;
    else {
        count++;
        *out = 0;
        r = *slot;
        buf = internStarRec_PAL_calloc(count, sizeof(struct MediaRm_ringEntry));
        if (buf == 0)
            ret = 2;
        else {
            r->buf = buf;
            r->size = count;
            r->f1c = f1c;
            r->f20 = f20;
            r->tail = 0;
            r->head = 0;
            r->current = 0;
            StarRec_PAL_memcpy(&r->fmt, &fmt, sizeof(fmt));
            *out = r;
            r->f24 = 1;
        }
    }
    return ret;
}

int MediaRm_RingCreate(struct MediaRm_ring **out, int idx, void (*notify)(void *arg), void *notifyArg)
{
    int ret = 0;
    struct MediaRm_ring *r;
    struct MediaRm_ring **slot;

    if (out == 0)
        ret = 1;
    else {
        slot = &MediaRm_rings[idx];
        if (*slot != 0)
            ret = 3;
        else {
            *out = 0;
            r = internStarRec_PAL_calloc(1, sizeof(*r));
            if (r == 0 || StarRec_PAL_SemaInit(r, 0) != 0 || StarRec_PAL_MutexInit(&r->mutex) != 0)
                ret = 2;
            else {
                r->size = 0;
                r->f1c = 0;
                r->f20 = 0;
                r->tail = 0;
                r->head = 0;
                r->current = 0;
                r->buf = 0;
                r->f24 = 0;
                r->notify = notify;
                r->notifyArg = notifyArg;
                StarRec_PAL_memset(&r->fmt, 0, sizeof(r->fmt));
                *slot = r;
                *out = r;
            }
        }
    }
    return ret;
}

int MediaRm_RingPush(struct MediaRm_ring *r, char *data, unsigned int len, void (*cb)(void *arg, void *data), void *arg)
{
    int ret = 0;
    register int rc asm ("r10");
    struct MediaRm_ringEntry e;
    unsigned int head, next;

    if (r == 0)
        ret = 1;
    else if (data == 0)
        ret = 1;
    else if (cb == 0)
        ret = 1;
    else if (len == 0)
        ret = 8;
    else if (StarRec_PAL_MutexWait(r->mutex) != 0)
        ret = 2;
    else {
        head = r->head;
        e.pos = ret;
        next = head + 1;
        next %= r->size;
        e.len = len;
        e.data = data;
        e.cb = cb;
        e.arg = arg;
        rc = 0;
        if (next == r->tail)
            rc = 12;
        else {
            StarRec_PAL_memcpy(&r->buf[head], &e, sizeof(e));
            r->head = next;
        }
        ret = rc;
        if (StarRec_PAL_MutexSignal(r->mutex) != 0)
            ret = 2;
        if (r->notify != 0)
            r->notify(r->notifyArg);
    }
    if (ret != 0 && cb != 0)
        cb(arg, data);
    return ret;
}

int MediaRm_RingRead(struct MediaRm_ring *r, char **data, unsigned int max, unsigned int *got)
{
    int ret = 0;
    struct MediaRm_ringEntry *e = 0;
    struct MediaRm_ringEntry *cur;
    unsigned int pos;

    if (r == 0)
        ret = 1;
    else if (data == 0)
        ret = 1;
    else if (got == 0)
        ret = 1;
    else {
        cur = r->current;
        *got = 0;
        *data = 0;
        if (cur == 0) {
            ret = 2;
            if (StarRec_PAL_MutexWait(r->mutex) == 0) {
                ret = MediaRm_RingPeek(r, &e);
                if (ret != 0)
                    ret = 13;
                else
                    r->current = e;
            }
        } else if (StarRec_PAL_MutexWait(r->mutex) != 0)
            ret = 2;
        else
            e = r->current;
        if (e != 0) {
            if (max <= e->len - e->pos)
                *got = max;
            else
                *got = e->len - e->pos;
            pos = e->pos;
            *data = e->data + pos;
            e->pos = pos + *got;
        }
        if (StarRec_PAL_MutexSignal(r->mutex) != 0)
            ret = 2;
    }
    return ret;
}

int MediaRm_RingRelease(struct MediaRm_ring *r)
{
    int ret = 0;
    struct MediaRm_ringEntry *e;

    if (r == 0)
        ret = 1;
    else {
        e = r->current;
        if (e == 0)
            ret = 2;
        else if (e->pos == e->len) {
            e->cb(e->arg, e->data);
            if (StarRec_PAL_MutexWait(r->mutex) != 0)
                ret = 2;
            else {
                r->current = 0;
                ret = MediaRm_RingAdvance(r);
                if (StarRec_PAL_MutexSignal(r->mutex) != 0)
                    ret = 2;
            }
        }
    }
    return ret;
}

int MediaRm_RingFlush(struct MediaRm_ring *r)
{
    int ret = 0;
    struct MediaRm_ringEntry *e;

    if (r == 0)
        ret = 1;
    else if (StarRec_PAL_MutexWait(r->mutex) != 0)
        ret = 2;
    else {
        r->current = 0;
        while (r->head != r->tail) {
            ret = MediaRm_RingPeek(r, &e);
            if (ret == 0) {
                e->cb(e->arg, e->data);
                ret = MediaRm_RingAdvance(r);
            }
        }
        if (StarRec_PAL_MutexSignal(r->mutex) != 0)
            ret = 2;
        r->flushing = 1;
        if (r->notify != 0)
            r->notify(r->notifyArg);
        r->flushing = 0;
    }
    return ret;
}

int MediaRm_RingClose(struct MediaRm_ring **pr)
{
    int ret = 0;
    struct MediaRm_ring *r;

    if (pr == 0)
        ret = 1;
    else if (StarRec_PAL_MutexWait((*pr)->mutex) != 0)
        ret = 2;
    else {
        r = *pr;
        internStarRec_PAL_free(r->buf);
        r->buf = 0;
        r->size = 0;
        r->f20 = 0;
        r->f24 = 0;
        *pr = 0;
        if (StarRec_PAL_MutexSignal(r->mutex) != 0)
            ret = 2;
    }
    return ret;
}

int MediaRm_RingDestroy(struct MediaRm_ring **pr)
{
    int ret = 0;
    struct MediaRm_ring *r;
    unsigned int idx;

    if (pr == 0)
        ret = 1;
    else {
        r = *pr;
        idx = r->fmt.channels;
        if (StarRec_PAL_MutexDeInit(&r->mutex) != 0)
            ret = 2;
        else if (StarRec_PAL_SemaDeInit(r) != 0)
            ret = 2;
        else {
            internStarRec_PAL_free(r);
            *pr = 0;
            MediaRm_rings[idx] = 0;
        }
    }
    return ret;
}

int MediaRm_RingGetInfo(struct MediaRm_ring *r, int *f24, int *f20)
{
    int ret = 0;

    if (r == 0)
        ret = 1;
    else {
        *f24 = r->f24;
        *f20 = r->f20;
    }
    return ret;
}
