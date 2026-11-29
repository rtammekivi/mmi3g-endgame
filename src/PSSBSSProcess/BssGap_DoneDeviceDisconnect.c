/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGapCall {
    void *call;
    void *timer;
};

struct BssGapDev {
    int f00;
    int f04;
    struct BssGapCall conn;
};

struct BssGap {
    void *owner;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char msg_stop[] __asm__("s_083648cc");
extern const char msg_resp[] __asm__("s_083648fc");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int BSS_StopTimer(void *timer) __asm__("FUN_081a8f78");
int BssGap_RespDeviceDisconnect(struct BssGapCall *c, const char *error) __asm__("FUN_081aeba8");

int BssGap_DoneDeviceDisconnect(struct BssGapDev *d, const char *error) __asm__("FUN_081aebfc");

int BssGap_DoneDeviceDisconnect(struct BssGapDev *d, const char *error)
{
    int ok = 0;

    if (BSS_StopTimer(d->conn.timer) == 0)
        CDispatcher_SendError2Router(bssgap.owner, msg_stop);
    else if (BssGap_RespDeviceDisconnect(&d->conn, error) == 0)
        CDispatcher_SendError2Router(bssgap.owner, msg_resp);
    else
        ok = 1;
    return ok;
}
