/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
};

struct OA_field {
    int id;
    char name[260];
};

struct OA_sysCall {
    struct OA *pOA;
    void *pRespGCFStruct;
    int cmplxTypeId;
    int result;
    struct OA_field *fields;
    int count;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_InitListFV(void **list, const char *ident) __asm__("FUN_08048738");
int GCFStruct_AppendStringListFV(void *list, const char *value) __asm__("FUN_08046a3c");
int GCFStruct_AppendFV(void *gcf, void *fv) __asm__("FUN_080471ac");
int OAResult_toStr(int v, const char **out) __asm__("FUN_080c0bc4");

extern const char str_systemError[] __asm__("s_082736ec");
extern const char msg_invalidOA[] __asm__("s_08273e08");
extern const char msg_invalidResp[] __asm__("s_08273e50");
extern const char msg_resultStr[] __asm__("s_08273ea4");
extern const char key_fieldList[] __asm__("s_08273efc");
extern const char msg_initList[] __asm__("s_08273f08");
extern const char msg_appendStringList[] __asm__("s_08273f68");
extern const char msg_appendList[] __asm__("s_08273fc4");
extern const char str_result[] __asm__("s_082736e4");
extern const char msg_appendResult[] __asm__("s_08274018");
extern const char msg_send[] __asm__("s_08274078");

int sOA_CmplxType_GetFields_SysCallResp(struct OA_sysCall *pData) __asm__("FUN_0806d2e4");

int sOA_CmplxType_GetFields_SysCallResp(struct OA_sysCall *pData)
{
    int ret = 0;
    const char *resultStr = str_systemError;
    void *list = 0;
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
        if (GCFStruct_InitListFV(&list, key_fieldList) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_initList);
        } else {
            while (i < pData->count && ret != 1) {
                if (GCFStruct_AppendStringListFV(list, pData->fields[i].name) != 0) {
                    ret = 1;
                    resultStr = str_systemError;
                    CDispatcher_SendError2Router(pData->pOA->owner, msg_appendStringList);
                }
                i++;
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
