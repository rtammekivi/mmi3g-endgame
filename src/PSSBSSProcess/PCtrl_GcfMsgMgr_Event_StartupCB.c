/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl_Phone {
    int f0;
    char name[0x40];
    int type;
    int disposition;
    char pad4c[0x14c - 0x4c];
};

struct PCtrl {
    void *owner;
    char pad4[0x14 - 4];
    unsigned int nPhones;
    struct PCtrl_Phone *phones;
};

struct PCtrl_StartupEvent {
    struct PCtrl *pc;
};

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sPCtrl_Connect(struct PCtrl *pc, const char *addr, const char *service, const char *name, int a, int b) __asm__("FUN_08141828");
void PCtrl_GcfMsgMgr_Event_StartupCB(void *pEvt, int cmd) __asm__("FUN_08142644");

extern const char str_pcVersion[] __asm__("s_08338770");
extern const char str_nullAddr[] __asm__("s_083387c8");
extern const char str_nad[] __asm__("d_083387da+2");
extern const char msg_suNotStatic[] __asm__("s_083387e0");
extern const char msg_suAborted[] __asm__("s_08338824");
extern const char msg_suDiscarded[] __asm__("s_08338860");

static void sPCtrl_OpenStaticPhones(struct PCtrl *pc)
{
    unsigned int i = 0;

    if (pc == 0)
        return;
    for (; i < pc->nPhones; i++) {
        if (pc->phones[i].disposition == 0) {
            if (pc->phones[i].type == 1)
                sPCtrl_Connect(pc, str_nullAddr, str_nad, pc->phones[i].name, -1, 0);
            else
                CDispatcher_SendInfo2Router(pc->owner, msg_suNotStatic);
        }
    }
}

void PCtrl_GcfMsgMgr_Event_StartupCB(void *pEvt, int cmd)
{
    struct PCtrl_StartupEvent *e = pEvt;

    if (pEvt == 0)
        return;
    if (e->pc != 0) {
        if (cmd == 1) {
            CDispatcher_SendInfo2Router(e->pc->owner, str_pcVersion);
            sPCtrl_OpenStaticPhones(e->pc);
        } else if (cmd == 2)
            CDispatcher_SendInfo2Router(e->pc->owner, msg_suAborted);
        else
            CDispatcher_SendInfo2Router(e->pc->owner, msg_suDiscarded);
    }
    internStarRec_PAL_free(e);
}
