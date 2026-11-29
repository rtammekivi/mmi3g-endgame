/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c MsgError=0x08045564 iofunc_notify_remove=0x080457ec iofunc_notify=0x080456f0 __get_errno_ptr=0x08045684 MsgReply_r=0x08045498 MsgReplyv_r=0x08045720 iofunc_notify_trigger=0x08045318 memcpy=0x0804524c free=0x08045e64 */
struct reader;

struct blk {
    struct blk *next;
    struct reader *used;
    unsigned len;
    char data[1];
};

struct mm_class {
    unsigned short size;
    unsigned char x2;
    unsigned char flags;
};

struct mm_attr {
    char pad[0x4c];
    unsigned mode;
    char pad1[0x6c - 0x50];
    const struct mm_class *cls;
    char pad2[0x78 - 0x70];
    char mutex[8];
    char pad3[0x84 - 0x80];
    struct reader *readers;
};

struct notify {
    int cnt;
    void *list;
};

struct reader {
    struct mm_attr *attr;
    char pad[0x28 - 4];
    struct reader **prev;
    struct reader *next;
    int rcvid;
    struct blk *blk;
    unsigned short off;
    unsigned short state;
    unsigned nbytes;
    struct notify notify[3];
};

struct evq {
    char mutex[8];
    struct reader *waiting;
    struct reader *readers;
    struct blk *cur;
    struct blk *head;
    int count;
    int hold;
    struct blk *tail;
    unsigned tail_len;
};

struct ev_hdr {
    unsigned len;
    int type;
};

struct iov {
    const void *base;
    unsigned len;
};

struct ctp {
    int rcvid;
};

extern const char msg_eintr[] __asm__("s_082a1068");
extern const char msg_ebadf[] __asm__("s_082a108c");
extern const char msg_nomem[] __asm__("s_082a10b0");
extern const char msg_held[] __asm__("s_082a10e8");

int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int MsgError(int rcvid, int err);
void iofunc_notify_remove(struct ctp *ctp, struct notify *nop);
int iofunc_notify(struct ctp *ctp, void *msg, struct notify *nop, int trig, const int *counts, int *armed);
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");
void blk_queue_trim(void *q) __asm__("FUN_0807ad40");
int *__get_errno_ptr(void);
int MsgReply_r(int rcvid, int status, const void *msg, int size);
int MsgReplyv_r(int rcvid, int status, const struct iov *iov, int parts);
void iofunc_notify_trigger(struct notify *nop, int cnt, int index);
void *memcpy(void *d, const void *s, unsigned n);
void free(void *p);
struct blk *blk_alloc(void) __asm__("FUN_0807ac00");
void blk_free(struct blk *b) __asm__("FUN_0807ac80");
void reply_failed(int rcvid, int err) __asm__("FUN_0807ad00");

int io_unblock(struct ctp *ctp, void *msg, struct reader *ocb) __asm__("FUN_0807b2e0");
void reader_init(struct reader *ocb, int ioflag) __asm__("FUN_0807b3a0");
void reader_close(struct reader *ocb) __asm__("FUN_0807b400");
int io_notify(struct ctp *ctp, void *msg, struct reader *ocb) __asm__("FUN_0807b4a0");
int io_lseek(struct ctp *ctp, void *msg, struct reader *ocb) __asm__("FUN_0807b540");
int event_post(struct evq *q, int type, const char *data, unsigned len) __asm__("FUN_0807b580");

int io_unblock(struct ctp *ctp, void *msg, struct reader *ocb)
{
    int r = 0x80000000;
    struct reader *rd;
    struct blk *b;
    struct mm_attr *a;
    struct mm_attr *t;
    struct reader **head;
    struct reader *first;
    struct reader **prev;
    struct reader *next;

    t = ocb->attr;
    if (!(t->cls->flags & 1))
        return r;
    {
        a = t;
        rd = ocb;
        pthread_mutex_lock(a->mutex);
        if (ctp->rcvid == rd->rcvid) {
            rd->rcvid = 0;
            prev = rd->prev;
            next = rd->next;
            if (next)
                next->prev = prev;
            *prev = next;
            if ((b = rd->blk) == 0) {
                head = &a->readers;
                first = *head;
            } else {
                head = &b->used;
                first = *head;
            }
            if (first)
                first->prev = &rd->next;
            *head = rd;
            rd->next = first;
            rd->prev = head;
            io_log(0, 5, msg_eintr, ctp->rcvid);
            r = 4;
        }
        pthread_mutex_unlock(a->mutex);
    }
    return r;
}

