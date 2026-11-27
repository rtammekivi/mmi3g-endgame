/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl {
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int PhoneCtrlResult_ToString(int value, const char **s) __asm__("FUN_081498ec");

extern const char str_phoneCtrlError[] __asm__("s_083437ec");
extern const char msg_noCall[] __asm__("s_08346a6c");
extern const char msg_address[] __asm__("s_08346ab4");
extern const char str_address[] __asm__("s_08343af8");
extern const char str_result[] __asm__("s_083437e4");
extern const char msg_result[] __asm__("s_08346b10");
extern const char msg_sendFailed[] __asm__("s_08346b6c");

int PCtrl_GetInstanceProperties_Resp(struct PCtrl *p, void *gcf, const char *address, int result) __asm__("FUN_0814bac4");

int PCtrl_GetInstanceProperties_Resp(struct PCtrl *p, void *gcf, const char *address, int result)
{
    int ret = 0;
    const char *resultStr = str_phoneCtrlError;

    if (p == 0)
        ret = 1;
    else if (gcf == 0) {
        ret = 1;
        CDispatcher_SendError2Router(p->owner, msg_noCall);
    } else {
        if (PhoneCtrlResult_ToString(result, &resultStr) == 1) {
            ret = 1;
            CDispatcher_SendError2Router(p->owner, msg_address);
        }
        if (GCFStruct_AppendStringFV(gcf, str_address, address) != 0) {
            ret = 1;
            resultStr = str_phoneCtrlError;
            CDispatcher_SendError2Router(p->owner, msg_address);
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
