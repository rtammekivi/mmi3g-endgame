/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
    char pad4[16];
    void *db;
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

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int ObjectAccessCore_SQLBegin(void *db) __asm__("FUN_0807a330");
int ObjectAccessCore_SQLExecute(void *db, char *sql, void **rows, int *rowCount, int *colCount) __asm__("FUN_0807a354");
int ObjectAccessCore_SQLFree(void *db, void *rows) __asm__("FUN_0807a40c");
int sOA_SQLExecute_SysCallResp(struct OA_sqlCall *pData) __asm__("FUN_0806ca3c");
void sOA_SQLExecute_GcfMsgMgrCB(void *pCtx, int cmd) __asm__("FUN_0806cd04");

extern const char msg_respFailed[] __asm__("s_082730e8");
extern const char msg_aborted[] __asm__("s_0827313c");
extern const char msg_discarded[] __asm__("s_0827318c");

void sOA_SQLExecute_GcfMsgMgrCB(void *pCtx, int cmd)
{
    struct OA_sqlCall *pData = pCtx;

    if (pCtx == 0)
        return;
    if (pData->pOA != 0) {
        if (cmd == 1) {
            pData->result = ObjectAccessCore_SQLBegin(pData->pOA->db);
            if (pData->result == 1)
                pData->result = ObjectAccessCore_SQLExecute(pData->pOA->db, pData->sql, &pData->rows, &pData->rowCount, &pData->colCount);
            if (sOA_SQLExecute_SysCallResp(pData) != 0)
                CDispatcher_SendError2Router(pData->pOA->owner, msg_respFailed);
        } else if (cmd == 2) {
            pData->result = 11;
            if (sOA_SQLExecute_SysCallResp(pData) != 0)
                CDispatcher_SendError2Router(pData->pOA->owner, msg_respFailed);
            CDispatcher_SendInfo2Router(pData->pOA->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(pData->pOA->owner, msg_discarded);
    }
    if (pData->pRespGCFStruct != 0)
        GCFStruct_FreeGCFStruct(pData->pRespGCFStruct);
    if (pData->rows != 0)
        ObjectAccessCore_SQLFree(pData->pOA->db, pData->rows);
    internStarRec_PAL_free(pData->sql);
    internStarRec_PAL_free(pData);
}
