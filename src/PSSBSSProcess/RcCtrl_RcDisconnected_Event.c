/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcCtrl {
    void *owner;
    char pad4[0x20 - 4];
    void *eventMgr;
};

struct RcCtrl_inst {
    char name[0xb4];
    char address[0x20];
};

struct RcConnected_evt {
    struct RcCtrl *rc;
    char *name;
    char *address;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int EventMgr_Send(void *mgr, const char *name, void *data, void *composeFunc) __asm__("FUN_080483b8");
int sRcCtrl_RcConnected_eventDataComposeFunc(void *gcf, struct RcConnected_evt *evt) __asm__("FUN_0811fd08");
int RcCtrl_RcDisconnected_Event(struct RcCtrl *rc, struct RcCtrl_inst *pRcData) __asm__("FUN_0811fef0");

extern const char msg_badData[] __asm__("s_0830d2ec");
extern const char str_event[] __asm__("s_0830d328");
extern const char msg_sendFailed[] __asm__("s_0830d340");

int RcCtrl_RcDisconnected_Event(struct RcCtrl *rc, struct RcCtrl_inst *pRcData)
{
    int ret = 0;
    struct RcConnected_evt evt;
    int r;

    if (rc == 0)
        ret = 1;
    else if (pRcData == 0) {
        ret = 1;
        CDispatcher_SendError2Router(rc->owner, msg_badData);
    } else {
        evt.rc = rc;
        evt.name = pRcData->name;
        evt.address = pRcData->address;
        r = EventMgr_Send(rc->eventMgr, str_event, &evt, sRcCtrl_RcConnected_eventDataComposeFunc);
        if (r != 0 && r != 3) {
            ret = 1;
            CDispatcher_SendError2Router(rc->owner, msg_sendFailed);
        }
    }
    return ret;
}
