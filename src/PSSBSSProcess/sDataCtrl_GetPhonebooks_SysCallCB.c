/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataCtrl {
    void *owner;
    char pad4[0x4c - 4];
    struct gcfMsgMgr *gcfMsgMgr;
};

struct DataCtrl_sysCall {
    struct DataCtrl *m;
    void *resp;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int DataCtrl_Common_SysCallResp(struct DataCtrl *m, void *resp, const char *name, const char *value) __asm__("FUN_08060dc8");
void DataCtrl_GcfMsgMgr_Call_GetPhonebooksCB(void) __asm__("FUN_080b5014");

extern const char msg_noCall[] __asm__("s_082619ec");
extern const char msg_badType[] __asm__("s_08261a38");
extern const char msg_respFailed[] __asm__("s_08261a74");
extern const char msg_mallocFailed[] __asm__("s_08261acc");
extern const char msg_insertFailed[] __asm__("s_08261b1c");
extern const char str_result[] __asm__("s_08261b64");
extern const char str_error[] __asm__("s_08261b6c");
extern const char msg_sendFailed[] __asm__("s_08261b7c");

int sDataCtrl_GetPhonebooks_SysCallCB(struct DataCtrl *m, int *call) __asm__("FUN_08060e64");

int sDataCtrl_GetPhonebooks_SysCallCB(struct DataCtrl *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    struct DataCtrl_sysCall *sc;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCall);
    } else if (call[0] != 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    } else {
        sc = internStarRec_PAL_malloc(sizeof(*sc));
        if (sc == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            sc->m = m;
            sc->resp = resp;
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, DataCtrl_GcfMsgMgr_Call_GetPhonebooksCB) != 0) {
                internStarRec_PAL_free(sc);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret != 0) {
            if (DataCtrl_Common_SysCallResp(m, resp, str_result, str_error) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            }
        }
    }
    return ret;
}
