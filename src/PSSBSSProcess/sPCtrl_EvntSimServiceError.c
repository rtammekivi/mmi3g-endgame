/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneCtrl {
    void *owner;
    char pad4[0x20 - 4];
    void *gcfMsgMgr;
};

struct PhoneCtrl_simErrEvnt {
    struct PhoneCtrl *c;
    int reason;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *req, const char *key, const char **value) __asm__("FUN_08048620");
int SimServiceReason_FromString(const char *s, int *value) __asm__("FUN_08149860");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void PCtrl_GcfMsgMgr_Event_SimServiceErrorCB(void) __asm__("FUN_08143210");

extern const char msg_noEvnt[] __asm__("s_08344dcc");
extern const char str_reason[] __asm__("s_083449f4");
extern const char msg_reason[] __asm__("s_08344e10");
extern const char msg_reasonId[] __asm__("s_08344e64");
extern const char msg_mallocFailed[] __asm__("s_08344ebc");
extern const char msg_insertFailed[] __asm__("s_08344ef8");

int sPCtrl_EvntSimServiceError(struct PhoneCtrl *c, void *ev) __asm__("FUN_0814aadc");

int sPCtrl_EvntSimServiceError(struct PhoneCtrl *c, void *ev)
{
    const char *reasonStr = 0;
    int ret = 0;
    int reason = 0;
    struct PhoneCtrl_simErrEvnt *se;

    if (c == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_noEvnt);
    } else if (GCFStruct_GetIdentifier(ev, str_reason, &reasonStr) != 0)
        CDispatcher_SendError2Router(c->owner, msg_reason);
    else if (SimServiceReason_FromString(reasonStr, &reason) != 0)
        CDispatcher_SendError2Router(c->owner, msg_reasonId);
    else if ((se = internStarRec_PAL_malloc(sizeof(*se))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_mallocFailed);
    } else {
        StarRec_PAL_memset(se, 0, sizeof(*se));
        se->c = c;
        se->reason = reason;
        if (GCFMsgMgr_InsertEvent(c->gcfMsgMgr, se, PCtrl_GcfMsgMgr_Event_SimServiceErrorCB) != 0) {
            internStarRec_PAL_free(se);
            ret = 1;
            CDispatcher_SendError2Router(c->owner, msg_insertFailed);
        }
    }
    return ret;
}