void reader_init(struct reader *ocb, int ioflag)
{
    struct reader **head;
    struct reader *first;

    ocb->notify[0].cnt = ocb->notify[1].cnt = ocb->notify[2].cnt = 0x7fffffff;
    ocb->notify[0].list = ocb->notify[1].list = ocb->notify[2].list = 0;
    if (ioflag & 1) {
        struct mm_attr *a = ocb->attr;

        head = &a->readers;
        if ((first = *head) != 0)
            first->prev = &ocb->next;
        *head = ocb;
        ocb->next = first;
        ocb->prev = head;
    } else
        ocb->state = 1;
}

void reader_close(struct reader *ocb)
{
    struct mm_attr *a = ocb->attr;
    int rcvid;
    struct reader **prev;
    struct reader *next;

    pthread_mutex_lock(a->mutex);
    if (!(ocb->state & 3)) {
        if ((rcvid = ocb->rcvid) != 0) {
            io_log(0, 5, msg_ebadf, rcvid);
            MsgError(rcvid, 9);
        }
        prev = ocb->prev;
        next = ocb->next;
        if (next)
            next->prev = prev;
        *prev = next;
        blk_queue_trim(a->mutex);
    }
    iofunc_notify_remove(0, ocb->notify);
    pthread_mutex_unlock(a->mutex);
}

int io_notify(struct ctp *ctp, void *msg, struct reader *ocb)
{
    struct mm_attr *t = ocb->attr;
    struct mm_attr *a;
    int r;

    if (!(t->cls->flags & 1))
        r = 0x80000001;
    else {
        a = t;
        pthread_mutex_lock(a->mutex);
        r = iofunc_notify(ctp, msg, ocb->notify, ocb->blk ? 0x30000000 : 0x20000000, 0, 0);
        pthread_mutex_unlock(a->mutex);
    }
    return r;
}

int io_lseek(struct ctp *ctp, void *msg, struct reader *ocb)
{
    if ((ocb->attr->mode & 0xf000) != 0x4000)
        return 89;
    return 0x80000001;
}

#define LIST_INSERT(h, r) do { struct reader **hp = (h); struct reader *f; if ((f = *hp) != 0) f->prev = &(r)->next; *hp = (r); (r)->next = f; (r)->prev = hp; } while (0)

