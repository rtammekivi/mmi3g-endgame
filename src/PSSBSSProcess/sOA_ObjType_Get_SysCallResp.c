/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
};

struct OA_sysCall {
    struct OA *pOA;
    void *pRespGCFStruct;
    int f8;
    int f12;
    char s16[64];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int OAResult_toStr(int v, const char **out) __asm__("FUN_080c0bc4");
int sOA_ObjType_Get_SysCallResp(struct OA_sysCall *pData) __asm__("FUN_0806fa68");

extern const char str_systemError[] __asm__("s_0827916c");
extern const char msg_invalidOA[] __asm__("s_082791dc");
extern const char msg_invalidResp[] __asm__("s_0827921c");
extern const char msg_resultStr[] __asm__("s_08279268");
extern const char str_count[] __asm__("s_082792b8");
extern const char msg_appendCount[] __asm__("s_082792c4");
extern const char str_result[] __asm__("s_08279164");
extern const char msg_appendResult[] __asm__("s_08279310");
extern const char msg_send[] __asm__("s_08279368");

int sOA_ObjType_Get_SysCallResp(struct OA_sysCall *pData)
{
    int ret;
    const char *resultStr = str_systemError;

    if (pData == 0) {
        ret = 1;
    } else if (pData->pOA == 0) {
        ret = 1;
        CDispatcher_SendError2Router(pData->pOA->owner, msg_invalidOA);
    } else if (pData->pRespGCFStruct == 0) {
        ret = 1;
        CDispatcher_SendError2Router(pData->pOA->owner, msg_invalidResp);
    } else {
        if (OAResult_toStr(pData->f12, &resultStr) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_resultStr);
        } else if (GCFStruct_AppendStringFV(pData->pRespGCFStruct, str_count, pData->s16) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_appendCount);
        }
        if (GCFStruct_AppendIdentFV(pData->pRespGCFStruct, str_result, resultStr) != 0)
            CDispatcher_SendError2Router(pData->pOA->owner, msg_appendResult);
        if (CDispatcher_SendGCFStruct2Router(pData->pOA->owner, pData->pRespGCFStruct) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_send);
        } else {
            pData->pRespGCFStruct = 0;
            ret = 0;
        }
    }
    return ret;
}
