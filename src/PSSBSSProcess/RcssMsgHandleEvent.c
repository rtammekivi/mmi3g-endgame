/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcMsg {
    char pad0[0x14];
    char *event;
};

struct RcssSrv {
    void *owner;
};

struct RcssResp {
    const char *a;
    const char *name;
    int (*fn)(struct RcssSrv *s, struct RcMsg *msg);
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");

extern const struct RcssResp rcssResps[] __asm__("d_083b0208");
extern const char msg_heNull[] __asm__("s_082f59f4");

int RcssMsgHandleEvent(struct RcssSrv *s, struct RcMsg *msg) __asm__("FUN_08107d0c");

int RcssMsgHandleEvent(struct RcssSrv *s, struct RcMsg *msg)
{
    int ret = 3;
    int ok = 0;
    const struct RcssResp *t;

    if (s == 0)
        return 1;
    __asm__ ("" : : "r" (s));
    if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_heNull);
        return 1;
    }
    for (t = rcssResps; t->a != 0 || t->name != 0 || t->fn != 0; t++) {
        if (t->a != 0 && StarRec_PAL_strcmp(msg->event, t->a) == 0) {
            if (t->fn != 0)
                ret = t->fn(s, msg);
            if (ret == 0)
                ok = 1;
            return ok;
        }
    }
    return 1;
}
