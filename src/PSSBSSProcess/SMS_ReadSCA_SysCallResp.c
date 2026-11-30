/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_AppendIdentFV(void *resp, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int CDispatcher_SendGCFStruct2Router(void *owner, void *resp) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SmsResult_toStr(int result, const char **out) __asm__("FUN_080979d8");

extern const char s_SYSTEM_ERROR[] __asm__("s_082aec5c");
extern const char key_result[] __asm__("s_082aed98");
extern const char key_number[] __asm__("s_082b0a0c");
extern const char key_numberType[] __asm__("s_082b0a70");
extern const char d_empty[] __asm__("d_082adecf");
extern const char msg_noResp[] __asm__("s_082b0f14");
extern const char msg_appendNumber[] __asm__("s_082b0f54");
extern const char msg_appendType[] __asm__("s_082b0fa8");
extern const char msg_resultStr[] __asm__("s_082b0ffc");
extern const char msg_appendFailed[] __asm__("s_082b1040");
extern const char msg_sendFailed[] __asm__("s_082b1094");

int SMS_ReadSCA_SysCallResp(void **m, void *resp, int result, const char *number, int numberType) __asm__("FUN_0809944c");

int SMS_ReadSCA_SysCallResp(void **m, void *resp, int result, const char *number, int numberType)
{
    int ret = 0;
    const char *str = s_SYSTEM_ERROR;

    if (m == 0)
        ret = 1;
    else if (resp == 0) {
        ret = 1;
        CDispatcher_SendError2Router(*m, msg_noResp);
    } else {
        if (number == 0)
            number = d_empty + 1;
        if (GCFStruct_AppendStringFV(resp, key_number, number) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(*m, msg_appendNumber);
        } else if (GCFStruct_AppendIntFV(resp, key_numberType, numberType) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(*m, msg_appendType);
        } else if (SmsResult_toStr(result, &str) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(*m, msg_resultStr);
        } else if (GCFStruct_AppendIdentFV(resp, key_result, str) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(*m, msg_appendFailed);
        } else if (CDispatcher_SendGCFStruct2Router(*m, resp) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(*m, msg_sendFailed);
        }
    }
    return ret;
}
