/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad4[8];
    struct gcfMsgMgr *gcfMsgMgr;
};

struct SMS_sysCall {
    struct SMS *m;
    void *resp;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int SMS_ReadSCA_SysCallResp(struct SMS *m, void *resp, int result, const char *sca, int type) __asm__("FUN_0809944c");
void SMS_GcfMsgMgr_Call_ReadSCACB(void) __asm__("FUN_080917fc");

extern const char msg_noCall[] __asm__("s_082b10e8");
extern const char msg_badType[] __asm__("s_082b1128");
extern const char msg_respFailed[] __asm__("s_082b1158");
extern const char msg_mallocFailed[] __asm__("s_082b11a4");
extern const char msg_insertFailed[] __asm__("s_082b11ec");
extern const char msg_sendFailed[] __asm__("s_082b1228");

int sSMS_ReadSCA_SysCallCB(struct SMS *m, int *call) __asm__("FUN_08099548");

int sSMS_ReadSCA_SysCallCB(struct SMS *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    int result = 4;
    struct SMS_sysCall *sc;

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
            result = 5;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            sc->m = m;
            sc->resp = resp;
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, SMS_GcfMsgMgr_Call_ReadSCACB) != 0) {
                internStarRec_PAL_free(sc);
                ret = 1;
                result = 5;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret == 1) {
            if (SMS_ReadSCA_SysCallResp(m, resp, result, 0, 0) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            } else
                ret = 0;
        }
    }
    return ret;
}
