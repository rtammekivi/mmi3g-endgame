/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int GCFStruct_AppendStringListFV(void *list, const char *s) __asm__("FUN_08046a3c");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_FreeFV(void *list) __asm__("FUN_080484b4");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int sPhone_SendDiagExecuteResp(struct sPhone *p, void *resp, void *names, void *values, const char *result) __asm__("FUN_08134f18");

extern const char msg_deResult[] __asm__("s_0832bd18");
extern const char msg_deResp[] __asm__("s_0832bd54");
extern const char id_nameList[] __asm__("s_0831e910");
extern const char id_valueList[] __asm__("s_0832bd98");
extern const char msg_deInitList[] __asm__("s_0832bda4");
extern const char msg_deNumItems[] __asm__("s_0832bde4");
extern const char msg_deMismatch[] __asm__("s_0832be28");
extern const char msg_deAppendList[] __asm__("s_0832be80");
extern const char msg_deAppendFV[] __asm__("s_0832bec8");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_deSend[] __asm__("s_0832bf04");

int sPhone_SendDiagExecuteResp(struct sPhone *p, void *resp, void *names, void *values, const char *pResult)
{
    const char *result = pResult;
    int err = 0;
    void *valueList = 0;
    void *nameList = 0;
    unsigned int nNames = 0;
    unsigned int nValues = 0;
    char *value = 0;
    char *name = 0;
    unsigned int i;

    if (p == 0)
        err = 1;
    else if (result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_deResult);
        err = 1;
    } else if (resp == 0) {
        CDispatcher_SendError2Router(p->owner, msg_deResp);
        err = 1;
    } else {
        if (GCFStruct_InitListFV(&nameList, id_nameList) != 0
            || GCFStruct_InitListFV(&valueList, id_valueList) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_deInitList);
            err = 1;
        } else {
            if (names != 0 && values != 0) {
                if (GCFStrArray_GetNumOfItems(names, &nNames) != 0
                    || GCFStrArray_GetNumOfItems(values, &nValues) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_deNumItems);
                    err = 1;
                } else if (nValues != nNames) {
                    CDispatcher_SendError2Router(p->owner, msg_deMismatch);
                    err = 1;
                } else {
                    for (i = 0; i < nValues && err == 0; i++) {
                        if (GCFStrArray_Get(values, i, &value) != 0 || GCFStrArray_Get(names, i, &name) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_deNumItems);
                            err = 1;
                        } else if (GCFStruct_AppendStringListFV(nameList, name) != 0
                                   || GCFStruct_AppendStringListFV(valueList, value) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_deAppendList);
                            err = 1;
                        }
                    }
                }
            }
            if (GCFStruct_AppendFV(resp, nameList) != 0) {
                GCFStruct_FreeFV(nameList);
                CDispatcher_SendError2Router(p->owner, msg_deAppendFV);
                err = 1;
            } else if (GCFStruct_AppendFV(resp, valueList) != 0) {
                GCFStruct_FreeFV(valueList);
                CDispatcher_SendError2Router(p->owner, msg_deAppendFV);
                err = 1;
            }
        }
        if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_deSend);
            err = 1;
        }
    }
    return err;
}
