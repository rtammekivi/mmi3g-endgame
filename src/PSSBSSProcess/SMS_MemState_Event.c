/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    int pad4[3];
    void *eventMgr;
};

struct SMS_MemState_Event_evt {
    struct SMS *inst;
    int f1;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int EventMgr_Send(void *mgr, const char *name, void *data, void *composeFunc) __asm__("FUN_080483b8");
int sSMS_MemState_eventDataComposeFunc(void *pEvntGCFStruct, void *pData) __asm__("FUN_080976bc");
int SMS_MemState_Event(struct SMS *p, int value) __asm__("FUN_08097654");

extern const char str_memState[] __asm__("s_082acf0c");
extern const char msg_sendFailed[] __asm__("s_082acf1c");

int SMS_MemState_Event(struct SMS *p, int value)
{
    int ret = 0;
    struct SMS_MemState_Event_evt evt;
    int r;

    if (p == 0)
        ret = 1;
    else {
        evt.inst = p;
        evt.f1 = value;
        r = EventMgr_Send(p->eventMgr, str_memState, &evt, sSMS_MemState_eventDataComposeFunc);
        if (r != 0 && r != 3 && r != 4) {
            ret = 1;
            CDispatcher_SendError2Router(p->owner, msg_sendFailed);
        }
    }
    return ret;
}
