/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_AppendIdentFV(void *resp, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *resp) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int DdResult_toStr(int result, const char **out) __asm__("FUN_08089b00");
int Protocol_toStr(int v, const char **out) __asm__("FUN_08089d14");

extern const char s_NONE[] __asm__("s_082a205c");
extern const char s_SYSTEM_ERROR[] __asm__("s_0829bce8");
extern const char key_result[] __asm__("s_0829bd9c");
extern const char key_service[] __asm__("s_0829bc3c");
extern const char msg_noResp[] __asm__("s_082a2064");
extern const char msg_resultStr[] __asm__("s_082a20b0");
extern const char msg_appendResult[] __asm__("s_082a2104");
extern const char msg_serviceStr[] __asm__("s_082a2164");
extern const char msg_appendService[] __asm__("s_082a21b4");
extern const char msg_sendFailed[] __asm__("s_082a2214");

int DeviceData_Authenticate_SysCallResp(void **m, void *resp, int service, int result) __asm__("FUN_0808dc68");

int DeviceData_Authenticate_SysCallResp(void **m, void *resp, int service, int result)
{
    int ret = 1;
    const char *svc = s_NONE;
    const char *str = s_SYSTEM_ERROR;

    if (m != 0) {
        if (resp == 0)
            CDispatcher_SendError2Router(*m, msg_noResp);
        else {
            if (DdResult_toStr(result, &str) != 0)
                CDispatcher_SendError2Router(*m, msg_resultStr);
            if (GCFStruct_AppendIdentFV(resp, key_result, str) != 0)
                CDispatcher_SendError2Router(*m, msg_appendResult);
            if (Protocol_toStr(service, &svc) != 0)
                CDispatcher_SendError2Router(*m, msg_serviceStr);
            if (GCFStruct_AppendIdentFV(resp, key_service, svc) != 0)
                CDispatcher_SendError2Router(*m, msg_appendService);
            ret = 0;
            if (CDispatcher_SendGCFStruct2Router(*m, resp) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(*m, msg_sendFailed);
            }
        }
    }
    return ret;
}
