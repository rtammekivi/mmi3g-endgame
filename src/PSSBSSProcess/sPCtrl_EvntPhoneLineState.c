/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneCtrl {
    void *owner;
    char pad4[0x20 - 4];
    void *gcfMsgMgr;
};

struct PhoneCtrl_inst;

struct PhoneCtrl_lineStateEvnt {
    struct PhoneCtrl *c;
    struct PhoneCtrl_inst *inst;
    int lineState;
    int cause;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetString(void *req, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetIdentifier(void *req, const char *key, const char **value) __asm__("FUN_08048620");
int LineState_FromString(const char *s, int *value) __asm__("FUN_081496f4");
int LineStateCause_FromString(const char *s, int *value) __asm__("FUN_08149710");
int PCtrl_GetInstByName(struct PhoneCtrl *c, const char *name, struct PhoneCtrl_inst **inst) __asm__("FUN_0814029c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void PCtrl_GcfMsgMgr_Event_PhoneLineStateCB(void) __asm__("FUN_08143b5c");

extern const char msg_noEvnt[] __asm__("s_08344484");
extern const char str_instance[] __asm__("s_08343a98");
extern const char msg_instance[] __asm__("s_083444c8");
extern const char str_lineState[] __asm__("s_0834451c");
extern const char msg_lineState[] __asm__("s_08344528");
extern const char msg_lineStateId[] __asm__("s_08344580");
extern const char str_cause[] __asm__("s_083445c4");
extern const char msg_cause[] __asm__("s_083445cc");
extern const char msg_causeId[] __asm__("s_08344620");
extern const char msg_unknownPhone[] __asm__("s_0834466c");
extern const char msg_mallocFailed[] __asm__("s_0834469c");
extern const char msg_insertFailed[] __asm__("s_08343c3c");

int sPCtrl_EvntPhoneLineState(struct PhoneCtrl *c, void *ev) __asm__("FUN_0814a4cc");

int sPCtrl_EvntPhoneLineState(struct PhoneCtrl *c, void *ev)
{
    int ret = 0;
    const char *instance;
    const char *lineStateStr;
    int lineState;
    const char *causeStr;
    int cause;
    struct PhoneCtrl_inst *inst;
    struct PhoneCtrl_lineStateEvnt *ls;

    lineStateStr = 0;
    causeStr = 0;
    instance = 0;
    inst = 0;
    lineState = 0;
    cause = 0;

    if (c == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_noEvnt);
    } else if (GCFStruct_GetString(ev, str_instance, &instance) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_instance);
    } else if (GCFStruct_GetIdentifier(ev, str_lineState, &lineStateStr) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_lineState);
    } else if (LineState_FromString(lineStateStr, &lineState) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_lineStateId);
    } else if (GCFStruct_GetIdentifier(ev, str_cause, &causeStr) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_cause);
    } else if (LineStateCause_FromString(causeStr, &cause) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_causeId);
    } else if (PCtrl_GetInstByName(c, instance, &inst) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_unknownPhone);
    } else {
        ls = internStarRec_PAL_malloc(sizeof(*ls));
        if (ls == 0) {
            ret = 1;
            CDispatcher_SendError2Router(c->owner, msg_mallocFailed);
        } else {
            ls->c = c;
            ls->lineState = lineState;
            ls->cause = cause;
            ls->inst = inst;
            if (GCFMsgMgr_InsertEvent(c->gcfMsgMgr, ls, PCtrl_GcfMsgMgr_Event_PhoneLineStateCB) != 0) {
                internStarRec_PAL_free(ls);
                ret = 1;
                CDispatcher_SendError2Router(c->owner, msg_insertFailed);
            }
        }
    }
    return ret;
}
