/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCardDyn {
    void *owner;
    int pad4[3];
    void *eventMgr;
    char pad14[0x48 - 20];
    int received;
};

struct VCardDyn_Received_Event_evt {
    struct VCardDyn *inst;
    int f1;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int EventMgr_Send(void *mgr, const char *name, void *data, void *composeFunc) __asm__("FUN_080483b8");
int sVCardDyn_Received_eventDataComposeFunc(void *pEvntGCFStruct, void *pData) __asm__("FUN_0809f278");
int VCardDyn_Received_Event(struct VCardDyn *p) __asm__("FUN_0809f20c");

extern const char str_received[] __asm__("s_082b9e8c");
extern const char msg_sendFailed[] __asm__("s_082b9e9c");

int VCardDyn_Received_Event(struct VCardDyn *p)
{
    int ret = 0;
    struct VCardDyn_Received_Event_evt evt;
    int r;

    if (p == 0)
        ret = 1;
    else {
        evt.inst = p;
        evt.f1 = p->received;
        r = EventMgr_Send(p->eventMgr, str_received, &evt, sVCardDyn_Received_eventDataComposeFunc);
        if (r != 0 && r != 3) {
            ret = 1;
            CDispatcher_SendError2Router(p->owner, msg_sendFailed);
        }
    }
    return ret;
}
