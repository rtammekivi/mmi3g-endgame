/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PB {
    void *owner;
    int pad[3];
    void *eventMgr;
};

struct PBEvent {
    struct PB *inst;
    int value;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int EventMgr_Send(void *mgr, const char *name, void *data, void *composeFunc) __asm__("FUN_080483b8");
int sPB_EntriesAvailability_eventDataComposeFunc(void *pEvntGCFStruct, void *pData) __asm__("FUN_0805954c");
int PB_Entries_Availability_Event(struct PB *p, int value) __asm__("FUN_080594e8");

extern const char str_entriesAvailability[] __asm__("s_082532d4");
extern const char msg_sendFailed[] __asm__("s_082532ec");

int PB_Entries_Availability_Event(struct PB *p, int value)
{
    int ret = 0;
    struct PBEvent evt;
    int r;

    if (p == 0)
        ret = 1;
    else {
        evt.inst = p;
        evt.value = value;
        r = EventMgr_Send(p->eventMgr, str_entriesAvailability, &evt, sPB_EntriesAvailability_eventDataComposeFunc);
        if (r != 0 && r != 3) {
            ret = 1;
            CDispatcher_SendError2Router(p->owner, msg_sendFailed);
        }
    }
    return ret;
}
