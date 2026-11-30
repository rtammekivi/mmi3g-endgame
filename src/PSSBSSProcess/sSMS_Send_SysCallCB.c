/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad4[8];
    struct gcfMsgMgr *gcfMsgMgr;
};

struct SMS_writeCall {
    struct SMS *m;
    void *resp;
    int objectId;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetFVInteger(void *root, const char *name, int **value) __asm__("FUN_08049260");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int SMS_Send_SysCallResp(struct SMS *m, void *resp, void *ref, int result) __asm__("FUN_08099240");
void SMS_GcfMsgMgr_Call_SendCB(void) __asm__("FUN_080937c8");

extern const char msg_noCall[] __asm__("s_082b0d38");
extern const char msg_badType[] __asm__("s_082b0d74");
extern const char msg_respFailed[] __asm__("s_082b0da4");
extern const char key_objectId[] __asm__("s_082b06e4");
extern const char msg_objectId[] __asm__("s_082b0df0");
extern const char msg_mallocFailed[] __asm__("s_082b0e50");
extern const char msg_insertFailed[] __asm__("s_082b0e94");
extern const char msg_sendFailed[] __asm__("s_082b0ed0");

int sSMS_Send_SysCallCB(struct SMS *m, int *call) __asm__("FUN_08099310");

int sSMS_Send_SysCallCB(struct SMS *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    int *objectId = 0;
    int result = 4;
    struct SMS_writeCall *sc;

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
        if (GCFStruct_GetFVInteger((void *)call[6], key_objectId, &objectId) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_objectId);
        } else if ((sc = internStarRec_PAL_malloc(sizeof(*sc))) == 0) {
            ret = 1;
            result = 5;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            sc->m = m;
            sc->resp = resp;
            sc->objectId = *objectId;
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, SMS_GcfMsgMgr_Call_SendCB) != 0) {
                internStarRec_PAL_free(sc);
                ret = 1;
                result = 5;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret == 1) {
            if (SMS_Send_SysCallResp(m, resp, 0, result) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            } else
                ret = 0;
        }
    }
    return ret;
}
