/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
};

struct OA_sysCall {
    struct OA *pOA;
    void *pRespGCFStruct;
    void *sql;
    char **table;
    int rows;
    int cols;
    int result;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_InitListFV(void **list, const char *ident) __asm__("FUN_08048738");
int GCFStruct_AppendStringListFV(void *list, const char *value) __asm__("FUN_08046a3c");
int GCFStruct_AppendListFV(void *list, void *sub) __asm__("FUN_08048834");
int GCFStruct_FreeFV(void *list) __asm__("FUN_080484b4");
int GCFStruct_AppendFV(void *gcf, void *fv) __asm__("FUN_080471ac");
int OAResult_toStr(int v, const char **out) __asm__("FUN_080c0bc4");

extern const char str_systemError[] __asm__("s_08270730");
extern const char msg_invalidOA[] __asm__("s_08272c30");
extern const char msg_invalidResp[] __asm__("s_08272c70");
extern const char msg_resultStr[] __asm__("s_08272cbc");
extern const char key_fieldNameList[] __asm__("s_08272d0c");
extern const char msg_initNameList[] __asm__("s_08272d1c");
extern const char key_fieldValueListList[] __asm__("s_08272d78");
extern const char msg_initValueList[] __asm__("s_08272d90");
extern const char msg_appendString[] __asm__("s_08272df0");
extern const char msg_initSub[] __asm__("s_08272e40");
extern const char msg_appendList[] __asm__("s_08272e8c");
extern const char key_rows[] __asm__("s_08272ed4");
extern const char msg_appendRows[] __asm__("s_08272edc");
extern const char key_cols[] __asm__("s_08272f2c");
extern const char msg_appendCols[] __asm__("s_08272f34");
extern const char msg_appendNames[] __asm__("s_08272f84");
extern const char msg_appendValues[] __asm__("s_08272fdc");
extern const char str_result[] __asm__("s_082708b4");
extern const char msg_appendResult[] __asm__("s_0827303c");
extern const char msg_send[] __asm__("s_08273090");

int sOA_SQLExecute_SysCallResp(struct OA_sysCall *pData) __asm__("FUN_0806ca3c");

int sOA_SQLExecute_SysCallResp(struct OA_sysCall *pData)
{
    int ret = 0;
    void *names = 0;
    const char *resultStr = str_systemError;
    void *sub = 0;
    void *values = 0;
    int i;
    int j;
    int row = 0;

    if (pData == 0) {
        ret = 1;
    } else if (pData->pOA == 0) {
        ret = 1;
        CDispatcher_SendError2Router(pData->pOA->owner, msg_invalidOA);
    } else if (pData->pRespGCFStruct == 0) {
        ret = 1;
        CDispatcher_SendError2Router(pData->pOA->owner, msg_invalidResp);
    } else {
        if (OAResult_toStr(pData->result, &resultStr) == 1) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_resultStr);
        } else if (GCFStruct_InitListFV(&names, key_fieldNameList) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_initNameList);
        } else if (GCFStruct_InitListFV(&values, key_fieldValueListList) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_initValueList);
        } else {
            for (i = 0; i < pData->cols && !ret; i++) {
                if (GCFStruct_AppendStringListFV(names, pData->table[i]) != 0) {
                    ret = 1;
                    resultStr = str_systemError;
                    CDispatcher_SendError2Router(pData->pOA->owner, msg_appendString);
                }
            }
            for (row = 1; row < pData->rows && !ret; row++) {
                if (GCFStruct_InitListFV(&sub, 0) != 0) {
                    ret = 1;
                    resultStr = str_systemError;
                    CDispatcher_SendError2Router(pData->pOA->owner, msg_initSub);
                } else {
                    for (j = 0; j < pData->cols && !ret; j++) {
                        if (GCFStruct_AppendStringListFV(sub, pData->table[row * pData->cols + j]) != 0) {
                            ret = 1;
                            resultStr = str_systemError;
                            CDispatcher_SendError2Router(pData->pOA->owner, msg_appendString);
                        }
                    }
                }
                if (GCFStruct_AppendListFV(values, sub) != 0) {
                    ret = 1;
                    GCFStruct_FreeFV(sub);
                    resultStr = str_systemError;
                    CDispatcher_SendError2Router(pData->pOA->owner, msg_appendList);
                } else
                    sub = 0;
            }
        }
        if (GCFStruct_AppendIntFV(pData->pRespGCFStruct, key_rows,
                                  pData->rows != 0 || pData->cols != 0 ? pData->rows - 1 : pData->rows) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_appendRows);
        }
        if (GCFStruct_AppendIntFV(pData->pRespGCFStruct, key_cols, pData->cols) != 0) {
            resultStr = str_systemError;
            CDispatcher_SendError2Router(pData->pOA->owner, msg_appendCols);
        }
        if (names != 0 && GCFStruct_AppendFV(pData->pRespGCFStruct, names) != 0) {
            resultStr = str_systemError;
            GCFStruct_FreeFV(names);
            CDispatcher_SendError2Router(pData->pOA->owner, msg_appendNames);
        }
        if (values != 0 && GCFStruct_AppendFV(pData->pRespGCFStruct, values) != 0) {
            resultStr = str_systemError;
            GCFStruct_FreeFV(values);
            CDispatcher_SendError2Router(pData->pOA->owner, msg_appendValues);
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
