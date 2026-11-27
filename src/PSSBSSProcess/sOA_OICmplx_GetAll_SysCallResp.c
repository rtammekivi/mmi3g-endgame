/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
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

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_InitListFV(void **list, const char *ident) __asm__("FUN_08048738");
int GCFStruct_AppendIntListFV(void *list, int value) __asm__("FUN_08048d58");
int GCFStruct_AppendStringListFV(void *list, const char *value) __asm__("FUN_08046a3c");
int GCFStruct_AppendListFV(void *list, void *sub) __asm__("FUN_08048834");
int GCFStruct_FreeFV(void *list) __asm__("FUN_080484b4");
int GCFStruct_AppendFV(void *gcf, void *fv) __asm__("FUN_080471ac");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int OAResult_toStr(int v, const char **out) __asm__("FUN_080c0bc4");

extern const char str_systemError[] __asm__("s_0827d498");
extern const char msg_invalidOA[] __asm__("s_0827e8f4");
extern const char msg_invalidResp[] __asm__("s_0827e938");
extern const char msg_resultStr[] __asm__("s_0827e988");
extern const char key_cmplxTypeIdList[] __asm__("s_0827e9dc");
extern const char msg_initIdList[] __asm__("s_0827e9f0");
extern const char key_fieldListList[] __asm__("s_0827ea54");
extern const char msg_initFieldListList[] __asm__("s_0827ea64");
extern const char msg_appendIntList[] __asm__("s_0827eac4");
extern const char msg_initSubList[] __asm__("s_0827eb18");
extern const char msg_numOfItems[] __asm__("s_0827eb68");
extern const char msg_appendList[] __asm__("s_0827ebbc");
extern const char str_result[] __asm__("s_0827d784");
extern const char msg_appendResult[] __asm__("s_0827ec08");
extern const char msg_send[] __asm__("s_0827ec60");

int sOA_OICmplx_GetAll_SysCallResp(struct OA_sysCall *pData) __asm__("FUN_08072214");

int sOA_OICmplx_GetAll_SysCallResp(struct OA_sysCall *pData)
{
    int ret = 0;
    void *idList = 0;
    const char *resultStr = str_systemError;
    void *sub = 0;
    void *fieldListList = 0;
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
        } else if (GCFStruct_InitListFV(&idList, key_cmplxTypeIdList) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_initIdList);
        } else if (GCFStruct_InitListFV(&fieldListList, key_fieldListList) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_initFieldListList);
        } else {
            for (i = 0; i < pData->count && ret != 1; i++) {
                if (GCFStruct_AppendIntListFV(idList, pData->items[i].id) != 0) {
                    ret = 1;
                    resultStr = str_systemError;
                    CDispatcher_SendError2Router(pData->pOA->owner, msg_appendIntList);
                } else if (GCFStruct_InitListFV(&sub, 0) != 0) {
                    ret = 1;
                    resultStr = str_systemError;
                    CDispatcher_SendError2Router(pData->pOA->owner, msg_initSubList);
                } else {
                    j = 0;
                    n = 0;
                    if (GCFStrArray_GetNumOfItems(pData->items[i].fields, &n) != 0) {
                        ret = 1;
                        resultStr = str_systemError;
                        CDispatcher_SendError2Router(pData->pOA->owner, msg_numOfItems);
                    } else {
                        while (j < n && ret != 1) {
                            if (GCFStrArray_Get(pData->items[i].fields, j, &str) != 0) {
                                ret = 1;
                                resultStr = str_systemError;
                                CDispatcher_SendError2Router(pData->pOA->owner, msg_numOfItems);
                            } else if (GCFStruct_AppendStringListFV(sub, str) != 0) {
                                ret = 1;
                                resultStr = str_systemError;
                                CDispatcher_SendError2Router(pData->pOA->owner, msg_appendIntList);
                            }
                            j++;
                        }
                        if (GCFStruct_AppendListFV(fieldListList, sub) != 0) {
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
        if (idList != 0 && GCFStruct_AppendFV(pData->pRespGCFStruct, idList) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_appendList);
        }
        if (fieldListList != 0 && GCFStruct_AppendFV(pData->pRespGCFStruct, fieldListList) != 0) {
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
