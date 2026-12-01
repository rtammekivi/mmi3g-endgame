/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_AppendIdentFV(void *resp, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int GCFStruct_InitListFV(void **list, const char *ident) __asm__("FUN_08048738");
int GCFStruct_AppendIntListFV(void *list, int value) __asm__("FUN_08048d58");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int CDispatcher_SendGCFStruct2Router(void *owner, void *resp) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int DdResult_toStr(int result, const char **out) __asm__("FUN_08089b00");

extern const char s_SYSTEM_ERROR[] __asm__("s_0829bce8");
extern const char key_deviceId[] __asm__("s_0829c6c0");
extern const char key_result[] __asm__("s_0829bd9c");
extern const char msg_noResp[] __asm__("s_082a0850");
extern const char msg_resultStr[] __asm__("s_082a0898");
extern const char msg_initList[] __asm__("s_082a08e8");
extern const char msg_noIds[] __asm__("s_082a0940");
extern const char msg_appendIntList[] __asm__("s_082a0984");
extern const char msg_appendFV[] __asm__("s_082a09d8");
extern const char msg_appendResult[] __asm__("s_082a0a24");
extern const char msg_sendFailed[] __asm__("s_082a0a7c");

int DeviceData_Switch_SysCallResp(void **m, void *resp, int result, int *ids, const unsigned int count) __asm__("FUN_0808cf7c");

int DeviceData_Switch_SysCallResp(void **m, void *resp, int result, int *ids, const unsigned int count)
{
    int ret = 0;
    const char *str = s_SYSTEM_ERROR;
    unsigned int i = 0;
    void *list = 0;

    ret = 1;

    if (m != 0) {
        if (resp == 0)
            CDispatcher_SendError2Router(*m, msg_noResp);
        else {
            if (DdResult_toStr(result, &str) != 0)
                CDispatcher_SendError2Router(*m, msg_resultStr);
            if (GCFStruct_InitListFV(&list, key_deviceId) != 0) {
                str = s_SYSTEM_ERROR;
                CDispatcher_SendError2Router(*m, msg_initList);
            }
            if (result == 1) {
                if (ids == 0) {
                    str = s_SYSTEM_ERROR;
                    CDispatcher_SendError2Router(*m, msg_noIds);
                } else {
                    for (; i < count; i++) {
                        if (GCFStruct_AppendIntListFV(list, ids[i]) != 0) {
                            str = s_SYSTEM_ERROR;
                            i = count;
                            CDispatcher_SendError2Router(*m, msg_appendIntList);
                        }
                    }
                }
            }
            if (GCFStruct_AppendFV(resp, list) != 0) {
                str = s_SYSTEM_ERROR;
                CDispatcher_SendError2Router(*m, msg_appendFV);
            }
            if (GCFStruct_AppendIdentFV(resp, key_result, str) != 0)
                CDispatcher_SendError2Router(*m, msg_appendResult);
            ret = 0;
            if (CDispatcher_SendGCFStruct2Router(*m, resp) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(*m, msg_sendFailed);
            }
        }
    }
    __asm__ volatile ("" : : "r"(ret));
    return ret;
}
