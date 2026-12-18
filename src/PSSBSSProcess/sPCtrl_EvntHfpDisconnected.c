/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneCtrl {
    void *owner;
    char pad4[0x20 - 4];
    void *gcfMsgMgr;
};

struct PhoneCtrl_discEvnt {
    struct PhoneCtrl *c;
    int handle;
    int reason;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetIdentifier(void *req, const char *key, const char **value) __asm__("FUN_08048620");
int BssDisconnectReason_FromString(const char *s, int *value) __asm__("FUN_0814972c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void PCtrl_GcfMsgMgr_Event_HfpDisconnectedCB(void) __asm__("FUN_081429cc");

extern const char msg_noEvnt[] __asm__("s_083449b0");
extern const char str_handle[] __asm__("s_08343b9c");
extern const char str_reason[] __asm__("s_083449f4");
extern const char msg_handle[] __asm__("s_083449fc");
extern const char msg_reasonId[] __asm__("s_08344a50");
extern const char msg_mallocFailed[] __asm__("s_08344a98");
extern const char msg_insertFailed[] __asm__("s_08344ad4");

int sPCtrl_EvntHfpDisconnected(struct PhoneCtrl *c, void *ev) __asm__("FUN_0814a7e8");
void a2dp_dbg_gap(const char *tag, int code, int handle, const char *service);

int sPCtrl_EvntHfpDisconnected(struct PhoneCtrl *c, void *ev)
{
    int ret = 0;
    int *handle = 0;
    const char *reasonStr = 0;
    int reason = 0;
    struct PhoneCtrl_discEvnt *de;

    if (c == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_noEvnt);
    } else if (GCFStruct_GetInteger(ev, str_handle, &handle) != 0
               || GCFStruct_GetIdentifier(ev, str_reason, &reasonStr) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_handle);
    } else if (BssDisconnectReason_FromString(reasonStr, &reason) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_reasonId);
    } else {
        de = internStarRec_PAL_malloc(sizeof(*de));
        if (de == 0) {
            ret = 1;
            CDispatcher_SendError2Router(c->owner, msg_mallocFailed);
        } else {
            de->c = c;
            de->handle = *handle;
            de->reason = reason;
            if (GCFMsgMgr_InsertEvent(c->gcfMsgMgr, de, PCtrl_GcfMsgMgr_Event_HfpDisconnectedCB) != 0) {
                internStarRec_PAL_free(de);
                ret = 1;
                CDispatcher_SendError2Router(c->owner, msg_insertFailed);
            }
        }
    }
    a2dp_dbg_gap("hfpdisc", ret, handle != 0 ? *handle : -1, reasonStr);
    return ret;
}
