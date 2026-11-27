/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    int pad4[4];
    void *eventMgr;
};

struct DD_AuthenticationRequired_Event_evt {
    struct DD *inst;
    int f1;
    int f2;
    int f3;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int EventMgr_Send(void *mgr, const char *name, void *data, void *composeFunc) __asm__("FUN_080483b8");
void *StarRec_PAL_memset(void *p, int c, int n) __asm__("FUN_08047174");
int sDD_AuthenticationRequired_eventDataComposeFunc(void *pEvntGCFStruct, void *pData) __asm__("FUN_08089720");
int DD_AuthenticationRequired_Event(struct DD *p, int a, int b, int c) __asm__("FUN_08089698");

extern const char str_authenticationRequired[] __asm__("s_08297dec");
extern const char msg_sendFailed[] __asm__("s_08297e08");

int DD_AuthenticationRequired_Event(struct DD *p, int a, int b, int c)
{
    int ret = 0;
    struct DD_AuthenticationRequired_Event_evt evt;
    int r;

    if (p == 0)
        ret = 1;
    else {
        StarRec_PAL_memset(&evt, 0, sizeof(evt));
        evt.inst = p;
        evt.f1 = a;
        evt.f2 = b;
        evt.f3 = c;
        r = EventMgr_Send(p->eventMgr, str_authenticationRequired, &evt, sDD_AuthenticationRequired_eventDataComposeFunc);
        if (r != 0 && r != 3) {
            ret = 1;
            CDispatcher_SendError2Router(p->owner, msg_sendFailed);
        }
    }
    return ret;
}