int event_post(struct evq *q, int type, const char *data, unsigned len)
{
    struct iov iov[2];
    struct ev_hdr hdr;
    struct reader *held;
    unsigned hdrlen;
    unsigned need;
    struct blk *spare;
    int err;
    unsigned space;
    struct blk *b;
    struct blk *n;
    struct blk *end;
    struct blk *t;
    struct reader *rd;
    struct reader *next;
    struct reader **head;
    struct reader **prev;
    struct reader *first;
    struct reader *last;
    struct reader *n2;
    struct reader *u;
    struct ev_hdr *h;
    char *dst;
    int rcvid;
    int r;

    if (len > 0x1000) {
        *__get_errno_ptr() = 22;
        return -1;
    }
    hdrlen = len + 8;
    pthread_mutex_lock(q->mutex);
    held = q->readers;
    q->readers = 0;
    if (!q->hold && (rd = q->waiting) != 0) {
        hdr.type = type;
        hdr.len = hdrlen;
        iov[0].base = &hdr;
        iov[0].len = 8;
        iov[1].base = data;
        iov[1].len = len;
        do {
            next = rd->next;
            rcvid = rd->rcvid;
            rd->rcvid = 0;
            prev = rd->prev;
            n2 = rd->next;
            if (n2)
                n2->prev = prev;
            *prev = n2;
            if (rd->nbytes >= hdrlen) {
                if ((r = MsgReplyv_r(rcvid, hdrlen, iov, 2)) != 0) {
                    reply_failed(rcvid, r);
                    LIST_INSERT(&held, rd);
                } else
                    LIST_INSERT(&q->readers, rd);
            } else {
                if ((r = MsgReply_r(rcvid, 4, &hdr, 4)) != 0)
                    reply_failed(rcvid, r);
                LIST_INSERT(&held, rd);
            }
            rd = next;
        } while (rd);
    }
    if (held || q->cur || q->waiting) {
        spare = 0;
        if ((b = q->cur) == 0 || (space = 0x1000 - b->len) <= 7)
            space = 0;
        need = (hdrlen + 7) & ~7;
        while (space < need) {
            err = 1234;
            if (q->count != 16) {
                if ((b = blk_alloc()) == 0) {
                    io_log(0, 2, msg_nomem, type);
                    err = 12;
                } else {
                    q->count++;
                    space += 0x1000;
                }
            } else {
                b = q->head;
                if (b == q->tail) {
                    io_log(0, 2, msg_held);
                    b = 0;
                    err = 79;
                } else {
                    if ((n = b->next) == 0)
                        space = 0x10000;
                    else {
                        space += 0x1000;
                        if ((end = q->tail) == 0) {
                            end = q->cur;
                            if (end->len > 0x1000 - 8)
                                end = 0;
                        }
                        while (n != end && !n->used) {
                            t = n;
                            q->count--;
                            n = n->next;
                            blk_free(t);
                        }
                        if (n)
                            goto keep;
                    }
                    q->cur = n;
                keep:
                    q->head = n;
                    {
                        struct reader *v;

                        for (v = b->used; v; v = v->next) {
                            v->state |= 2;
                            v->blk = 0;
                        }
                    }
                }
            }
            if (!b) {
                while ((b = spare) != 0) {
                    q->count--;
                    spare = spare->next;
                    free(b);
                }
                if (held) {
                    struct reader *w;

                    head = &q->readers;
                    for (w = q->readers; w; w = w->next)
                        head = &w->next;
                    *head = held;
                    held->prev = head;
                }
                pthread_mutex_unlock(q->mutex);
                *__get_errno_ptr() = err;
                return -1;
            }
            b->len = 0;
            b->used = 0;
            b->next = spare;
            spare = b;
        }
        if ((b = q->cur) == 0 || b->len > 0x1000 - 8) {
            if (!b)
                q->head = spare;
            else
                b->next = spare;
            b = spare;
            q->cur = b;
            spare = b->next;
            b->next = 0;
        }
        if (q->hold && !q->tail) {
            u = q->waiting;
            q->tail = b;
            q->tail_len = b->len;
            for (; u; u = u->next) {
                u->blk = b;
                u->off = b->len;
            }
        }
        if (held) {
            first = b->used;
            held->prev = &b->used;
            b->used = held;
            do {
                iofunc_notify_trigger(held->notify, 1, 0);
                held->blk = b;
                held->off = b->len;
                last = held;
            } while ((held = last->next) != 0);
            if (first) {
                last->next = first;
                first->prev = &last->next;
            }
        }
        h = (struct ev_hdr *)(b->data + b->len);
        h->type = type;
        h->len = hdrlen;
        b->len += 8;
        space = 0x1000 - b->len;
        dst = (char *)(h + 1);
        if (len > space) {
            do {
                memcpy(dst, data, space);
                data += space;
                len -= space;
                space = 0x1000;
                b->len = space;
                q->cur = spare;
                b->next = spare;
                b = spare;
                spare = b->next;
                b->next = 0;
                dst = b->data;
            } while (len > space);
        }
        memcpy(dst, data, len);
        b->len += (len + 7) & ~7;
    }
    pthread_mutex_unlock(q->mutex);
    return 0;
}
