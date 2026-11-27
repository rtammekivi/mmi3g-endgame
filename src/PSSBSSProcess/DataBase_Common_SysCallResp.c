/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_AppendIdentFV(void *resp, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *resp) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

extern const char msg_noCall[] __asm__("s_082c4b08");
extern const char msg_noName[] __asm__("s_082c4b4c");
extern const char msg_noValue[] __asm__("s_082c4b8c");
extern const char msg_appendFailed[] __asm__("s_082c4bd0");
extern const char msg_sendFailed[] __asm__("s_082c4c20");

int DataBase_Common_SysCallResp(void **m, void *resp, const char *name, const char *value) __asm__("FUN_080a59bc");

int DataBase_Common_SysCallResp(void **m, void *resp, const char *name, const char *value)
{
    int ret = 0;

    if (m == 0)
        ret = 1;
    else if (resp == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m[2], msg_noCall);
    } else if (name == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m[2], msg_noName);
    } else if (value == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m[2], msg_noValue);
    } else if (GCFStruct_AppendIdentFV(resp, name, value) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m[2], msg_appendFailed);
    } else if (CDispatcher_SendGCFStruct2Router(m[2], resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m[2], msg_sendFailed);
    }
    return ret;
}
