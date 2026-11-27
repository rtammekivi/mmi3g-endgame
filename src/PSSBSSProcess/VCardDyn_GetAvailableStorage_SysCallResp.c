/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCardDyn {
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int VcardResult_toStr(int value, const char **s) __asm__("FUN_080a0784");

extern const char str_systemError[] __asm__("s_082bd324");
extern const char msg_noCall[] __asm__("s_082bf24c");
extern const char msg_resultString[] __asm__("s_082bf29c");
extern const char str_deviceId[] __asm__("s_082bf2f8");
extern const char msg_deviceId[] __asm__("s_082bf304");
extern const char str_result[] __asm__("s_082bd3d4");
extern const char msg_result[] __asm__("s_082bf370");
extern const char msg_sendFailed[] __asm__("s_082bf3d4");

int VCardDyn_GetAvailableStorage_SysCallResp(struct VCardDyn *p, void *gcf, int deviceId, int result) __asm__("FUN_080a1e1c");

int VCardDyn_GetAvailableStorage_SysCallResp(struct VCardDyn *p, void *gcf, int deviceId, int result)
{
    int ret = 0;
    const char *resultStr = str_systemError;

    if (p == 0)
        ret = 1;
    else if (gcf == 0) {
        ret = 1;
        CDispatcher_SendError2Router(p->owner, msg_noCall);
    } else {
        if (VcardResult_toStr(result, &resultStr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(p->owner, msg_resultString);
        }
        if (GCFStruct_AppendIntFV(gcf, str_deviceId, deviceId) != 0) {
            ret = 1;
            resultStr = str_systemError;
            CDispatcher_SendError2Router(p->owner, msg_deviceId);
        }
        if (GCFStruct_AppendIdentFV(gcf, str_result, resultStr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(p->owner, msg_result);
        }
        if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(p->owner, msg_sendFailed);
        }
    }
    return ret;
}
