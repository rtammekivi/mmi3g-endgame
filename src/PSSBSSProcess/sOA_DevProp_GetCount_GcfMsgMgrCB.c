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
int ObjectAccessCore_DevProp_GetCount(void *db, int a1, int *a2) __asm__("FUN_08074bd0");
int sOA_DevProp_GetCount_SysCallResp(struct OA_sysCall *pData) __asm__("FUN_0806de08");
void sOA_DevProp_GetCount_GcfMsgMgrCB(void *pCtx, int cmd) __asm__("FUN_0806def8");

extern const char msg_respFailed[] __asm__("s_08275a28");
extern const char msg_aborted[] __asm__("s_08275a88");
extern const char msg_discarded[] __asm__("s_08275ae4");

void sOA_DevProp_GetCount_GcfMsgMgrCB(void *pCtx, int cmd)
{
    struct OA_sysCall *pData = pCtx;

    if (pCtx == 0)
        return;
    if (pData->pOA != 0) {
        if (cmd == 1) {
            pData->f12 = ObjectAccessCore_DevProp_GetCount(pData->pOA->db, pData->f8, &pData->f16);
            if (sOA_DevProp_GetCount_SysCallResp(pData) != 0)
                CDispatcher_SendError2Router(pData->pOA->owner, msg_respFailed);
        } else if (cmd == 2) {
            pData->f8 = 0;
            pData->f16 = 0;
            pData->f12 = 11;

            if (sOA_DevProp_GetCount_SysCallResp(pData) != 0)
                CDispatcher_SendError2Router(pData->pOA->owner, msg_respFailed);
            CDispatcher_SendInfo2Router(pData->pOA->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(pData->pOA->owner, msg_discarded);
    }
    if (pData->pRespGCFStruct != 0)
        GCFStruct_FreeGCFStruct(pData->pRespGCFStruct);
    internStarRec_PAL_free(pData);
}
