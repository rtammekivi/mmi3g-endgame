/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_AppendIdentFV(void *resp, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *resp) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SmsResult_toStr(int result, const char **out) __asm__("FUN_080979d8");

extern const char s_SYSTEM_ERROR[] __asm__("s_082aec5c");
extern const char key_result[] __asm__("s_082aed98");
extern const char key_msgRef[] __asm__("s_082b0c30");
extern const char msg_noResp[] __asm__("s_082b0bb4");
extern const char msg_resultStr[] __asm__("s_082b0bf0");
extern const char msg_appendRef[] __asm__("s_082b0c40");
extern const char msg_appendFailed[] __asm__("s_082b0c94");
extern const char msg_sendFailed[] __asm__("s_082b0ce4");

int SMS_Send_SysCallResp(void **m, void *resp, unsigned char msgRef, int result) __asm__("FUN_08099240");

int SMS_Send_SysCallResp(void **m, void *resp, unsigned char msgRef, int result)
{
    int ret = 1;
    const char *str = s_SYSTEM_ERROR;

    if (m != 0) {
        if (resp == 0)
            CDispatcher_SendError2Router(*m, msg_noResp);
        else {
            if (SmsResult_toStr(result, &str) != 0)
                CDispatcher_SendError2Router(*m, msg_resultStr);
            else if (GCFStruct_AppendIntFV(resp, key_msgRef, msgRef) != 0)
                CDispatcher_SendError2Router(*m, msg_appendRef);
            else if (GCFStruct_AppendIdentFV(resp, key_result, str) != 0)
                CDispatcher_SendError2Router(*m, msg_appendFailed);
            ret = 0;
            if (CDispatcher_SendGCFStruct2Router(*m, resp) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(*m, msg_sendFailed);
            }
        }
    }
    return ret;
}
