/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Phonebook {
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int PbResult_toStr(int result, const char **out) __asm__("FUN_0805c490");
int PbStorage_toStr(int v, const char **out) __asm__("FUN_0805c500");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendIdentListFV(void *list, const char *ident) __asm__("FUN_08047388");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");

extern const char str_systemError[] __asm__("s_0825a404");
extern const char msg_badCall[] __asm__("s_0825b910");
extern const char msg_resultFailed[] __asm__("s_0825b960");
extern const char key_storageType[] __asm__("s_0825a254");
extern const char msg_initListFailed[] __asm__("s_0825b9b8");
extern const char msg_badStorageTypes[] __asm__("s_0825ba1c");
extern const char msg_storageFailed[] __asm__("s_0825ba68");
extern const char msg_appendListFailed[] __asm__("s_0825bac0");
extern const char msg_appendFailed[] __asm__("s_0825bb20");
extern const char key_result[] __asm__("s_0825a4b4");
extern const char msg_appendResultFailed[] __asm__("s_0825bb74");
extern const char msg_sendFailed[] __asm__("s_0825bbd4");

int Phonebook_GetStorageTypes_SysCallResp(struct Phonebook *m, void *pCallGCFStruct, int result, int *pStorageTypes)
    __asm__("FUN_0805d8a4");

int Phonebook_GetStorageTypes_SysCallResp(struct Phonebook *m, void *pCallGCFStruct, int result, int *pStorageTypes)
{
    int ret = 0;
    const char *resultStr = str_systemError;
    void *list;
    const char *str = 0;
    unsigned int i = 0;

    list = 0;
    if (m == 0)
        ret = 1;
    else {
        if (pCallGCFStruct == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_badCall);
        } else {
            if (PbResult_toStr(result, &resultStr) != 0)
                CDispatcher_SendError2Router(m->owner, msg_resultFailed);
            if (GCFStruct_InitListFV(&list, key_storageType) != 0) {
                resultStr = str_systemError;
                CDispatcher_SendError2Router(m->owner, msg_initListFailed);
            }
            if (result == 1) {
                if (pStorageTypes == 0) {
                    resultStr = str_systemError;
                    CDispatcher_SendError2Router(m->owner, msg_badStorageTypes);
                } else {
                    for (; i < 7; i++) {
                        if (pStorageTypes[i] == 1) {
                            if (PbStorage_toStr(i, &str) != 0) {
                                i = 7;
                                resultStr = str_systemError;
                                CDispatcher_SendError2Router(m->owner, msg_storageFailed);
                            } else if (GCFStruct_AppendIdentListFV(list, str) != 0) {
                                resultStr = str_systemError;
                                i = 7;
                                CDispatcher_SendError2Router(m->owner, msg_appendListFailed);
                            }
                        }
                    }
                }
            }
            if (GCFStruct_AppendFV(pCallGCFStruct, list) != 0) {
                resultStr = str_systemError;
                CDispatcher_SendError2Router(m->owner, msg_appendFailed);
            }
            if (GCFStruct_AppendIdentFV(pCallGCFStruct, key_result, resultStr) != 0)
                CDispatcher_SendError2Router(m->owner, msg_appendResultFailed);
            ret = 0;
            if (CDispatcher_SendGCFStruct2Router(m->owner, pCallGCFStruct) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            }
        }
    }
    return ret;
}
