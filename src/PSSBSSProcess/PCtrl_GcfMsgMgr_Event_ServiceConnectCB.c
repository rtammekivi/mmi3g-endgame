/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl {
    void *owner;
};

struct PCtrl_ServiceConnectEvent {
    struct PCtrl *pc;
    char addr[18];
    char service[64];
    char name[66];
    int f98;
};

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sPCtrl_Connect(struct PCtrl *pc, const char *addr, const char *service, const char *name, int a, int b) __asm__("FUN_08141828");
void PCtrl_GcfMsgMgr_Event_ServiceConnectCB(void *pEvt, int cmd) __asm__("FUN_08142710");

extern const char str_pcVersion[] __asm__("s_08338770");
extern const char msg_scAborted[] __asm__("s_0833889c");
extern const char msg_scDiscarded[] __asm__("s_083388f0");

void PCtrl_GcfMsgMgr_Event_ServiceConnectCB(void *pEvt, int cmd)
{
    struct PCtrl_ServiceConnectEvent *e = pEvt;

    if (pEvt == 0)
        return;
    if (e->pc != 0) {
        if (cmd == 1) {
            CDispatcher_SendInfo2Router(e->pc->owner, str_pcVersion);
            sPCtrl_Connect(e->pc, e->addr, e->service, e->name, e->f98, cmd);
        } else if (cmd == 2)
            CDispatcher_SendInfo2Router(e->pc->owner, msg_scAborted);
        else
            CDispatcher_SendInfo2Router(e->pc->owner, msg_scDiscarded);
    }
    internStarRec_PAL_free(e);
}
