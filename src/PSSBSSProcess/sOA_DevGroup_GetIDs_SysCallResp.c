/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
};

struct OA_sysCall {
    struct OA *pOA;
    void *pRespGCFStruct;
    int f8;
    int f12;
    int tag;
    int result;
    int *pIDs;
    unsigned count;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_InitListFV(void **list, const char *ident) __asm__("FUN_08048738");
int GCFStruct_AppendIntListFV(void *list, int value) __asm__("FUN_08048d58");
int GCFStruct_AppendFV(void *gcf, void *fv) __asm__("FUN_080471ac");
int OAResult_toStr(int v, const char **out) __asm__("FUN_080c0bc4");

extern const char str_systemError[] __asm__("s_08274694");
extern const char msg_invalidOA[] __asm__("s_08274bd4");
extern const char msg_invalidResp[] __asm__("s_08274c18");
extern const char msg_resultStr[] __asm__("s_08274c68");
extern const char key_idList[] __asm__("s_08274cbc");
extern const char msg_initList[] __asm__("s_08274cc4");
extern const char msg_noIDs[] __asm__("s_08274d1c");
extern const char msg_appendIntList[] __asm__("s_08274d60");
extern const char key_tag[] __asm__("s_08274b7c");
extern const char msg_appendTag[] __asm__("s_08274db8");
extern const char msg_appendList[] __asm__("s_08274e0c");
extern const char str_result[] __asm__("s_0827468c");
extern const char msg_appendResult[] __asm__("s_08274e5c");
extern const char msg_send[] __asm__("s_08274eb8");

int sOA_DevGroup_GetIDs_SysCallResp(struct OA_sysCall *pData) __asm__("FUN_0806d948");

int sOA_DevGroup_GetIDs_SysCallResp(struct OA_sysCall *pData)
{
    int ret = 0;
    const char *resultStr = str_systemError;
    void *list = 0;
    unsigned i = 0;

    if (pData == 0) {
        ret = 1;
    } else if (pData->pOA == 0) {
        ret = 1;
        CDispatcher_SendError2Router(pData->pOA->owner, msg_invalidOA);
    } else if (pData->pRespGCFStruct == 0) {
        ret = 1;
        CDispatcher_SendError2Router(pData->pOA->owner, msg_invalidResp);
    } else {
        if (OAResult_toStr(pData->result, &resultStr) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_resultStr);
        }
        if (GCFStruct_InitListFV(&list, key_idList) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_initList);
        } else {
            i = 0;
            if (pData->pIDs == 0 && pData->count != 0) {
                resultStr = str_systemError;
                CDispatcher_SendError2Router(pData->pOA->owner, msg_noIDs);
            } else {
                for (; i < pData->count; i++) {
                    if (GCFStruct_AppendIntListFV(list, pData->pIDs[i]) != 0) {
                        resultStr = str_systemError;
                        i = pData->count;
                        CDispatcher_SendError2Router(pData->pOA->owner, msg_appendIntList);
                    }
                }
            }
        }
        if (GCFStruct_AppendIntFV(pData->pRespGCFStruct, key_tag, pData->tag) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_appendTag);
        }
        if (list != 0 && GCFStruct_AppendFV(pData->pRespGCFStruct, list) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_appendList);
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
