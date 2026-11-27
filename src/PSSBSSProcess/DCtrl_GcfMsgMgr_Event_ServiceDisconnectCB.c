/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DCtrl {
    void *owner;
};

struct DCtrl_comp {
    int type;
    char name[0x40];
    int gapHandle;
    int state;
};

struct DCtrl_ServiceEvent {
    struct DCtrl *d;
    int gapHandle;
};

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int DCtrl_GetCompDataByGapHandle(struct DCtrl *d, int gapHandle, struct DCtrl_comp **ppCompData) __asm__("FUN_080b59c4");
int DCtrl_VCardClose_Call(struct DCtrl *d, struct DCtrl_comp *comp) __asm__("FUN_080b6544");
int DCtrl_BssGapServiceDisconnected_Call(struct DCtrl *d, int handle, int service, int status) __asm__("FUN_080b6880");
void DCtrl_GcfMsgMgr_Event_ServiceDisconnectCB(void *pEvt, int cmd) __asm__("FUN_080b5a2c");

extern const char msg_unknownHandle[] __asm__("s_082d49ac");
extern const char msg_badComp[] __asm__("s_082d49f0");
extern const char msg_notOpened[] __asm__("s_082d4a38");
extern const char msg_gapFailed[] __asm__("s_082d4a84");
extern const char msg_aborted[] __asm__("s_082d4aec");
extern const char msg_discarded[] __asm__("s_082d4b44");

void DCtrl_GcfMsgMgr_Event_ServiceDisconnectCB(void *pEvt, int cmd)
{
    struct DCtrl_ServiceEvent *e = pEvt;
    struct DCtrl_comp *comp = 0;
    int status = 0;

    if (pEvt == 0)
        return;
    if (e->d != 0) {
        if (cmd == 1) {
            if (DCtrl_GetCompDataByGapHandle(e->d, e->gapHandle, &comp) == 1)
                CDispatcher_SendError2Router(e->d->owner, msg_unknownHandle);
            else if (comp == 0)
                CDispatcher_SendError2Router(e->d->owner, msg_badComp);
            else if (comp->state != 1)
                CDispatcher_SendError2Router(e->d->owner, msg_notOpened);
            else if (DCtrl_VCardClose_Call(e->d, comp) == 0) {
                comp->gapHandle = -1;
                comp->state = 0;
                status = 1;
            }
            if (DCtrl_BssGapServiceDisconnected_Call(e->d, e->gapHandle, 0, status) != 0)
                CDispatcher_SendError2Router(e->d->owner, msg_gapFailed);
        } else if (cmd == 2)
            CDispatcher_SendInfo2Router(e->d->owner, msg_aborted);
        else
            CDispatcher_SendInfo2Router(e->d->owner, msg_discarded);
    }
    internStarRec_PAL_free(e);
}
