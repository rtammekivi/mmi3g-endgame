/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    int pad4[4];
    void *eventMgr;
};

struct DD_Availability_EventV2_evt {
    struct DD *inst;
    int f1;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int EventMgr_Send(void *mgr, const char *name, void *data, void *composeFunc) __asm__("FUN_080483b8");
int sDD_AvailabilityV2_eventDataComposeFunc(void *pEvntGCFStruct, void *pData) __asm__("FUN_08084bb8");
int DD_Availability_EventV2(struct DD *p, int value) __asm__("FUN_08084b54");

extern const char str_availability[] __asm__("s_08291fdc");
extern const char msg_sendFailed[] __asm__("s_08291fec");

int DD_Availability_EventV2(struct DD *p, int value)
{
    int ret = 0;
    struct DD_Availability_EventV2_evt evt;
    int r;

    if (p == 0)
        ret = 1;
    else {
        evt.inst = p;
        evt.f1 = value;
        r = EventMgr_Send(p->eventMgr, str_availability, &evt, sDD_AvailabilityV2_eventDataComposeFunc);
        if (r != 0 && r != 3) {
            ret = 1;
            CDispatcher_SendError2Router(p->owner, msg_sendFailed);
        }
    }
    return ret;
}
