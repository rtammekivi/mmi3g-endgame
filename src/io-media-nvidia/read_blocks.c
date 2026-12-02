/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c free=0x08045e64 MsgReplyv_r=0x08045720 */
struct reader;

struct blk {
    struct blk *next;
    struct reader *used;
    unsigned len;
    char data[1];
};

struct reader {
    char pad[0x28];
    struct reader **prev;
    struct reader *next;
    char pad1[0x34 - 0x30];
    struct blk *blk;
    unsigned short off;
};

struct reader_queue {
    char pad[0xc];
    struct reader *first;
};

struct iov {
    void *base;
    unsigned len;
};

struct blk_pool {
    int avail;
    char mutex[8];
    struct blk *free;
};

struct blk_queue {
    char pad[0x10];
    struct blk *cur;
    struct blk *head;
    int count;
    int x1c;
    struct blk *tail;
};

extern char data_45a5[] __asm__("d_082c45a5");

#define pool (*(struct blk_pool *)(data_45a5 + 0x1d3))

extern const char msg_reply_failed[] __asm__("s_082a0fb0");

int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int MsgReplyv_r(int rcvid, int status, struct iov *iov, int parts);
void free(void *p);
void *xmalloc(unsigned n) __asm__("FUN_0807bb00");
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");

struct blk *blk_alloc(void) __asm__("FUN_0807ac00");
void blk_free(struct blk *b) __asm__("FUN_0807ac80");
void reply_failed(int rcvid, int err) __asm__("FUN_0807ad00");
void blk_queue_trim(struct blk_queue *q) __asm__("FUN_0807ad40");
void reader_reply(int rcvid, unsigned nbytes, struct reader *rd, struct reader_queue *q) __asm__("FUN_0807ada0");

struct blk *blk_alloc(void)
{
    struct blk *b;

    pthread_mutex_lock(pool.mutex);
    if ((b = pool.free) != 0) {
        pool.free = b->next;
        pool.avail++;
        pthread_mutex_unlock(pool.mutex);
    } else {
        pthread_mutex_unlock(pool.mutex);
        b = xmalloc(0x100c);
    }
    return b;
}

void blk_free(struct blk *b)
{
    pthread_mutex_lock(pool.mutex);
    if (pool.avail) {
        pool.avail--;
        b->next = pool.free;
        pool.free = b;
        pthread_mutex_unlock(pool.mutex);
    } else {
        pthread_mutex_unlock(pool.mutex);
        free(b);
    }
}

void reply_failed(int rcvid, int err)
{
    io_log(0, 2, msg_reply_failed, rcvid, err);
}

void blk_queue_trim(struct blk_queue *q)
{
    struct blk *b;
    struct blk *end = q->tail;

    while ((b = q->head) != end && b->used == 0) {
        q->count--;
        q->head = b->next;
        blk_free(b);
    }
    if (b == 0)
        q->cur = 0;
}

void reader_reply(int rcvid, unsigned nbytes, struct reader *rd, struct reader_queue *q)
{
    struct iov iovs[16];
    struct iov *iov = iovs;
    struct blk *b = rd->blk;
    unsigned off = rd->off;
    unsigned rem = b->len - off;
    unsigned *p = (unsigned *)(b->data + off);
    unsigned total = 0;
    unsigned size;
    unsigned len;
    struct reader **head;
    int r;

    iov->base = p;
    iov->len = 0;
    while (nbytes >= *p) {
        size = (*p + 7) & ~7;
        len = size;
        if (size > nbytes) {
            len = *p;
            nbytes = 0;
        } else
            nbytes -= size;
        total += len;
        while (size > rem) {
            iov->len += rem;
            size -= rem;
            len -= rem;
            b = b->next;
            rem = b->len;
            iov++;
            iov->base = b->data;
            iov->len = 0;
            off = 0;
        }
        iov->len += len;
        off += size;
        rem -= size;
        if (rem)
            p = (unsigned *)(b->data + off);
        else {
            b = b->next;
            if (b == 0)
                break;
            off = 0;
            p = (unsigned *)b->data;
            rem = b->len;
            iov++;
            iov->base = p;
            iov->len = 0;
        }
    }
    {
        struct reader **pv = rd->prev;
        struct reader *nx = rd->next;

        if (nx)
            nx->prev = pv;
        *pv = nx;
    }
    rd->blk = b;
    if (b == 0) {
        struct reader *f;
        head = &q->first;
        if ((f = q->first) != 0)
            f->prev = &rd->next;
        *head = rd;
        rd->next = f;
        rd->prev = head;
    } else {
        struct reader *f;
        if (nbytes > 3) {
            iov->len += 4;
            total += 4;
        }
        rd->off = off;
        head = &b->used;
        if ((f = b->used) != 0)
            f->prev = &rd->next;
        *head = rd;
        rd->next = f;
        rd->prev = head;
    }
    if (iov->len)
        iov++;
    r = MsgReplyv_r(rcvid, total, iovs, iov - iovs);
    if (r)
        reply_failed(rcvid, r);
}
