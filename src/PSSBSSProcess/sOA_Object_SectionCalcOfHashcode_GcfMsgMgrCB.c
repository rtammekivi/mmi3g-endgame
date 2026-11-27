/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
};

struct OA_sysCall {
    struct OA *pOA;
    void *pRespGCFStruct;
    int hashcode;
    int context;
    void *fields;
    int result;
};

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int ObjectAccessCore_Object_SectionCalcOfHashcode(int *hashcode, int context, void *fields) __asm__("FUN_08076188");
int sOA_Object_SectionCalcOfHashcode_SysCallResp(struct OA_sysCall *pData) __asm__("FUN_08071478");
void sOA_Object_SectionCalcOfHashcode_GcfMsgMgrCB(void *pCtx, int cmd) __asm__("FUN_08071568");

extern const char msg_respFailed[] __asm__("s_0827c82c");
extern const char msg_aborted[] __asm__("s_0827c8a4");
extern const char msg_discarded[] __asm__("s_0827c914");

void sOA_Object_SectionCalcOfHashcode_GcfMsgMgrCB(void *pCtx, int cmd)
{
    struct OA_sysCall *pData = pCtx;

    if (pCtx == 0)
        return;
    if (pData->pOA != 0) {
        if (cmd == 1) {
            pData->result = ObjectAccessCore_Object_SectionCalcOfHashcode(&pData->hashcode, pData->context, pData->fields);
            if (sOA_Object_SectionCalcOfHashcode_SysCallResp(pData) != 0)
                CDispatcher_SendError2Router(pData->pOA->owner, msg_respFailed);
        } else if (cmd == 2) {
            pData->result = 11;
            if (sOA_Object_SectionCalcOfHashcode_SysCallResp(pData) != 0)
                CDispatcher_SendError2Router(pData->pOA->owner, msg_respFailed);
            CDispatcher_SendInfo2Router(pData->pOA->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(pData->pOA->owner, msg_discarded);
    }
    if (pData->fields != 0)
        GCFStrArray_DeInit(&pData->fields);
    if (pData->pRespGCFStruct != 0)
        GCFStruct_FreeGCFStruct(pData->pRespGCFStruct);
    internStarRec_PAL_free(pData);
}
