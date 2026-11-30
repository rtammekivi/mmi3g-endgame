/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
};

struct OA_cmplxType {
    int id;
    char name[256];
};

struct OA_sysCall {
    struct OA *pOA;
    void *pRespGCFStruct;
    int result;
    struct OA_cmplxType *types;
    int count;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_InitListFV(void **list, const char *ident) __asm__("FUN_08048738");
int GCFStruct_AppendIntListFV(void *list, int value) __asm__("FUN_08048d58");
int GCFStruct_AppendStringListFV(void *list, const char *value) __asm__("FUN_08046a3c");
int GCFStruct_AppendFV(void *gcf, void *fv) __asm__("FUN_080471ac");
int OAResult_toStr(int v, const char **out) __asm__("FUN_080c0bc4");

extern const char str_systemError[] __asm__("s_082736ec");
extern const char msg_invalidOA[] __asm__("s_08273760");
extern const char msg_invalidResp[] __asm__("s_082737a4");
extern const char msg_resultStr[] __asm__("s_082737f4");
extern const char key_cmplxTypeIdList[] __asm__("s_08273848");
extern const char msg_initIdList[] __asm__("s_0827385c");
extern const char key_cmplxTypeList[] __asm__("s_082738c0");
extern const char msg_initTypeList[] __asm__("s_082738d0");
extern const char msg_appendList[] __asm__("s_08273930");
extern const char msg_appendFV[] __asm__("s_0827398c");
extern const char str_result[] __asm__("s_082736e4");
extern const char msg_appendResult[] __asm__("s_082739dc");
extern const char msg_send[] __asm__("s_08273a38");

int sOA_CmplxType_GetAll_SysCallResp(struct OA_sysCall *pData) __asm__("FUN_0806cf10");

int sOA_CmplxType_GetAll_SysCallResp(struct OA_sysCall *pData)
{
    int ret = 0;
    void *idList = 0;
    const char *resultStr = str_systemError;
    void *typeList = 0;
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
            ret = 1;
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_resultStr);
        }
        if (GCFStruct_InitListFV(&idList, key_cmplxTypeIdList) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_initIdList);
        } else if (GCFStruct_InitListFV(&typeList, key_cmplxTypeList) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_initTypeList);
        } else {
            while (i < pData->count && !ret) {
                if (GCFStruct_AppendIntListFV(idList, pData->types[i].id) != 0
                    || GCFStruct_AppendStringListFV(typeList, pData->types[i].name) != 0) {
                    ret = 1;
                    resultStr = str_systemError;
                    CDispatcher_SendError2Router(pData->pOA->owner, msg_appendList);
                }
                i++;
            }
        }
        if (idList != 0 && GCFStruct_AppendFV(pData->pRespGCFStruct, idList) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_appendFV);
        }
        if (typeList != 0 && GCFStruct_AppendFV(pData->pRespGCFStruct, typeList) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_appendFV);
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
