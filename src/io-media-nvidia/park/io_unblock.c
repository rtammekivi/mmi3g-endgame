/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c MsgError=0x08045564 iofunc_notify_remove=0x080457ec iofunc_notify=0x080456f0 */
struct reader;

struct blk {
    struct blk *next;
    struct reader *used;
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
    char pad1[0x40 - 0x3c];
    struct notify notify[3];
};

struct ctp {
    int rcvid;
};

extern const char msg_eintr[] __asm__("s_082a1068");
extern const char msg_ebadf[] __asm__("s_082a108c");

int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int MsgError(int rcvid, int err);
void iofunc_notify_remove(struct ctp *ctp, struct notify *nop);
int iofunc_notify(struct ctp *ctp, void *msg, struct notify *nop, int trig, const int *counts, int *armed);
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");
void blk_queue_trim(void *q) __asm__("FUN_0807ad40");

int io_unblock(struct ctp *ctp, void *msg, struct reader *ocb) __asm__("FUN_0807b2e0");

int io_unblock(struct ctp *ctp, void *msg, struct reader *ocb)
{
    int r = 0x80000000;
    struct reader *rd;
    struct blk *b;
    struct mm_attr *a;
    struct reader **head;
    struct reader *first;
    struct reader **prev;
    struct reader *next;

    if (ocb->attr->cls->flags & 1) {
        a = ocb->attr;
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
