/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendDialResp(struct sPhone *p, void *gcf, int callId, const char *reason, const char *result) __asm__("FUN_08121cf4");

extern const char msg_dialRespParam[] __asm__("s_08318e34");
extern const char id_callId[] __asm__("s_08318e60");
extern const char msg_dialRespInt[] __asm__("s_08318e68");
extern const char id_reason[] __asm__("s_08318ea0");
extern const char msg_dialRespReason[] __asm__("s_08318ea8");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_dialRespResult[] __asm__("s_08318eec");
extern const char msg_dialRespSend[] __asm__("s_08318f28");

int sPhone_SendDialResp(struct sPhone *p, void *gcf, int callId, const char *reason, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_dialRespParam);
        err = 1;
    } else if (GCFStruct_AppendIntFV(gcf, id_callId, callId) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_dialRespInt);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_reason, reason) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_dialRespReason);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_dialRespResult);
        err = 1;
    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_dialRespSend);
        err = 1;
    }
    return err;
}
