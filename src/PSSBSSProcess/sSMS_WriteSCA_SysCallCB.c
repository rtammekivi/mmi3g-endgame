/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad4[8];
    struct gcfMsgMgr *gcfMsgMgr;
};

struct SMS_writeSCACall {
    struct SMS *m;
    void *resp;
    char number[64];
    int type;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetFVString(void *root, const char *name, const char **value) __asm__("FUN_08046eb8");
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");
int GCFStruct_GetFVInteger(void *root, const char *name, int **value) __asm__("FUN_08049260");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int SMS_WriteSCA_SysCallResp(struct SMS *m, void *resp, int result) __asm__("FUN_08099020");
void SMS_GcfMsgMgr_Call_WriteSCACB(void) __asm__("FUN_08091738");

extern const char msg_noCall[] __asm__("s_082b0948");
extern const char msg_badType[] __asm__("s_082b0988");
extern const char msg_respFailed[] __asm__("s_082b09bc");
extern const char key_number[] __asm__("s_082b0a0c");
extern const char msg_number[] __asm__("s_082b0a14");
extern const char key_numberType[] __asm__("s_082b0a70");
extern const char msg_numberType[] __asm__("s_082b0a7c");
extern const char msg_mallocFailed[] __asm__("s_082b0ae0");
extern const char msg_insertFailed[] __asm__("s_082b0b28");
extern const char msg_sendFailed[] __asm__("s_082b0b68");

int sSMS_WriteSCA_SysCallCB(struct SMS *m, int *call) __asm__("FUN_080990c8");

int sSMS_WriteSCA_SysCallCB(struct SMS *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    const char *number = 0;
    int *type = 0;
    int result = 4;
    struct SMS_writeSCACall *sc;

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
        if (GCFStruct_GetFVString((void *)call[6], key_number, &number) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_number);
        } else if (GCFStruct_GetFVInteger((void *)call[6], key_numberType, &type) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_numberType);
        } else if ((sc = internStarRec_PAL_malloc(sizeof(*sc))) == 0) {
            ret = 1;
            result = 5;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            sc->m = m;
            sc->resp = resp;
            StarRec_PAL_strncpy(sc->number, number, sizeof(sc->number));
            sc->number[sizeof(sc->number) - 1] = 0;
            sc->type = *type;
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, SMS_GcfMsgMgr_Call_WriteSCACB) != 0) {
                internStarRec_PAL_free(sc);
                ret = 1;
                result = 5;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret == 1) {
            if (SMS_WriteSCA_SysCallResp(m, resp, result) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            } else
                ret = 0;
        }
    }
    return ret;
}
