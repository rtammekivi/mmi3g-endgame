/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct;
struct PCtrl_Phone;

struct PCtrl {
    void *owner;
    char pad4[8];
    int closing;
    void *mutex;
    char pad14[0x20 - 0x14];
    void *gcfMsgMgr;
};

struct PCtrl_Call {
    int type;
    char pad4[4];
    int id;
    const char **name;
};

struct PCtrlSetHandsfreeData {
    struct PCtrl *pc;
    struct GCFStruct *gcf;
    struct PCtrl_Phone *pInstData;
    int mode;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, struct GCFStruct **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(struct GCFStruct *gcf) __asm__("FUN_08047c2c");
int GCFStruct_GetIdentifier(void *req, const char *key, const char **ident) __asm__("FUN_08048620");
int StarRec_PAL_MutexWait(void *m) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *m) __asm__("FUN_08048b7c");
int PCtrl_GetInstByName(struct PCtrl *pc, const char *name, struct PCtrl_Phone **pp) __asm__("FUN_0814029c");
int HandsFree_FromString(const char *s, int *value) __asm__("FUN_081496d8");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void *, int)) __asm__("FUN_080472a8");
void PCtrl_GcfMsgMgr_Call_SetHandsfreeCB(void *pv, int cmd) __asm__("FUN_081408c8");
int PCtrl_SendGCFResp(struct PCtrl *pc, struct GCFStruct *gcf, const char *name, const char *value) __asm__("FUN_08149a3c");

extern const char msg_noCall[] __asm__("s_0834541c");
extern const char msg_badType[] __asm__("s_08345468");
extern const char msg_respFailed[] __asm__("s_083454a4");
extern const char msg_mutexWait[] __asm__("s_083454fc");
extern const char msg_mutexSignal[] __asm__("s_08345550");
extern const char str_mode[] __asm__("s_08344914");
extern const char msg_mode[] __asm__("s_083455a8");
extern const char msg_unknownPhone[] __asm__("s_08345604");
extern const char msg_modeId[] __asm__("s_08345640");
extern const char msg_mallocFailed[] __asm__("s_08345698");
extern const char msg_insertFailed[] __asm__("s_083456ec");
extern const char str_result[] __asm__("s_083437e4");
extern const char str_phoneCtrlError[] __asm__("s_083437ec");
extern const char msg_sendFailed[] __asm__("s_08345734");

int sPCtrl_SysCallSetHandsfreeCallback(struct PCtrl *p, struct PCtrl_Call *call) __asm__("FUN_0814aef4");

int sPCtrl_SysCallSetHandsfreeCallback(struct PCtrl *p, struct PCtrl_Call *call)
{
    int closing = 0;
    int ret = 0;
    struct GCFStruct *resp = 0;
    const char *modeStr = 0;
    struct PCtrl_Phone *inst;
    int mode = 0;
    struct PCtrlSetHandsfreeData *d;

    inst = 0;

    if (p == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(p->owner, msg_noCall);
    } else if (call->type != 1) {
        ret = 1;
        CDispatcher_SendError2Router(p->owner, msg_badType);
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(p->owner, msg_respFailed);
    } else {
        if (StarRec_PAL_MutexWait(p->mutex) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(p->owner, msg_mutexWait);
        } else {
            closing = p->closing;
            if (StarRec_PAL_MutexSignal(p->mutex) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_mutexSignal);
            }
        }
        if (closing != 0)
            ret = 1;
        else if (GCFStruct_GetIdentifier(call, str_mode, &modeStr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(p->owner, msg_mode);
        } else if (PCtrl_GetInstByName(p, *call->name, &inst) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(p->owner, msg_unknownPhone);
        } else if (HandsFree_FromString(modeStr, &mode) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(p->owner, msg_modeId);
        } else {
            d = internStarRec_PAL_malloc(sizeof(*d));
            if (d == 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_mallocFailed);
            } else {
                d->pc = p;
                d->mode = mode;
                d->gcf = resp;
                d->pInstData = inst;
                if (GCFMsgMgr_InsertSysCall(p->gcfMsgMgr, call->id, d, PCtrl_GcfMsgMgr_Call_SetHandsfreeCB) != 0) {
                    internStarRec_PAL_free(d);
                    ret = 1;
                    CDispatcher_SendError2Router(p->owner, msg_insertFailed);
                }
            }
        }
        if (ret != 0) {
            if (PCtrl_SendGCFResp(p, resp, str_result, str_phoneCtrlError) != 0) {
                ret = 1;
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(p->owner, msg_sendFailed);
            }
        }
    }
    return ret;
}
