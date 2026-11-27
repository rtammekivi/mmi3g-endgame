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
    int f20;
    int f24;
};

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int ObjectAccessCore_OICmplx_SetField(void *db, int a1, int a2, int a3, int a4) __asm__("FUN_08077aa0");
int sOA_OICmplx_SetField_SysCallResp(struct OA_sysCall *pData) __asm__("FUN_08072ee8");
void sOA_OICmplx_SetField_GcfMsgMgrCB(void *pCtx, int cmd) __asm__("FUN_08072fb0");

extern const char msg_respFailed[] __asm__("s_0827fef0");
extern const char msg_aborted[] __asm__("s_0827ff50");
extern const char msg_discarded[] __asm__("s_0827ffac");

void sOA_OICmplx_SetField_GcfMsgMgrCB(void *pCtx, int cmd)
{
    struct OA_sysCall *pData = pCtx;

    if (pCtx == 0)
        return;
    if (pData->pOA != 0) {
        if (cmd == 1) {
            pData->f24 = ObjectAccessCore_OICmplx_SetField(pData->pOA->db, pData->f8, pData->f12, pData->f16, pData->f20);
            if (sOA_OICmplx_SetField_SysCallResp(pData) != 0)
                CDispatcher_SendError2Router(pData->pOA->owner, msg_respFailed);
        } else if (cmd == 2) {
            pData->f24 = 11;

            if (sOA_OICmplx_SetField_SysCallResp(pData) != 0)
                CDispatcher_SendError2Router(pData->pOA->owner, msg_respFailed);
            CDispatcher_SendInfo2Router(pData->pOA->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(pData->pOA->owner, msg_discarded);
    }
    if (pData->pRespGCFStruct != 0)
        GCFStruct_FreeGCFStruct(pData->pRespGCFStruct);
    if (pData->f16 != 0)
        internStarRec_PAL_free((void *)pData->f16);
    if (pData->f20 != 0)
        internStarRec_PAL_free((void *)pData->f20);
    internStarRec_PAL_free(pData);
}
