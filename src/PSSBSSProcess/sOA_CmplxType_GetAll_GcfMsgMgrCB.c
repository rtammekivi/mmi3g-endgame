/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
    char pad4[0x14 - 4];
    void *db;
};

struct OA_sysCall {
    struct OA *pOA;
    void *pRespGCFStruct;
    int f8;
    int f12;
    int f16;
};

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int ObjectAccessCore_CmplxType_GetAll(void *db, int *a1, int *a2) __asm__("FUN_08073af4");
int sOA_CmplxType_GetAll_SysCallResp(struct OA_sysCall *pData) __asm__("FUN_0806cf10");
void sOA_CmplxType_GetAll_GcfMsgMgrCB(void *pCtx, int cmd) __asm__("FUN_0806d0d8");

extern const char msg_respFailed[] __asm__("s_08273a98");
extern const char msg_aborted[] __asm__("s_08273af8");
extern const char msg_discarded[] __asm__("s_08273b54");

void sOA_CmplxType_GetAll_GcfMsgMgrCB(void *pCtx, int cmd)
{
    struct OA_sysCall *pData = pCtx;

    if (pCtx == 0)
        return;
    if (pData->pOA != 0) {
        if (cmd == 1) {
            pData->f8 = ObjectAccessCore_CmplxType_GetAll(pData->pOA->db, &pData->f12, &pData->f16);
            if (sOA_CmplxType_GetAll_SysCallResp(pData) != 0)
                CDispatcher_SendError2Router(pData->pOA->owner, msg_respFailed);
        } else if (cmd == 2) {
            pData->f16 = 0;
            pData->f8 = 11;

            if (sOA_CmplxType_GetAll_SysCallResp(pData) != 0)
                CDispatcher_SendError2Router(pData->pOA->owner, msg_respFailed);
            CDispatcher_SendInfo2Router(pData->pOA->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(pData->pOA->owner, msg_discarded);
    }
    if (pData->pRespGCFStruct != 0)
        GCFStruct_FreeGCFStruct(pData->pRespGCFStruct);
    if (pData->f12 != 0)
        internStarRec_PAL_free((void *)pData->f12);
    internStarRec_PAL_free(pData);
}
