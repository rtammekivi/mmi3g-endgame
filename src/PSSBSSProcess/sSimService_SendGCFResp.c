/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_AppendIdentFV(void *resp, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *resp) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

extern const char msg_invalid[] __asm__("s_0834d778");
extern const char msg_appendFailed[] __asm__("s_0834d7ac");
extern const char msg_sendFailed[] __asm__("s_0834d7f0");

int sSimService_SendGCFResp(void **s, void *resp, const char *name, const char *value) __asm__("FUN_08154c9c");

int sSimService_SendGCFResp(void **s, void *resp, const char *name, const char *value)
{
    int ret = 0;

    if (s == 0)
        ret = 1;
    else if (resp == 0 || name == 0 || value == 0) {
        CDispatcher_SendError2Router(*s, msg_invalid);
        ret = 1;
    } else if (GCFStruct_AppendIdentFV(resp, name, value) != 0) {
        CDispatcher_SendError2Router(*s, msg_appendFailed);
        ret = 1;
    } else if (CDispatcher_SendGCFStruct2Router(*s, resp) != 0) {
        CDispatcher_SendError2Router(*s, msg_sendFailed);
        ret = 1;
    }
    return ret;
}
