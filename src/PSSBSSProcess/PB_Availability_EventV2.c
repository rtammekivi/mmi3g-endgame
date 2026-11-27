/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PB {
    void *owner;
    int pad4[3];
    void *eventMgr;
};

struct PB_Availability_EventV2_evt {
    struct PB *inst;
    int f1;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int EventMgr_Send(void *mgr, const char *name, void *data, void *composeFunc) __asm__("FUN_080483b8");
int sPB_AvailabilityV2_eventDataComposeFunc(void *pEvntGCFStruct, void *pData) __asm__("FUN_08059614");
int PB_Availability_EventV2(struct PB *p, int value) __asm__("FUN_080595a4");

extern const char str_availability[] __asm__("s_082533a8");
extern const char msg_sendFailed[] __asm__("s_082533b8");

int PB_Availability_EventV2(struct PB *p, int value)
{
    int ret = 0;
    struct PB_Availability_EventV2_evt evt;
    int r;

    if (p == 0)
        ret = 1;
    else {
        evt.inst = p;
        if (value == 1)
            evt.f1 = value;
        else
            evt.f1 = 0;
        r = EventMgr_Send(p->eventMgr, str_availability, &evt, sPB_AvailabilityV2_eventDataComposeFunc);
        if (r != 0 && r != 3) {
            ret = 1;
            CDispatcher_SendError2Router(p->owner, msg_sendFailed);
        }
    }
    return ret;
}
