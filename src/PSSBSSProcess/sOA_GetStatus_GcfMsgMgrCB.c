/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
    char pad4[0x14 - 4];
    void *db;
};

struct OA_sysCall {
    struct OA *pOA;
    void *pRespGCFStruct;
    int state;
    int result;
};

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int ObjectAccessCore_GetStatus(void *db) __asm__("FUN_0807a330");
int sOA_GetStatus_SysCallResp(struct OA_sysCall *pData) __asm__("FUN_0806c6e0");
void sOA_GetStatus_GcfMsgMgrCB(void *pCtx, int cmd) __asm__("FUN_0806c7f0");

extern const char msg_respFailed[] __asm__("s_08272900");
extern const char msg_aborted[] __asm__("s_08272950");
extern const char msg_discarded[] __asm__("s_0827299c");

void sOA_GetStatus_GcfMsgMgrCB(void *pCtx, int cmd)
{
    struct OA_sysCall *pData = pCtx;

    if (pCtx == 0)
        return;
    if (pData->pOA != 0) {
        if (cmd == 1) {
            pData->result = 1;
            if (ObjectAccessCore_GetStatus(pData->pOA->db) == 1)
                pData->state = 1;
            else
                pData->state = 0;
            if (sOA_GetStatus_SysCallResp(pData) != 0)
                CDispatcher_SendError2Router(pData->pOA->owner, msg_respFailed);
        } else if (cmd == 2) {
            pData->result = 11;
            if (sOA_GetStatus_SysCallResp(pData) != 0)
                CDispatcher_SendError2Router(pData->pOA->owner, msg_respFailed);
            CDispatcher_SendInfo2Router(pData->pOA->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(pData->pOA->owner, msg_discarded);
    }
    if (pData->pRespGCFStruct != 0)
        GCFStruct_FreeGCFStruct(pData->pRespGCFStruct);
    internStarRec_PAL_free(pData);
}
