/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
    char pad4[16];
    void *db;
};

struct OA_item {
    int id;
    void *fields;
};

struct OA_sysCall {
    struct OA *pOA;
    void *pRespGCFStruct;
    int objectId;
    struct OA_item *items;
    int count;
    int result;
};

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int ObjectAccessCore_OICmplx_GetAll(void *db, int objectId, struct OA_item **items, int *count) __asm__("FUN_080784e8");
int sOA_OICmplx_GetAll_SysCallResp(struct OA_sysCall *pData) __asm__("FUN_08072214");
void sOA_OICmplx_GetAll_GcfMsgMgrCB(void *pCtx, int cmd) __asm__("FUN_080724a0");

extern const char msg_respFailed[] __asm__("s_0827ecbc");
extern const char msg_aborted[] __asm__("s_0827ed18");
extern const char msg_discarded[] __asm__("s_0827ed70");

void sOA_OICmplx_GetAll_GcfMsgMgrCB(void *pCtx, int cmd)
{
    struct OA_sysCall *pData = pCtx;
    int i;

    if (pCtx == 0)
        return;
    if (pData->pOA != 0) {
        if (cmd == 1) {
            pData->result = ObjectAccessCore_OICmplx_GetAll(pData->pOA->db, pData->objectId, &pData->items, &pData->count);
            if (sOA_OICmplx_GetAll_SysCallResp(pData) != 0)
                CDispatcher_SendError2Router(pData->pOA->owner, msg_respFailed);
        } else if (cmd == 2) {
            pData->result = 11;
            if (sOA_OICmplx_GetAll_SysCallResp(pData) != 0)
                CDispatcher_SendError2Router(pData->pOA->owner, msg_respFailed);
            CDispatcher_SendInfo2Router(pData->pOA->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(pData->pOA->owner, msg_discarded);
    }
    if (pData->pRespGCFStruct != 0)
        GCFStruct_FreeGCFStruct(pData->pRespGCFStruct);
    if (pData->items != 0) {
        for (i = 0; i < pData->count; i++)
            GCFStrArray_DeInit(&pData->items[i].fields);
        internStarRec_PAL_free(pData->items);
    }
    internStarRec_PAL_free(pData);
}
