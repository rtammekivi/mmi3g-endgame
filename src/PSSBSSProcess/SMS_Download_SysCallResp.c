/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad04[0x10c - 0x04];
    int simState;
};

int GCFStruct_AppendIdentFV(void *resp, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int GCFStruct_InitListFV(void **list, const char *ident) __asm__("FUN_08048738");
int GCFStruct_AppendIdentListFV(void *list, const char *ident) __asm__("FUN_08047388");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int CDispatcher_SendGCFStruct2Router(void *owner, void *resp) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SmsResult_toStr(int result, const char **out) __asm__("FUN_080979d8");
int SmsStorageInfo_toStr(int v, const char **out) __asm__("FUN_08097b98");

extern const char s_SYSTEM_ERROR[] __asm__("s_082aec5c");
extern const char s_NOT_ALLOWED[] __asm__("s_082af1ac");
extern const char key_storageInfo[] __asm__("s_082b1340");
extern const char key_result[] __asm__("s_082aed98");
extern const char msg_noResp[] __asm__("s_082b1274");
extern const char msg_resultStr[] __asm__("s_082b12b4");
extern const char msg_noInfo[] __asm__("s_082b12f8");
extern const char msg_initList[] __asm__("s_082b1354");
extern const char msg_simNotReady[] __asm__("s_082b13b0");
extern const char msg_infoStr[] __asm__("s_082b1420");
extern const char msg_appendIdentList[] __asm__("s_082b1478");
extern const char msg_appendFV[] __asm__("s_082b14c8");
extern const char msg_appendResult[] __asm__("s_082b1510");
extern const char msg_sendFailed[] __asm__("s_082b1564");

int SMS_Download_SysCallResp(struct SMS *m, void *resp, int result, int *infos, unsigned int count) __asm__("FUN_08099660");

int SMS_Download_SysCallResp(struct SMS *m, void *resp, int result, int *infos, const unsigned int count)
{
    int ret = 0;
    const char *str = s_SYSTEM_ERROR;
    const char *info = 0;
    void *list = 0;
    unsigned int i = 0;

    ret = 1;

    if (m != 0) {
        if (resp == 0)
            CDispatcher_SendError2Router(m->owner, msg_noResp);
        else {
            if (SmsResult_toStr(result, &str) != 0)
                CDispatcher_SendError2Router(m->owner, msg_resultStr);
            if (infos == 0) {
                str = s_SYSTEM_ERROR;
                CDispatcher_SendError2Router(m->owner, msg_noInfo);
            } else if (GCFStruct_InitListFV(&list, key_storageInfo) != 0) {
                str = s_SYSTEM_ERROR;
                CDispatcher_SendError2Router(m->owner, msg_initList);
            } else if (m->simState != 2) {
                str = s_NOT_ALLOWED;
                CDispatcher_SendError2Router(m->owner, msg_simNotReady);
            } else {
                for (; i < count; i++) {
                    if (SmsStorageInfo_toStr(infos[i], &info) != 0) {
                        i = count;
                        str = s_SYSTEM_ERROR;
                        CDispatcher_SendError2Router(m->owner, msg_infoStr);
                    } else if (GCFStruct_AppendIdentListFV(list, info) != 0) {
                        i = count;
                        str = s_SYSTEM_ERROR;
                        CDispatcher_SendError2Router(m->owner, msg_appendIdentList);
                    }
                }
                if (GCFStruct_AppendFV(resp, list) != 0) {
                    str = s_SYSTEM_ERROR;
                    CDispatcher_SendError2Router(m->owner, msg_appendFV);
                }
            }
            if (GCFStruct_AppendIdentFV(resp, key_result, str) != 0)
                CDispatcher_SendError2Router(m->owner, msg_appendResult);
            ret = 0;
            if (CDispatcher_SendGCFStruct2Router(m->owner, resp) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            }
        }
    }
    __asm__ volatile ("" : : "r"(ret));
    return ret;
}
