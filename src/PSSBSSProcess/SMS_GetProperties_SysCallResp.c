/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
};

struct SMS_property {
    int storage;
    int usedSize;
    int totalSize;
    int accessType;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int SmsResult_toStr(int result, const char **out) __asm__("FUN_080979d8");
int SmsAccess_toStr(int v, const char **out) __asm__("FUN_08097ad4");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendIdentListFV(void *list, const char *ident) __asm__("FUN_08047388");
int GCFStruct_AppendIntListFV(void *list, int value) __asm__("FUN_08048d58");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");

extern const char msg_badCall[] __asm__("s_082b0114");
extern const char msg_resultFailed[] __asm__("s_082b015c");
extern const char key_accessType[] __asm__("s_082b01a4");
extern const char msg_initAccessFailed[] __asm__("s_082b01b0");
extern const char key_totalSize[] __asm__("s_082b0208");
extern const char msg_initTotalFailed[] __asm__("s_082b0214");
extern const char key_usedSize[] __asm__("s_082b026c");
extern const char msg_initUsedFailed[] __asm__("s_082b0278");
extern const char msg_badProperties[] __asm__("s_082b02d0");
extern const char msg_accessFailed[] __asm__("s_082b0314");
extern const char msg_appendIdentFailed[] __asm__("s_082b0360");
extern const char msg_appendIntFailed[] __asm__("s_082b03b4");
extern const char msg_appendFailed[] __asm__("s_082b0408");
extern const char str_systemError[] __asm__("s_082aec5c");
extern const char key_result[] __asm__("s_082aed98");
extern const char msg_appendResultFailed[] __asm__("s_082b0454");
extern const char msg_sendFailed[] __asm__("s_082b04ac");

int SMS_GetProperties_SysCallResp(struct SMS *m, void *pCallGCFStruct, int result,
                                  struct SMS_property *smsProperties, const unsigned int count)
    __asm__("FUN_08098c40");

int SMS_GetProperties_SysCallResp(struct SMS *m, void *pCallGCFStruct, int result,
                                  struct SMS_property *smsProperties, const unsigned int count)
{
    int ret = 0;
    const char *str = 0;
    const char *resultStr = 0;
    void *access = 0;
    void *total = 0;
    void *used = 0;
    unsigned int i;

    if (m == 0)
        ret = 1;
    else if (pCallGCFStruct == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badCall);
    } else {
        if (SmsResult_toStr(result, &resultStr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_resultFailed);
        } else if (GCFStruct_InitListFV(&access, key_accessType) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_initAccessFailed);
        } else if (GCFStruct_InitListFV(&total, key_totalSize) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_initTotalFailed);
        } else if (GCFStruct_InitListFV(&used, key_usedSize) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_initUsedFailed);
        } else {
            if (result == 1) {
                if (smsProperties == 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_badProperties);
                } else {
                    for (i = ret; i < count; i++) {
                        if (SmsAccess_toStr(smsProperties[i].accessType, &str) != 0) {
                            i = count;
                            ret = 1;
                            CDispatcher_SendError2Router(m->owner, msg_accessFailed);
                        } else if (GCFStruct_AppendIdentListFV(access, str) != 0) {
                            i = count;
                            ret = 1;
                            CDispatcher_SendError2Router(m->owner, msg_appendIdentFailed);
                        } else if (GCFStruct_AppendIntListFV(total, smsProperties[i].totalSize) != 0
                                   || GCFStruct_AppendIntListFV(used, smsProperties[i].usedSize) != 0) {
                            i = count;
                            ret = 1;
                            CDispatcher_SendError2Router(m->owner, msg_appendIntFailed);
                        }
                    }
                }
            }
            if (GCFStruct_AppendFV(pCallGCFStruct, access) != 0 || GCFStruct_AppendFV(pCallGCFStruct, total) != 0
                || GCFStruct_AppendFV(pCallGCFStruct, used) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_appendFailed);
            }
        }
        if (ret == 1)
            resultStr = str_systemError;
        if (GCFStruct_AppendIdentFV(pCallGCFStruct, key_result, resultStr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_appendResultFailed);
        } else {
            ret = 0;
            if (CDispatcher_SendGCFStruct2Router(m->owner, pCallGCFStruct) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            }
        }
    }
    __asm__ ("" : : "r" (m));
    return ret;
}
