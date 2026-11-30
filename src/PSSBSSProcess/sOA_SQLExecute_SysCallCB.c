/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
    char pad4[4];
    void *gcfMsgMgr;
};

struct OA_sqlCall {
    struct OA *pOA;
    void *pRespGCFStruct;
    char *sql;
    void *rows;
    int rowCount;
    int colCount;
    int result;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetString(void *req, const char *key, const char **value) __asm__("FUN_08048268");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int ObjectAccess_Common_SysCallResp(struct OA *m, void *resp, const char *name, const char *value) __asm__("FUN_0806b18c");
void sOA_SQLExecute_GcfMsgMgrCB(void) __asm__("FUN_0806cd04");

extern const char msg_noCall[] __asm__("s_082729ec");
extern const char msg_badType[] __asm__("s_08272a2c");
extern const char msg_respFailed[] __asm__("s_08272a60");
extern const char key_sql[] __asm__("s_08272ab0");
extern const char msg_sqlFailed[] __asm__("s_08272ab4");
extern const char msg_calloc1Failed[] __asm__("s_08272b00");
extern const char msg_calloc2Failed[] __asm__("s_08272b48");
extern const char msg_insertFailed[] __asm__("s_08272b90");
extern const char str_result[] __asm__("s_082708b4");
extern const char str_systemError[] __asm__("s_08270730");
extern const char msg_sendFailed[] __asm__("s_08272bdc");

int sOA_SQLExecute_SysCallCB(struct OA *m, int *call) __asm__("FUN_0806c8b0");

int sOA_SQLExecute_SysCallCB(struct OA *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    const char *sql = 0;
    struct OA_sqlCall *sc;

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
        if (GCFStruct_GetString(call, key_sql, &sql) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_sqlFailed);
        }
        sc = internStarRec_PAL_calloc(1, sizeof(*sc));
        if (sc == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_calloc1Failed);
        } else {
            sc->pOA = m;
            sc->pRespGCFStruct = resp;
            if (StarRec_PAL_strlen(sql) != 0) {
                sc->sql = internStarRec_PAL_calloc(1, StarRec_PAL_strlen(sql) + 1);
                if (sc->sql == 0) {
                    StarRec_PAL_MemFree(sc);
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_calloc2Failed);
                } else
                    StarRec_PAL_strcpy(sc->sql, sql);
            }
            if (ret == 0 && GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, sOA_SQLExecute_GcfMsgMgrCB) != 0) {
                StarRec_PAL_MemFree(sc->sql);
                StarRec_PAL_MemFree(sc);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret == 1) {
            if (ObjectAccess_Common_SysCallResp(m, resp, str_result, str_systemError) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            } else
                ret = 0;
        }
    }
    return ret;
}
