/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
};

struct OA_sysCall {
    struct OA *pOA;
    void *pRespGCFStruct;
    int objectId;
    int cmplxTypeId;
    void **items;
    int count;
    int result;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_InitListFV(void **list, const char *ident) __asm__("FUN_08048738");
int GCFStruct_AppendStringListFV(void *list, const char *value) __asm__("FUN_08046a3c");
int GCFStruct_AppendListFV(void *list, void *sub) __asm__("FUN_08048834");
int GCFStruct_FreeFV(void *list) __asm__("FUN_080484b4");
int GCFStruct_AppendFV(void *gcf, void *fv) __asm__("FUN_080471ac");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int OAResult_toStr(int v, const char **out) __asm__("FUN_080c0bc4");

extern const char str_systemError[] __asm__("s_0827d498");
extern const char msg_invalidOA[] __asm__("s_082807c8");
extern const char msg_invalidResp[] __asm__("s_0828080c");
extern const char msg_resultStr[] __asm__("s_0828085c");
extern const char key_fieldListList[] __asm__("s_0827ea54");
extern const char msg_initList[] __asm__("s_082808b0");
extern const char msg_initSubList[] __asm__("s_08280910");
extern const char msg_numOfItems[] __asm__("s_08280964");
extern const char msg_appendStringList[] __asm__("s_082809bc");
extern const char msg_appendList[] __asm__("s_08280a14");
extern const char str_result[] __asm__("s_0827d784");
extern const char msg_appendResult[] __asm__("s_08280a64");
extern const char msg_send[] __asm__("s_08280ac0");

int sOA_OICmplx_GetEqual_SysCallResp(struct OA_sysCall *pData) __asm__("FUN_080734fc");

int sOA_OICmplx_GetEqual_SysCallResp(struct OA_sysCall *pData)
{
    int ret = 0;
    void *sub = 0;
    const char *resultStr = str_systemError;
    void *list = 0;
    char *str = 0;
    unsigned int n;
    unsigned int j;
    int i = 0;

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
        } else if (GCFStruct_InitListFV(&list, key_fieldListList) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_initList);
        } else {
            for (i = 0; i < pData->count && ret != 1; i++) {
                if (GCFStruct_InitListFV(&sub, 0) != 0) {
                    ret = 1;
                    resultStr = str_systemError;
                    CDispatcher_SendError2Router(pData->pOA->owner, msg_initSubList);
                } else {
                    j = 0;
                    n = 0;
                    if (GCFStrArray_GetNumOfItems(pData->items[i], &n) != 0) {
                        ret = 1;
                        resultStr = str_systemError;
                        CDispatcher_SendError2Router(pData->pOA->owner, msg_numOfItems);
                    } else {
                        while (j < n && ret != 1) {
                            if (GCFStrArray_Get(pData->items[i], j, &str) != 0) {
                                ret = 1;
                                resultStr = str_systemError;
                                CDispatcher_SendError2Router(pData->pOA->owner, msg_numOfItems);
                            } else if (GCFStruct_AppendStringListFV(sub, str) != 0) {
                                ret = 1;
                                resultStr = str_systemError;
                                CDispatcher_SendError2Router(pData->pOA->owner, msg_appendStringList);
                            }
                            j++;
                        }
                        if (GCFStruct_AppendListFV(list, sub) != 0) {
                            ret = 1;
                            GCFStruct_FreeFV(sub);
                            resultStr = str_systemError;
                            CDispatcher_SendError2Router(pData->pOA->owner, msg_appendList);
                        } else
                            sub = 0;
                    }
                }
            }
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
