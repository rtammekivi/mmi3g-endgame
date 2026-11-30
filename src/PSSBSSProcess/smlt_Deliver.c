/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlt_msg {
    int f0;
    int f4;
    int f8;
    int f12;
};

struct smlt_buf {
    int f0;
    int f4;
    unsigned short f8;
    unsigned short f10;
    unsigned short len;
    void *data;
    struct smlt_msg msg;
    char payload[];
};

struct smlt;

struct smlt_ops {
    int f0;
    int f4;
    int f8;
    int f12;
    int (*deliver)(struct smlt *t);
};

struct smlt {
    int f0;
    int f4;
    struct smlt_buf *buf;
    struct smlt_msg *msg;
    int f16;
    int f20;
    int mode;
    unsigned short len;
    int f32;
    struct smlt_ops *ops;
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void smlt_Notify(int ev, struct smlt *t, int r) __asm__("FUN_080b3b80");

int smlt_Deliver(struct smlt *t) __asm__("FUN_080b3c04");

int smlt_Deliver(struct smlt *t)
{
    int r;

    if (t->mode == 1) {
        t->buf = internStarRec_PAL_malloc((unsigned short)(t->len + sizeof(struct smlt_buf)));
        if (t->buf == 0)
            return 12;
        t->msg = &t->buf->msg;
        t->buf->data = t->buf->payload;
        t->buf->len = t->len;
    }
    t->buf->f10 = t->buf->f8 = 0;
    t->msg->f8 = 0;
    t->msg->f12 = 0;
    t->msg->f0 = 0;
    t->msg->f4 = 0;
    r = t->ops->deliver(t);
    if (r != 2)
        smlt_Notify(2, t, r);
    return 2;
}
