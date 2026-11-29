/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct smlt;

struct smlt_ops {
    int (*f0)(struct smlt *t);
    int (*f4)(struct smlt *t);
    int (*send)(struct smlt *t, unsigned short *len);
};

struct smlt {
    char pad[28];
    unsigned short len;
    unsigned short max;
    char pad20[4];
    struct smlt_ops *ops;
};

int smlt_Send(struct smlt *t, unsigned short *len) __asm__("FUN_080b3b58");

int smlt_Send(struct smlt *t, unsigned short *len)
{
    t->len = len[0];
    t->max = len[1];
    return t->ops->send(t, len);
}
