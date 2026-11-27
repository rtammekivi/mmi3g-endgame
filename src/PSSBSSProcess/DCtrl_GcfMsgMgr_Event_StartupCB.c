/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DCtrl {
    void *owner;
};

struct DCtrl_StartupEvent {
    struct DCtrl *d;
};

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int DCtrl_SetEventDestination_Call(struct DCtrl *d) __asm__("FUN_080b61b0");
void DCtrl_GcfMsgMgr_Event_StartupCB(void *pEvt, int cmd) __asm__("FUN_080b5710");

extern const char str_dcVersion[] __asm__("s_082d42c4");
extern const char msg_setDestFailed[] __asm__("s_082d4318");
extern const char msg_suAborted[] __asm__("s_082d4364");
extern const char msg_suDiscarded[] __asm__("s_082d43a0");

void DCtrl_GcfMsgMgr_Event_StartupCB(void *pEvt, int cmd)
{
    struct DCtrl_StartupEvent *e = pEvt;

    if (pEvt == 0)
        return;
    if (e->d != 0) {
        if (cmd == 1) {
            CDispatcher_SendInfo2Router(e->d->owner, str_dcVersion);
            if (DCtrl_SetEventDestination_Call(e->d) != 0)
                CDispatcher_SendError2Router(e->d->owner, msg_setDestFailed);
        } else if (cmd == 2)
            CDispatcher_SendInfo2Router(e->d->owner, msg_suAborted);
        else
            CDispatcher_SendInfo2Router(e->d->owner, msg_suDiscarded);
    }
    internStarRec_PAL_free(e);
}
