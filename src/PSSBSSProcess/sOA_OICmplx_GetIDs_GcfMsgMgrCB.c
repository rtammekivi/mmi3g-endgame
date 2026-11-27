/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
    char pad4[16];
    void *db;
};

struct OA_sysCall {
    struct OA *pOA;
    void *pRespGCFStruct;
    int objectId;
    int cmplxTypeId;
    int *pIDs;
    int count;
    int result;
};

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int ObjectAccessCore_OICmplx_GetIDs(void *db, int objectId, int cmplxTypeId, int **ids, int *count) __asm__("FUN_0807766c");
int sOA_OICmplx_GetIDs_SysCallResp(struct OA_sysCall *pData) __asm__("FUN_080726fc");
void sOA_OICmplx_GetIDs_GcfMsgMgrCB(void *pCtx, int cmd) __asm__("FUN_08072864");

extern const char msg_respFailed[] __asm__("s_0827f2f4");
extern const char msg_aborted[] __asm__("s_0827f350");
extern const char msg_discarded[] __asm__("s_0827f3a8");

void sOA_OICmplx_GetIDs_GcfMsgMgrCB(void *pCtx, int cmd)
{
    struct OA_sysCall *pData = pCtx;

    if (pCtx == 0)
        return;
    if (pData->pOA != 0) {
        if (cmd == 1) {
            pData->result = ObjectAccessCore_OICmplx_GetIDs(pData->pOA->db, pData->objectId, pData->cmplxTypeId, &pData->pIDs, &pData->count);
            if (sOA_OICmplx_GetIDs_SysCallResp(pData) != 0)
                CDispatcher_SendError2Router(pData->pOA->owner, msg_respFailed);
        } else if (cmd == 2) {
            pData->result = 11;
            if (sOA_OICmplx_GetIDs_SysCallResp(pData) != 0)
                CDispatcher_SendError2Router(pData->pOA->owner, msg_respFailed);
            CDispatcher_SendInfo2Router(pData->pOA->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(pData->pOA->owner, msg_discarded);
    }
    if (pData->pRespGCFStruct != 0)
        GCFStruct_FreeGCFStruct(pData->pRespGCFStruct);
    if (pData->pIDs != 0)
        internStarRec_PAL_free(pData->pIDs);
    internStarRec_PAL_free(pData);
}
