/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl {
    void *owner;
    char pad4[0x20 - 4];
    void *gcfMsgMgr;
};

struct PCtrl_dunDisconnected {
    struct PCtrl *p;
    int handle;
    int reason;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetIdentifier(void *req, const char *key, const char **ident) __asm__("FUN_08048620");
int BssDisconnectReason_FromString(const char *s, int *value) __asm__("FUN_0814972c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void *, int)) __asm__("FUN_08047d7c");
void PCtrl_GcfMsgMgr_Event_DunDisconnectedCB(void *pEvt, int type) __asm__("FUN_081416a0");

extern const char msg_noEvnt[] __asm__("s_08346670");
extern const char str_handle[] __asm__("s_08343b9c");
extern const char msg_handle[] __asm__("s_083466b4");
extern const char str_reason[] __asm__("s_083449f4");
extern const char msg_reason[] __asm__("s_08344e10");
extern const char msg_reasonId[] __asm__("s_08344e64");
extern const char msg_mallocFailed[] __asm__("s_08346708");
extern const char msg_insertFailed[] __asm__("s_08346754");

int sPCtrl_EvntDunDisconnected(struct PCtrl *p, void *ev) __asm__("FUN_0814b848");

int sPCtrl_EvntDunDisconnected(struct PCtrl *p, void *ev)
{
    int ret = 0;
    int *handle = 0;
    const char *reasonStr = 0;
    int reason = 0;
    struct PCtrl_dunDisconnected *d;

    if (p == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(p->owner, msg_noEvnt);
    } else if (GCFStruct_GetInteger(ev, str_handle, &handle) != 0)
        CDispatcher_SendError2Router(p->owner, msg_handle);
    else if (GCFStruct_GetIdentifier(ev, str_reason, &reasonStr) != 0)
        CDispatcher_SendError2Router(p->owner, msg_reason);
    else if (BssDisconnectReason_FromString(reasonStr, &reason) != 0)
        CDispatcher_SendError2Router(p->owner, msg_reasonId);
    else {
        d = internStarRec_PAL_malloc(sizeof(*d));
        if (d == 0)
            CDispatcher_SendError2Router(p->owner, msg_mallocFailed);
        else {
            d->p = p;
            d->handle = *handle;
            d->reason = reason;
            if (GCFMsgMgr_InsertEvent(p->gcfMsgMgr, d, PCtrl_GcfMsgMgr_Event_DunDisconnectedCB) != 0) {
                internStarRec_PAL_free(d);
                CDispatcher_SendError2Router(p->owner, msg_insertFailed);
            }
        }
    }
    return ret;
}
