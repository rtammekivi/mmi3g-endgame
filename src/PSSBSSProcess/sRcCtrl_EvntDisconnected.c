/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcCtrl {
    void *owner;
    char pad4[0x1c - 4];
    void *msgMgr;
};

struct RcDiscEvnt {
    struct RcCtrl *rc;
    int handle;
    int reason;
    int which;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int DisconnectReason_FromString(const char *s, int *value) __asm__("FUN_08102c58");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void sRcCtrl_DisconnectedEvent(void) __asm__("FUN_0811c2a8");
int sRcCtrl_EvntDisconnected(struct RcCtrl *rc, void *gcf, int which) __asm__("FUN_081041b4");
int sRcCtrl_EvntBthsDisconnected(struct RcCtrl *rc, void *gcf) __asm__("FUN_081042b8");
int sRcCtrl_EvntSppDisconnected(struct RcCtrl *rc, void *gcf) __asm__("FUN_081042d0");
int sRcCtrl_EvntHfpDisconnected(struct RcCtrl *rc, void *gcf) __asm__("FUN_081042e8");
int sRcCtrl_EvntHspDisconnected(struct RcCtrl *rc, void *gcf) __asm__("FUN_08104300");

extern const char key_handle[] __asm__("s_082f20bc");
extern const char key_reason[] __asm__("s_082f30fc");
extern const char msg_edInvalid[] __asm__("s_082f30bc");
extern const char msg_edHandle[] __asm__("s_082f3104");
extern const char msg_edReason[] __asm__("s_082f3158");
extern const char msg_edMalloc[] __asm__("s_082f31a0");
extern const char msg_edInsert[] __asm__("s_082f31dc");

int sRcCtrl_EvntDisconnected(struct RcCtrl *rc, void *gcf, int which)
{
    int failed = 0;
    int *handle = 0;
    const char *reasonName = 0;
    int reason = 0;
    struct RcDiscEvnt *ev;

    if (rc == 0) {
        failed = 1;
    } else if (gcf == 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_edInvalid);
    } else if (GCFStruct_GetInteger(gcf, key_handle, &handle) != 0
               || GCFStruct_GetIdentifier(gcf, key_reason, &reasonName) != 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_edHandle);
    } else if (DisconnectReason_FromString(reasonName, &reason) != 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_edReason);
    } else if ((ev = internStarRec_PAL_malloc(sizeof(*ev))) == 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_edMalloc);
    } else {
        ev->rc = rc;
        ev->handle = *handle;
        ev->which = which;
        ev->reason = reason;
        if (GCFMsgMgr_InsertEvent(rc->msgMgr, ev, sRcCtrl_DisconnectedEvent) != 0) {
            internStarRec_PAL_free(ev);
            failed = 1;
            CDispatcher_SendError2Router(rc->owner, msg_edInsert);
        }
    }
    return failed;
}

int sRcCtrl_EvntBthsDisconnected(struct RcCtrl *rc, void *gcf)
{
    return sRcCtrl_EvntDisconnected(rc, gcf, 4);
}

int sRcCtrl_EvntSppDisconnected(struct RcCtrl *rc, void *gcf)
{
    return sRcCtrl_EvntDisconnected(rc, gcf, 3);
}

int sRcCtrl_EvntHfpDisconnected(struct RcCtrl *rc, void *gcf)
{
    return sRcCtrl_EvntDisconnected(rc, gcf, 2);
}

int sRcCtrl_EvntHspDisconnected(struct RcCtrl *rc, void *gcf)
{
    return sRcCtrl_EvntDisconnected(rc, gcf, 1);
}
