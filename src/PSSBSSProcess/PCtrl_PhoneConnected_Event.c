/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl {
    void *owner;
    char pad4[0x24 - 4];
    void *eventMgr;
};

struct PCtrl_svcCfg {
    int type;
};

struct PCtrlInst {
    int f00;
    char name[0xb8 - 4];
    struct PCtrl_svcCfg *pServiceCfg;
    char padbc[0x138 - 0xbc];
    char address[4];
};

struct PhoneConnected_evt {
    struct PCtrl *p;
    char *name;
    char *address;
    int service;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int EventMgr_Send(void *mgr, const char *name, void *data, void *composeFunc) __asm__("FUN_080483b8");
int sPCtrl_PhoneConnected_eventDataComposeFunc(void *gcf, struct PhoneConnected_evt *evt) __asm__("FUN_08146ae4");
int PCtrl_PhoneConnected_Event(struct PCtrl *p, struct PCtrlInst *const pInstData) __asm__("FUN_08146a58");

extern const char msg_badInst[] __asm__("s_0833e1cc");
extern const char str_phoneConnected[] __asm__("s_0833e20c");
extern const char msg_sendFailed[] __asm__("s_0833e228");

int PCtrl_PhoneConnected_Event(struct PCtrl *p, struct PCtrlInst *const pInstData)
{
    int ret = 0;
    struct PhoneConnected_evt evt;
    int r;

    if (p == 0)
        ret = 1;
    else if (pInstData == 0) {
        ret = 1;
        CDispatcher_SendError2Router(p->owner, msg_badInst);
    } else {
        evt.p = p;
        evt.name = pInstData->name;
        evt.address = pInstData->address;
        evt.service = pInstData->pServiceCfg->type;
        r = EventMgr_Send(p->eventMgr, str_phoneConnected, &evt, sPCtrl_PhoneConnected_eventDataComposeFunc);
        if (r != 0 && r != 3) {
            ret = 1;
            CDispatcher_SendError2Router(p->owner, msg_sendFailed);
        }
    }
    return ret;
}
