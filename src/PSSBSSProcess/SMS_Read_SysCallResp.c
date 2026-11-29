/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_AppendIdentFV(void *resp, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *resp) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SmsResult_toStr(int result, const char **out) __asm__("FUN_080979d8");
int SmsBool_toStr(int v, const char **out) __asm__("FUN_08097a48");

extern const char s_SYSTEM_ERROR[] __asm__("s_082aec5c");
extern const char s_FALSE[] __asm__("s_082b27d4");
extern const char key_result[] __asm__("s_082aed98");
extern const char key_objectId[] __asm__("s_082b06e4");
extern const char key_statusChange[] __asm__("s_082b2938");
extern const char msg_noResp[] __asm__("s_082b27e0");
extern const char msg_resultStr[] __asm__("s_082b281c");
extern const char msg_boolStr[] __asm__("s_082b285c");
extern const char msg_appendResult[] __asm__("s_082b2898");
extern const char msg_appendId[] __asm__("s_082b28e8");
extern const char msg_appendStatus[] __asm__("s_082b2948");
extern const char msg_sendFailed[] __asm__("s_082b1564");

int SMS_Read_SysCallResp(void **m, void *resp, int result, int objectId, int statusChange) __asm__("FUN_0809a324");

int SMS_Read_SysCallResp(void **m, void *resp, int result, int objectId, int statusChange)
{
    int ret = 1;
    const char *str = s_SYSTEM_ERROR;
    const char *b = s_FALSE;

    if (m != 0) {
        if (resp == 0)
            CDispatcher_SendError2Router(*m, msg_noResp);
        else {
            if (SmsResult_toStr(result, &str) != 0)
                CDispatcher_SendError2Router(*m, msg_resultStr);
            else if (SmsBool_toStr(statusChange, &b) != 0)
                CDispatcher_SendError2Router(*m, msg_boolStr);
            if (GCFStruct_AppendIdentFV(resp, key_result, str) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(*m, msg_appendResult);
            } else if (GCFStruct_AppendIntFV(resp, key_objectId, objectId) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(*m, msg_appendId);
            } else if (GCFStruct_AppendIdentFV(resp, key_statusChange, b) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(*m, msg_appendStatus);
            } else {
                ret = 0;
                if (CDispatcher_SendGCFStruct2Router(*m, resp) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(*m, msg_sendFailed);
                }
            }
        }
    }
    return ret;
}
