/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlt_msg {
    int f0;
    int type;
};

struct smlt {
    int f0;
    int f4;
    void *buf;
    struct smlt_msg *msg;
};

void StarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int smlt_Deliver(struct smlt *t, void *buf, struct smlt_msg *msg) __asm__("FUN_080b3c04");

int smlt_Recv(struct smlt *t, void *buf, struct smlt_msg *msg) __asm__("FUN_080b3cb8");

int smlt_Recv(struct smlt *t, void *buf, struct smlt_msg *msg)
{
    if (msg->type == 1) {
        t->buf = buf;
        t->msg = msg;
        smlt_Deliver(t, buf, msg);
        return 0;
    }
    StarRec_PAL_free(buf);
    return 0;
}
