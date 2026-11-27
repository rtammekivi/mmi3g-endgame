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
int ObjectAccessCore_Object_CalculateHashcode(void *db, int a1, int *a2) __asm__("FUN_08076308");
int sOA_Object_CalculateHashcode_SysCallResp(struct OA_sysCall *pData) __asm__("FUN_080710f0");
void sOA_Object_CalculateHashcode_GcfMsgMgrCB(void *pCtx, int cmd) __asm__("FUN_080711e0");

extern const char msg_respFailed[] __asm__("s_0827c148");
extern const char msg_aborted[] __asm__("s_0827c1b8");
extern const char msg_discarded[] __asm__("s_0827c224");

void sOA_Object_CalculateHashcode_GcfMsgMgrCB(void *pCtx, int cmd)
{
    struct OA_sysCall *pData = pCtx;

    if (pCtx == 0)
        return;
    if (pData->pOA != 0) {
        if (cmd == 1) {
            pData->f16 = ObjectAccessCore_Object_CalculateHashcode(pData->pOA->db, pData->f8, &pData->f12);
            if (sOA_Object_CalculateHashcode_SysCallResp(pData) != 0)
                CDispatcher_SendError2Router(pData->pOA->owner, msg_respFailed);
        } else if (cmd == 2) {
            pData->f16 = 11;
            pData->f12 = 0;

            if (sOA_Object_CalculateHashcode_SysCallResp(pData) != 0)
                CDispatcher_SendError2Router(pData->pOA->owner, msg_respFailed);
            CDispatcher_SendInfo2Router(pData->pOA->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(pData->pOA->owner, msg_discarded);
    }
    if (pData->pRespGCFStruct != 0)
        GCFStruct_FreeGCFStruct(pData->pRespGCFStruct);
    internStarRec_PAL_free(pData);
}
