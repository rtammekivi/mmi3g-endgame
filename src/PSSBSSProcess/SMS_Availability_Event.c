/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    int pad4[3];
    void *eventMgr;
};

struct SMS_Availability_Event_evt {
    struct SMS *inst;
    int f1;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int EventMgr_Send(void *mgr, const char *name, void *data, void *composeFunc) __asm__("FUN_080483b8");
int sSMS_Availability_eventDataComposeFunc(void *pEvntGCFStruct, void *pData) __asm__("FUN_0809614c");
int SMS_Availability_Event(struct SMS *p, int value) __asm__("FUN_080960e4");

extern const char str_availability[] __asm__("s_082ab998");
extern const char msg_sendFailed[] __asm__("s_082ab9ac");

int SMS_Availability_Event(struct SMS *p, int value)
{
    int ret = 0;
    struct SMS_Availability_Event_evt evt;
    int r;

    if (p == 0)
        ret = 1;
    else {
        evt.inst = p;
        evt.f1 = value;
        r = EventMgr_Send(p->eventMgr, str_availability, &evt, sSMS_Availability_eventDataComposeFunc);
        if (r != 0 && r != 3 && r != 4) {
            ret = 1;
            CDispatcher_SendError2Router(p->owner, msg_sendFailed);
        }
    }
    return ret;
}
