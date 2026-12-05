/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c iofunc_read_verify=0x080459cc resmgr_msgwritev=0x08045780 __get_errno_ptr=0x08045684 iofunc_attr_unlock=0x080456d8 */
struct reader;

struct mm_class {
    unsigned short size;
    unsigned char x2;
    unsigned char flags;
};

struct blk;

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

struct mm_attr {
    void *mount;
    unsigned flags;
    char pad[0x28 - 8];
    long long nbytes;
    char pad1[0x4c - 0x30];
    unsigned mode;
    char pad2[0x60 - 0x50];
    int namelen;
    const char *name;
    char pad3[0x6c - 0x68];
    const struct mm_class *cls;
    struct mm_attr **children;
    char pad4[0x78 - 0x74];
    struct evq q;
};

struct reader {
    struct mm_attr *attr;
    int ioflag;
    long long offset;
    char pad[0x28 - 0x10];
    struct reader **prev;
    struct reader *next;
    int rcvid;
    struct blk *blk;
    unsigned short off;
    unsigned short state;
    unsigned nbytes;
};

struct read_msg {
    unsigned short type;
    unsigned short combine_len;
    unsigned nbytes;
    unsigned xtype;
};

struct ctp {
    int rcvid;
    char pad[0x48 - 4];
    int status;
};

struct iov {
    const void *base;
    unsigned len;
};

#define SETIOV(_iov, _addr, _len) ((_iov)->base = (void *)(_addr), (_iov)->len = (_len))

struct dirent_hdr {
    int d_ino;
    int d_ino_hi;
    int d_offset;
    int d_offset_hi;
    short d_reclen;
    short d_namelen;
    char d_name[1];
};

extern const char msg_write_failed[] __asm__("s_082a0fd8");
extern const char msg_busy[] __asm__("s_082a0fec");
extern const char msg_cancelled[] __asm__("s_082a1018");
extern const char msg_too_small[] __asm__("s_082a1040");

void *memset(void *s, int c, unsigned n);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int iofunc_read_verify(struct ctp *ctp, struct read_msg *msg, struct reader *ocb, int *nonblock);
int resmgr_msgwritev(struct ctp *ctp, struct iov *iov, int parts, int offset);
int *__get_errno_ptr(void);
int iofunc_attr_unlock(struct mm_attr *a);
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");
void blk_queue_trim(struct evq *q) __asm__("FUN_0807ad40");
void reader_reply(int rcvid, unsigned nbytes, struct reader *rd, struct evq *q) __asm__("FUN_0807ada0");

int io_read(struct ctp *ctp, struct read_msg *msg, struct reader *ocb) __asm__("FUN_0807af00");

int io_read(struct ctp *ctp, struct read_msg *msg, struct reader *ocb)
{
    int nonblock;
    int status;
    struct mm_attr *t;

    if (msg->xtype & 0xff)
        status = 89;
    else if ((status = iofunc_read_verify(ctp, msg, ocb, &nonblock)) == 0) {
        t = ocb->attr;
        if ((t->mode & 0xf000) == 0x4000) {
            struct mm_attr *a = t;
            struct dirent_hdr d;
            struct iov iov[2];
            int off = 0;
            unsigned rem = msg->nbytes;
            int i;

            SETIOV(&iov[0], &d, 20);
            memset(&d, 0, 20);
            for (i = ocb->offset; i < a->nbytes; i++) {
                struct mm_attr *c = a->children[i];
                unsigned len;
                unsigned size;

                if (c == 0 || c->namelen == 0)
                    continue;
                len = c->namelen + 21;
                size = (c->namelen + 28) & ~7;
                if (size > rem) {
                    if (len > rem)
                        break;
                    size = len;
                }
                d.d_ino = (int)c;
                d.d_offset = i;
                d.d_reclen = size;
                SETIOV(&iov[1], c->name, c->namelen + 1);
                if (resmgr_msgwritev(ctp, iov, 2, off) != len) {
                    int err = *__get_errno_ptr();
                    io_log(0, 2, msg_write_failed, err);
                    iofunc_attr_unlock(c);
                    return err;
                }
                off += size;
                rem -= size;
            }
            ctp->status = off;
            if (off) {
                a->flags |= 2;
                ocb->offset = i;
            } else if (rem && i < a->nbytes)
                status = 240;
        } else if (!(t->cls->flags & 1)) {
            ctp->status = 0;
            status = 0;
        } else {
            struct mm_attr *a = t;
            struct reader *rd = ocb;
            unsigned n;

            pthread_mutex_lock(a->q.mutex);
            if (rd->rcvid) {
                io_log(0, 5, msg_busy, ctp->rcvid, rd->rcvid);
                status = 16;
            } else if (rd->state & 2) {
                struct reader **head;
                struct reader *first;

                rd->state &= ~2;
                head = &a->q.readers;
                if ((first = *head) != 0)
                    first->prev = &rd->next;
                *head = rd;
                rd->next = first;
                rd->prev = head;
                io_log(0, 5, msg_cancelled, ctp->rcvid);
                status = 79;
            } else if ((n = msg->nbytes) <= 3) {
                io_log(0, 5, msg_too_small, ctp->rcvid);
                status = 240;
            } else if (nonblock) {
                if (rd->blk) {
                    reader_reply(ctp->rcvid, n, rd, &a->q);
                    blk_queue_trim(&a->q);
                    status = 0x80000000;
                } else
                    status = 11;
            } else {
                if (rd->blk && !a->q.hold) {
                    reader_reply(ctp->rcvid, n, rd, &a->q);
                    blk_queue_trim(&a->q);
                } else {
                    struct reader **prev;
                    struct reader *next;
                    struct reader **head;
                    struct reader *first;

                    if (!rd->blk) {
                        rd->blk = a->q.tail;
                        rd->off = a->q.tail_len;
                    }
                    prev = rd->prev;
                    next = rd->next;
                    if (next)
                        next->prev = prev;
                    *prev = next;
                    head = &a->q.waiting;
                    if ((first = *head) != 0)
                        first->prev = &rd->next;
                    *head = rd;
                    rd->next = first;
                    rd->prev = head;
                    rd->rcvid = ctp->rcvid;
                    rd->nbytes = n;
                }
                status = 0x80000000;
            }
            pthread_mutex_unlock(a->q.mutex);
        }
    }
    return status;
}
