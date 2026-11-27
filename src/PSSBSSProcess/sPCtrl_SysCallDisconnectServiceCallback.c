/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct;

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
};

struct PCtrl_DisconnectServiceData {
    struct PCtrl *pc;
    char name[0x40];
    struct GCFStruct *gcf;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, struct GCFStruct **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(struct GCFStruct *gcf) __asm__("FUN_08047c2c");
int GCFStruct_GetString(void *req, const char *key, const char **value) __asm__("FUN_08048268");
int StarRec_PAL_MutexWait(void *m) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *m) __asm__("FUN_08048b7c");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *p, int c, int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void *, int)) __asm__("FUN_080472a8");
void PCtrl_GcfMsgMgr_Call_DisconnectServiceCB(void *pv, int cmd) __asm__("FUN_08142af8");
int PCtrl_SendGCFResp(struct PCtrl *pc, struct GCFStruct *gcf, const char *name, const char *value) __asm__("FUN_08149a3c");

extern const char msg_noCall[] __asm__("s_08345fd4");
extern const char msg_badType[] __asm__("s_08346024");
extern const char msg_respFailed[] __asm__("s_08346068");
extern const char msg_mutexWait[] __asm__("s_083460c8");
extern const char msg_mutexSignal[] __asm__("s_083458d8");
extern const char str_instance[] __asm__("s_08343a98");
extern const char msg_badInstance[] __asm__("s_0834617c");
extern const char msg_getString[] __asm__("s_08346124");
extern const char msg_mallocFailed[] __asm__("s_083461d4");
extern const char msg_insertFailed[] __asm__("s_0834622c");
extern const char str_result[] __asm__("s_083437e4");
extern const char str_phoneCtrlError[] __asm__("s_083437ec");
extern const char msg_sendFailed[] __asm__("s_0834627c");

int sPCtrl_SysCallDisconnectServiceCallback(struct PCtrl *p, struct PCtrl_Call *call) __asm__("FUN_0814b480");

int sPCtrl_SysCallDisconnectServiceCallback(struct PCtrl *p, struct PCtrl_Call *call)
{
    int closing = 0;
    int ret = 0;
    struct GCFStruct *resp = 0;
    const char *instance = 0;
    struct PCtrl_DisconnectServiceData *d;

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
        else if (GCFStruct_GetString(call, str_instance, &instance) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(p->owner, msg_getString);
        } else if (StarRec_PAL_strlen(instance) == 0) {
            ret = 1;
            CDispatcher_SendError2Router(p->owner, msg_badInstance);
        } else {
            d = internStarRec_PAL_malloc(sizeof(*d));
            if (d == 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_mallocFailed);
            } else {
                d->pc = p;
                d->gcf = resp;
                StarRec_PAL_memset(d->name, 0, sizeof(d->name));
                StarRec_PAL_strncpy(d->name, instance, sizeof(d->name) - 1);
                if (GCFMsgMgr_InsertSysCall(p->gcfMsgMgr, call->id, d, PCtrl_GcfMsgMgr_Call_DisconnectServiceCB) != 0) {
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
