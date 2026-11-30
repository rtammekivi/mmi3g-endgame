/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataBase {
    int pad0;
    int pad4;
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int DbResult_toStr(int v, const char **out) __asm__("FUN_080c18bc");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_Get(void *a, unsigned int i, const char **s) __asm__("FUN_08047334");
int GCFStruct_AppendStringListFV(void *list, const char *s) __asm__("FUN_08046a3c");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");

extern const char str_resultOk[] __asm__("s_082c57e4");
extern const char msg_noResp[] __asm__("s_082c57f4");
extern const char msg_noRespStruct[] __asm__("s_082c583c");
extern const char str_systemError[] __asm__("s_082c5058");
extern const char msg_resultFailed[] __asm__("s_082c5884");
extern const char key_resultList[] __asm__("s_082c58d4");
extern const char msg_initFailed[] __asm__("s_082c58e0");
extern const char msg_noValueList[] __asm__("s_082c593c");
extern const char msg_numFailed[] __asm__("s_082c5980");
extern const char msg_getFailed[] __asm__("s_082c59d8");
extern const char msg_appendStringFailed[] __asm__("s_082c5a24");
extern const char msg_appendFailed[] __asm__("s_082c5a7c");
extern const char key_result[] __asm__("s_082c51bc");
extern const char msg_appendResultFailed[] __asm__("s_082c5acc");
extern const char msg_sendFailed[] __asm__("s_082c5b28");

int DataBase_PluginExec_SysCallResp(struct DataBase *m, void **pRespGCFStruct, void *pValueList, int result)
    __asm__("FUN_080a60b8");

int DataBase_PluginExec_SysCallResp(struct DataBase *m, void **pRespGCFStruct, void *pValueList, int result)
{
    int ret = 0;
    void *list = 0;
    const char *resultStr = str_resultOk;
    const char *str = 0;
    unsigned int num = 0;
    unsigned int i;

    if (m == 0)
        ret = 1;
    else if (pRespGCFStruct == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noResp);
    } else if (*pRespGCFStruct == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noRespStruct);
    } else {
        if (DbResult_toStr(result, &resultStr) != 0) {
            ret = 1;
            resultStr = str_systemError;
            CDispatcher_SendError2Router(m->owner, msg_resultFailed);
        } else if (GCFStruct_InitListFV(&list, key_resultList) != 0) {
            resultStr = str_systemError;
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_initFailed);
        } else {
            if (result == 1) {
                if (pValueList == 0) {
                    ret = 1;
                    resultStr = str_systemError;
                    CDispatcher_SendError2Router(m->owner, msg_noValueList);
                } else if (GCFStrArray_GetNumOfItems(pValueList, &num) != 0) {
                    resultStr = str_systemError;
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_numFailed);
                } else {
                    for (i = ret; i < num; i++) {
                        if (GCFStrArray_Get(pValueList, i, &str) != 0) {
                            ret = 1;
                            resultStr = str_systemError;
                            i = num;
                            CDispatcher_SendError2Router(m->owner, msg_getFailed);
                        } else if (GCFStruct_AppendStringListFV(list, str) != 0) {
                            resultStr = str_systemError;
                            ret = 1;
                            i = num;
                            CDispatcher_SendError2Router(m->owner, msg_appendStringFailed);
                        }
                    }
                }
            }
            if (GCFStruct_AppendFV(*pRespGCFStruct, list) != 0) {
                ret = 1;
                resultStr = str_systemError;
                CDispatcher_SendError2Router(m->owner, msg_appendFailed);
            }
        }
        if (GCFStruct_AppendIdentFV(*pRespGCFStruct, key_result, resultStr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_appendResultFailed);
        }
        if (CDispatcher_SendGCFStruct2Router(m->owner, *pRespGCFStruct) == 1) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
        } else
            *pRespGCFStruct = 0;
    }
    return ret;
}
