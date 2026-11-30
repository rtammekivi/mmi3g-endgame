/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    int pad04[4];
    void *eventMgr;
};

struct VCardRecvStatusEvt {
    struct VCard *inst;
    const char *name;
    int a;
    int b;
    int c;
};

extern const char msg_invalid[] __asm__("s_0824591c");
extern const char s_event[] __asm__("s_08245954");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int EventMgr_Send(void *mgr, const char *name, void *data, void *composeFunc) __asm__("FUN_080483b8");
int sVCard_RecvStatus_eventDataComposeFunc(void *gcf, void *data) __asm__("FUN_0804ef00");

int VCard_SendEvntRecvStatus(struct VCard *p, const char *name, int a, int b, int c) __asm__("FUN_0804ee9c");

int VCard_SendEvntRecvStatus(struct VCard *p, const char *name, int a, int b, int c)
{
    int ret = 0;
    struct VCardRecvStatusEvt evt;

    if (p == 0)
        ret = 1;
    else if (name == 0) {
        ret = 1;
        CDispatcher_SendError2Router(p->owner, msg_invalid);
    } else {
        evt.inst = p;
        evt.name = name;
        evt.a = a;
        evt.b = b;
        evt.c = c;
        if (EventMgr_Send(p->eventMgr, s_event, &evt, sVCard_RecvStatus_eventDataComposeFunc) != 0)
            ret = 1;
    }
    return ret;
}
