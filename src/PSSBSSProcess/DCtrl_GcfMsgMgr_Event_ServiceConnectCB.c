/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DCtrl {
    void *owner;
};

struct DCtrl_comp {
    int type;
    char name[0x40];
    int gapHandle;
    int state;
    char address[0x14];
};

struct DCtrl_ServiceEvent {
    struct DCtrl *d;
    char address[0x12];
    char service[0x40];
    char vCardName[0x42];
    int gapHandle;
};

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int DCtrl_GetCompDataPtrByVCardName(struct DCtrl *d, const char *vCardName,
                                    struct DCtrl_comp **ppCompData) __asm__("FUN_080b5794");
int DCtrl_VCardOpen_Call(struct DCtrl *d, struct DCtrl_comp *comp, const char *pAddress,
                         const char *pService) __asm__("FUN_080b62f8");
int DCtrl_BssGapServiceConnected_Call(struct DCtrl *d, int handle, int status) __asm__("FUN_080b66d8");
void DCtrl_GcfMsgMgr_Event_ServiceConnectCB(void *pEvt, int cmd) __asm__("FUN_080b589c");

extern const char msg_getCompFailed[] __asm__("s_082d4694");
extern const char msg_notFound[] __asm__("s_082d46e8");
extern const char msg_hasHandle[] __asm__("s_082d4724");
extern const char msg_alreadyOpen[] __asm__("s_082d47ac");
extern const char msg_gapFailed[] __asm__("s_082d47fc");
extern const char msg_aborted[] __asm__("s_082d4860");
extern const char msg_discarded[] __asm__("s_082d48b4");

void DCtrl_GcfMsgMgr_Event_ServiceConnectCB(void *pEvt, int cmd)
{
    struct DCtrl_ServiceEvent *e = pEvt;
    struct DCtrl_comp *comp = 0;
    int status = 0;

    if (pEvt == 0)
        return;
    if (e->d != 0) {
        if (cmd == 1) {
            if (DCtrl_GetCompDataPtrByVCardName(e->d, e->vCardName, &comp) != 0)
                CDispatcher_SendError2Router(e->d->owner, msg_getCompFailed);
            else if (comp == 0)
                CDispatcher_SendInfo2Router(e->d->owner, msg_notFound);
            else if (comp->gapHandle != -1)
                CDispatcher_SendError2Router(e->d->owner, msg_hasHandle);
            else if (comp->state == 1)
                CDispatcher_SendError2Router(e->d->owner, msg_alreadyOpen);
            else if (DCtrl_VCardOpen_Call(e->d, comp, e->address, e->service) == 0) {
                comp->state = 1;
                status = 1;
                comp->gapHandle = e->gapHandle;
                StarRec_PAL_strcpy(comp->address, e->address);
                __asm__ ("" : : "r" (cmd));
            }
            if (DCtrl_BssGapServiceConnected_Call(e->d, e->gapHandle, status) != 0)
                CDispatcher_SendError2Router(e->d->owner, msg_gapFailed);
        } else if (cmd == 2)
            CDispatcher_SendInfo2Router(e->d->owner, msg_aborted);
        else
            CDispatcher_SendInfo2Router(e->d->owner, msg_discarded);
    }
    internStarRec_PAL_free(e);
}
