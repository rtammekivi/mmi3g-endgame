/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfSrv {
    void *owner;
};

struct RcMsg {
    int type;
    char pad4[0x14 - 4];
    const char *name;
};

struct RcEvent {
    const char *name;
    int resp;
    int (*fn)(struct GcfSrv *c, struct RcMsg *msg);
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendWarning2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int sRemoteCtrl_DefaultEvent(struct GcfSrv *c, struct RcMsg *msg) __asm__("FUN_08107d0c");
int sRemoteCtrl_EventCallback(void *handle, struct RcMsg *msg) __asm__("FUN_080ff9dc");

extern const struct RcEvent rcEvents[] __asm__("d_083a0908");
extern const char msg_ecInvalid[] __asm__("s_082ee5b4");
extern const char msg_ecType[] __asm__("s_082ee5e4");
extern const char msg_ecNoName[] __asm__("s_082ee618");
extern const char msg_ecUnexpected[] __asm__("s_082ee648");

int sRemoteCtrl_EventCallback(void *handle, struct RcMsg *msg)
{
    int failed = 0;
    struct GcfSrv *c;
    const struct RcEvent *e;
    char buf[300];

    if (handle == 0) {
        failed = 1;
    } else {
        c = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(c->owner, msg_ecInvalid);
            failed = 1;
        } else if (msg->type != 4) {
            CDispatcher_SendError2Router(c->owner, msg_ecType);
            failed = 1;
        } else if (msg->name == 0) {
            CDispatcher_SendError2Router(c->owner, msg_ecNoName);
            failed = 1;
        } else {
            for (e = rcEvents; e->name != 0 || e->resp != 0 || e->fn != 0; e++) {
                if (e->name != 0 && StarRec_PAL_strcmp(msg->name, e->name) == 0) {
                    if (e->fn != 0 && e->fn(c, msg) != 0)
                        failed = 1;
                    return failed;
                }
            }
            failed = sRemoteCtrl_DefaultEvent(c, msg);
            if (failed != 0) {
                StarRec_PAL_sprintf(buf, msg_ecUnexpected, msg->name);
                if (c != 0)
                    CDispatcher_SendWarning2Router(c->owner, buf);
                failed = 0;
            }
        }
    }
    return failed;
}
